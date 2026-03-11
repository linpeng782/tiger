#include "futurePrice.h"

#include <algorithm>
#include "futurePrice.h"

using namespace std;

bool tradecomp(Trade Tradesm, Trade Trademx) {
    return (Tradesm.datetime < Trademx.datetime);
}

bool PVcomp(PriceVolum PV1,PriceVolum PV2){
    return (PV1.datetime < PV2.datetime);
}

FuturePrice::FuturePrice(std::vector<std::string> tradepaths){
   // readTradeFile(tradepaths);

    //std::stable_sort(tradeV.begin(), tradeV.end(), tradecomp);

   // makeKeyValue();

   // makeResult();

   // makePVPos();

}


std::unordered_map<int,std::vector<PriceVolum>> FuturePrice::getPVFunction(){

    return lastUnmap;
}

void FuturePrice::readTradeFile(std::vector<std::string> tradepaths){

    for(auto item : tradepaths){

        std::ifstream _csvInput(item);
        std::string row;
        int64_t number = 1;

        while(getline(_csvInput,row)){

            std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 9);

            if(number++ == 1){
                continue;
            }

            if(std::stol(fields[2]) < 0){
                continue;
            }
            if(fields[1] == "0.0"){
                continue;
            }
            struct Trade trade = {};
            trade.symbol = std::stoi(fields[0]);
            trade.price = std::stof(fields[1]) * 10000;
            trade.volume = std::stol(fields[2]);
            trade.type = std::stol(fields[3]);
            trade.sale_id = fields[4];
            trade.sell_p = std::stof(fields[5]);
            trade.buy_id = fields[6];
            trade.buy_p = std::stof(fields[7]);
            std::string strtime = "";
            if(fields[8].length() == 8){
                strtime = replace_all(fields[8],":","") + "000";
                trade.datetime = std::stol(replace_all(strtime,".",""));
            }else if(fields[8].length() == 15){
                strtime = fields[8].substr(0,12);
                strtime = replace_all(strtime,":","");
                trade.datetime = std::stol(replace_all(strtime,".",""));
            }
            
            tradeV.push_back(trade);
        }

    }
    std::cout<<"tradeV size is: "<<tradeV.size()<<std::endl;

}

void FuturePrice::makeResult(){

    for(auto & item : middlePos){
        std::unordered_map<int64_t,std::vector<Trade>> pos = {};
        for(auto & inner : item.second){

            if(!pos.count(inner.datetime)){
                Trade trade = {};
                std::vector<Trade> temppos;
                trade.buy_id = inner.buy_id;
                trade.buy_p = inner.buy_p;
                trade.datetime = inner.datetime;
                trade.price = inner.price;
                trade.sale_id = inner.sale_id;
                trade.sell_p = inner.sell_p;
                trade.symbol = inner.symbol;
                trade.type = inner.type;
                trade.volume = inner.volume;
                temppos.push_back(trade);
                pos.insert(std::make_pair(inner.datetime,temppos));
            }else{
                pos[inner.datetime].push_back(inner);
            }
            
        }
        mergeSamePos.insert(std::make_pair(item.first,pos));
    }
    
    for(auto & item : mergeSamePos){
        std::unordered_map<int64_t,PriceVolum> tempPV;
        for(auto & inner : item.second){
            double  price = 0.0;
            int64_t volume = 0;
            PriceVolum PV = {};
            for(auto & xin : inner.second){
                
                price   += xin.price;
                volume  += xin.volume;
            }
            PV.price  = price / inner.second.size();
            PV.volume = volume / inner.second.size();
            PV.datetime = inner.second[0].datetime;
            PV.symbol  = inner.second[0].symbol;

            tempPV.insert(std::make_pair(inner.first,PV));
        }

        resUnmap.insert(std::make_pair(item.first,tempPV));
    }
}

void FuturePrice::makePVPos(){


    for(auto & item : resUnmap){

        std::vector<PriceVolum> tempvp = {};
        for(auto & inner : item.second){
            tempvp.push_back(inner.second);
        }
        lastUnmap.insert(std::make_pair(item.first,tempvp));
        
    }
    for(auto & item : lastUnmap){
        std::stable_sort(item.second.begin(),item.second.end(),PVcomp);
    }
    

}

void FuturePrice::makeKeyValue(){

    for(auto& item : tradeV){

        if(!middlePos.count(item.symbol)){
            std::vector<Trade> tempPV = {};
            Trade tempTrde = {};
            tempTrde.buy_id = item.buy_id;
            tempTrde.buy_p  = item.buy_p;
            tempTrde.datetime = item.datetime;
            tempTrde.price   = item.price;
            tempTrde.sale_id = item.sale_id;
            tempTrde.sell_p  = item.sell_p;
            tempTrde.symbol  = item.symbol;
            tempTrde.type    = item.type;
            tempTrde.volume  = item.volume;
            tempPV.push_back(tempTrde);

            middlePos.insert(std::make_pair(item.symbol,tempPV));
        }else{
            middlePos[item.symbol].push_back(item);
        }

    }

}



FuturePrice::~FuturePrice(){

}