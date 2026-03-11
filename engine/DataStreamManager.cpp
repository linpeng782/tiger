
#include "DataStreamManager.h"
#include "common.h"
#include <stgTypes.h>
#include <sstream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <dirent.h>
#include <iomanip>
#include <iostream>
#include "MiscUtils.h"
#include <malloc.h>
#include <math.h>
using namespace std;

#define ORDERUPDATE_DELAY orderUpdateLatencies
#define ORDERBOOK_DELAY orderBookLatencies + 1
#define TRADE_DELAY tradeLatencies + 2
#define ERROE_DELAY errorInfoLatencies + 3


bool tickcomp(Tick tickstart, Tick tickend) {
    return (tickstart.datetime < tickend.datetime);
}

bool ordercomp(Order ordersm, Order ordermx) {
    return (ordersm.datetime < ordermx.datetime);
}

bool ordercompseq(Order ordersm, Order ordermx) {
    return (ordersm.ApplSeqNum < ordermx.ApplSeqNum);
}


bool tradecomp(Trade Tradesm, Trade Trademx) {
    return (Tradesm.datetime < Trademx.datetime);
}

bool mintimecomp(int64_t t1, int64_t t2) {
    return (t1 < t2);
}


DataStreamManager::DataStreamManager(std::vector<std::string> file_paths, std::string datetime){
	
	std::string tradeDate = datetime;
    std::string logName = "DataStreamManager_" + tradeDate;
    std::string logFile = "tiger_" + tradeDate + ".log";
    m_logger = CreateLogger(SYNC_FILE, logName.c_str(), logFile.c_str(), PATTERN_US);
	
    m_logger->info("DataStreamManager::DataStreamManager()");
	
    // 遍历路径集合
    t1 = GetUnixTimestampMS();
    std::cout<<"start time is "<<t1<<std::endl;
    for(auto & item : file_paths){
        if(item.find("_MarketData") != item.npos){ //_tick_
            std::cout<<"tick start!!"<<endl;
            readTick(item);
            std::cout<<"tick end!!"<<endl;
        }else if(item.find("_order_sz_") != item.npos){
            std::cout<<"sz order start!!"<<endl;
            readOrder(item);
            std::cout<<"sz order end!!"<<endl;
	   
        }else if(item.find("_order_sh_") != item.npos){
            std::cout<<"sh order start!!"<<endl;
            readOrderSH(item);
            std::cout<<"sh order end!!"<<endl;
        }else{
            std::cout<<"trade start!!"<<endl;
            readTrades(item);
            std::cout<<"trade end!!"<<endl;
        }
    }
    std::stable_sort(tickV.begin(), tickV.end(), tickcomp);
    std::stable_sort(orderV.begin(), orderV.end(), ordercompseq);
    std::stable_sort(orderV.begin(), orderV.end(), ordercomp);
    std::stable_sort(tradeV.begin(), tradeV.end(), tradecomp);

    

    for(auto & item : tickV){
        tickPop.push(item);
    }


    tickV.clear();
    tickV.shrink_to_fit();

    for(auto & item : orderV){
        orderPop.push(item);
    }

    orderV.clear();
    orderV.shrink_to_fit();

    for(auto & item : tradeV){
        tradePop.push(item);
    }
    tradeV.clear();
    tradeV.shrink_to_fit();
    stillTrading = true;
    std::cout<<"Datamanager init complete!!!"<<std::endl;

}



void DataStreamManager::readTrades(std::string filePath) {

    std::ifstream _csvInput(filePath);
    std::string row;
    int64_t number = 1;

    while (getline(_csvInput, row)) {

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
    std::cout<<"source tradeV size: "<<tradeV.size()<<std::endl;

}

void DataStreamManager::readOrder(std::string filePath){

    std::ifstream _csvInput(filePath);
    std::string row;
    int64_t number = 1;

    while (getline(_csvInput, row)) {
        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 12);
        if(number++ == 1){
            continue;
        }

        if(std::stol(fields[6]) < 0){
            continue;
        }
        struct Order  order = {};

        order.ApplSeqNum = std::stol(fields[1]);
        order.symbol = std::stoi(fields[3]);
        double tempprice = std::stof(fields[5]);
        order.price = round(tempprice * 10000 * 100) / 100;
        order.orderQty = std::stol(fields[6]);
        order.side = std::stoi(fields[7]);
        std::string strtime = replace_all(fields[8],":","");
        if(std::stoi(fields[9]) != 50){
            order.entrust_type = 49;
        }
        else
        {
            order.entrust_type = 50;
        }

        order.datetime = std::stol(replace_all(strtime,".",""));
        if(fields[12] == "A"){
            order.ordType = 1;
        }
        else if(fields[12] == "D")
        {
            order.ordType = -1;
        }
        //order.ordType = 1;
	    orderV.push_back(order);
    }
    std::cout<<"SZ  source orderV size: "<<orderV.size()<<std::endl;
}

void DataStreamManager::readOrderSH(std::string filePath){

    std::ifstream _csvInput(filePath);
    std::string row;
    int64_t number = 1;

    while (getline(_csvInput, row)) {
        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 12);
        if(number++ == 1){
            continue;
        }

        if(std::stol(fields[8]) < 0){
            continue;
        }
        struct Order  order = {};

        order.ApplSeqNum = std::stol(fields[6]);
        order.symbol = std::stoi(fields[3]);
        double tempprice = std::stof(fields[7]);
        order.price = round(tempprice * 10000 * 100) / 100;
        order.orderQty = std::stol(fields[8]);
        if(fields[9] == "B"){
            order.side = 49;
        }
        else if(fields[9] == "S")
        {
            order.side = 50;
        }
        order.entrust_type = 50;
        //order.side = std::stoi(fields[9]);
        std::string strtime = replace_all(fields[4],":","");
        order.datetime = std::stol(replace_all(strtime,".",""));
        if(fields[5] == "A"){
            order.ordType = 1;
        }
        else if(fields[5] == "D")
        {
            order.ordType = -1;
        }
        //order.ordType = 1;
	    orderV.push_back(order);
    }
    std::cout<<"SH  source orderV size: "<<orderV.size()<<std::endl;

}


void DataStreamManager::readTick(std::string filePath) {

    std::ifstream _csvInput(filePath);
    std::string row;
	int64_t number = 1;
    while (getline(_csvInput, row)) {
        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 45);

        if(number++ == 1){
            continue;
        }

        if(std::stol(fields[2]) < 0 || std::stol(fields[3]) < 0){
            continue;
        }

        struct Tick  tempTick = {};
        tempTick.asks.resize(10);
        tempTick.bids.resize(10);
        std::string temptime = replace_all(fields[0],":","") ;
        if(temptime == ""){
            continue;
        }
        temptime = replace_all(temptime,".","");
        tempTick.datetime = stol(temptime);
        
        
        double testvalue = std::stof(fields[1]);
        tempTick.price = round(testvalue  * 10000 * 100) / 100;
        //std::string str = to_string(tempTick.price);
        // if(number >= 2326928 && number <= 2326933){
        //     std::cout<<"value is : "<<str<<" stof after value is: "<<tempTick.price<<"  nest value: "<<std::stof(fields[1])<<std::endl;
           
        // }
        //////////////////////////////////////////////////////////////

        if(std::stof(fields[2]) <= 0 || std::stof(fields[3]) <= 0){
            continue;
        }

        if(fields[2] == ""){
            tempTick.total_volume = 0;
        }else{
            tempTick.total_volume = std::stol(fields[2]);
        }
        
        if(fields[3] == ""){
            tempTick.value = 0;
        }else{
            tempTick.value = std::stol(fields[3]);
        }
        

       //std::cout<<"vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv: "<<fields[4]<<"    "<<fields[5]<<"     "<<fields[6]<<endl;
        
        if(fields[4] == ""){
            tempTick.asks[0].Price = 0;
        }else{
            tempTick.asks[0].Price = std::stof(fields[4]) * 10000;
        }
        
        if(fields[5] == ""){
            tempTick.asks[0].Quantity = 0;
        }else{
            tempTick.asks[0].Quantity = std::stol(fields[5]);
        }

        if(fields[6] == ""){
            tempTick.asks[1].Price = 0;
        }else{
            tempTick.asks[1].Price = std::stof(fields[6]) * 10000;
        }

        if(fields[7] == ""){
            tempTick.asks[1].Quantity = 0;
        }else{
            tempTick.asks[1].Quantity = std::stol(fields[7]);
        }

        if(fields[8] == ""){
            tempTick.asks[2].Price = 0;
        }else{
            tempTick.asks[2].Price = std::stof(fields[8]) * 10000;
        }

        if(fields[9] == ""){
            tempTick.asks[2].Quantity = 0;
        }else{
            tempTick.asks[2].Quantity = std::stol(fields[9]);
        }
        

        if(fields[10] == ""){
            tempTick.asks[3].Price = 0;
        }else{
            tempTick.asks[3].Price = std::stof(fields[10]) * 10000;
        }

        if(fields[11] == ""){
            tempTick.asks[3].Quantity = 0;
        }else{
            tempTick.asks[3].Quantity = std::stol(fields[11]);
        }

        if(fields[12] == ""){
            tempTick.asks[4].Price = 0;
        }else{
            tempTick.asks[4].Price = std::stof(fields[12]) * 10000;
        }

        if(fields[13] == ""){
            tempTick.asks[4].Quantity = 0;
        }else{
            tempTick.asks[4].Quantity = std::stol(fields[13]);
        }

        ////////////////////////////////五档行情 START/////////////////////////////////////////////////////////
        
        // if(fields[14] == ""){
        //     tempTick.bids[0].Price = 0;
        // }else{
        //     tempTick.bids[0].Price = std::stof(fields[14]) * 10000;
        // }

        // if(fields[15] == ""){
        //     tempTick.bids[0].Quantity = 0;
        // }else{
        //     tempTick.bids[0].Quantity = std::stol(fields[15]);
        // }
        
        // if(fields[16] == ""){
        //     tempTick.bids[1].Price = 0;
        // }else{
        //     tempTick.bids[1].Price = std::stof(fields[16]) * 10000;
        // }

        // if(fields[17] == ""){
        //     tempTick.bids[1].Quantity = 0;
        // }else{
        //     tempTick.bids[1].Quantity = std::stol(fields[17]);
        // }
        

        // if(fields[18] == ""){
        //     tempTick.bids[2].Price = 0;
        // }else{
        //     tempTick.bids[2].Price = std::stof(fields[18]) * 10000;
        // }

        // if(fields[19] == ""){
        //     tempTick.bids[2].Quantity = 0;
        // }else{
        //     tempTick.bids[2].Quantity = std::stol(fields[19]);
        // }
        
        // if(fields[20] == ""){
        //     tempTick.bids[3].Price = 0;
        // }else{
        //     tempTick.bids[3].Price = std::stof(fields[20]) * 10000;
        // }

        // if(fields[21] == ""){
        //     tempTick.bids[3].Quantity = 0;
        // }else{
        //     tempTick.bids[3].Quantity = std::stol(fields[21]);
        // }
        
        // if(fields[22] == ""){
        //     tempTick.bids[4].Price = 0;
        // }else{
        //     tempTick.bids[4].Price = std::stof(fields[22]) * 10000;
        // }

        // if(fields[23] == ""){
        //     tempTick.bids[4].Quantity = 0;
        // }else{
        //     tempTick.bids[4].Quantity = std::stol(fields[23]);
        // }
        ////////////////////////////////////////////////五档行情 END//////////////////////////////////////////////
        
        

        if(fields[14] == ""){
            tempTick.asks[5].Price = 0;
        }else{
            tempTick.asks[5].Price = std::stof(fields[14]) * 10000;
        }

        if(fields[15] == ""){
            tempTick.asks[5].Quantity = 0;
        }else{
            tempTick.asks[5].Quantity = std::stol(fields[15]);
        }
    
        if(fields[16] == ""){
           // std::cout<<"pppppppp::::::::::::::::::: "<<fields[16]<<std::endl;
            tempTick.asks[6].Price = 0;
        }else{
           // std::cout<<"ppppppppelseelseelseelseelseelse "<<fields[16]<<std::endl;
            tempTick.asks[6].Price = std::stof(fields[16]) * 10000;
        }

        if(fields[17] == ""){
            tempTick.asks[6].Quantity = 0;
        }else{
            tempTick.asks[6].Quantity = std::stol(fields[17]);
        }

        if(fields[18] == ""){
            tempTick.asks[7].Price = 0;
        }else{
            tempTick.asks[7].Price = std::stof(fields[18]) * 10000;
        }

        if(fields[19] == ""){
            tempTick.asks[7].Quantity = 0;
        }else{
            tempTick.asks[7].Quantity = std::stol(fields[19]);
        }

        if(fields[20] == ""){
            tempTick.asks[8].Price = 0;
        }else{
            tempTick.asks[8].Price = std::stof(fields[20]) * 10000;
        }

        if(fields[21] == ""){
            tempTick.asks[8].Quantity = 0;
        }else{
            tempTick.asks[8].Quantity = std::stol(fields[21]);
        }


        if(fields[22] == ""){
            tempTick.asks[9].Price = 0;
        }else{
            tempTick.asks[9].Price = std::stof(fields[22]) * 10000;
        }

        if(fields[23] == ""){
            tempTick.asks[9].Quantity = 0;
        }else{
            tempTick.asks[9].Quantity = std::stol(fields[23]);
        }
        

        if(fields[24] == ""){
            tempTick.bids[0].Price = 0;
        }else{
            tempTick.bids[0].Price = std::stof(fields[24]) * 10000;
        }

        if(fields[25] == ""){
            tempTick.bids[0].Quantity = 0;
        }else{
            tempTick.bids[0].Quantity = std::stol(fields[25]);
        }
        
        if(fields[26] == ""){
            tempTick.bids[1].Price = 0;
        }else{
            tempTick.bids[1].Price = std::stof(fields[26]) * 10000;
        }

        if(fields[27] == ""){
            tempTick.bids[1].Quantity = 0;
        }else{
            tempTick.bids[1].Quantity = std::stol(fields[27]);
        }
        

        if(fields[28] == ""){
            tempTick.bids[2].Price = 0;
        }else{
            tempTick.bids[2].Price = std::stof(fields[28]) * 10000;
        }

        if(fields[29] == ""){
            tempTick.bids[2].Quantity = 0;
        }else{
            tempTick.bids[2].Quantity = std::stol(fields[29]);
        }
        
        if(fields[30] == ""){
            tempTick.bids[3].Price = 0;
        }else{
            tempTick.bids[3].Price = std::stof(fields[30]) * 10000;
        }

        if(fields[31] == ""){
            tempTick.bids[3].Quantity = 0;
        }else{
            tempTick.bids[3].Quantity = std::stol(fields[31]);
        }
        
        if(fields[32] == ""){
            tempTick.bids[4].Price = 0;
        }else{
            tempTick.bids[4].Price = std::stof(fields[32]) * 10000;
        }

        if(fields[33] == ""){
            tempTick.bids[4].Quantity = 0;
        }else{
            tempTick.bids[4].Quantity = std::stol(fields[33]);
        }
        
        if(fields[34] == ""){
            tempTick.bids[5].Price = 0;
        }else{
            tempTick.bids[5].Price = std::stof(fields[34]) * 10000;
        }

        if(fields[35] == ""){
            tempTick.bids[5].Quantity = 0;
        }else{
            tempTick.bids[5].Quantity = std::stol(fields[35]);
        }
        
        if(fields[36] == ""){
            tempTick.bids[6].Price = 0;
        }else{
            tempTick.bids[6].Price = std::stof(fields[36]) * 10000;
        }

        if(fields[37] == ""){
            tempTick.bids[6].Quantity = 0;
        }else{
            tempTick.bids[6].Quantity = std::stol(fields[37]);
        }

        if(fields[38] == ""){
            tempTick.bids[7].Price = 0;
        }else{
            tempTick.bids[7].Price = std::stof(fields[38]) * 10000;
        }

        if(fields[39] == ""){
            tempTick.bids[7].Quantity = 0;
        }else{
            tempTick.bids[7].Quantity = std::stol(fields[39]);
        }
   

        if(fields[40] == ""){
            tempTick.bids[8].Price = 0;
        }else{
            tempTick.bids[8].Price = std::stof(fields[40]) * 10000;
        }

        if(fields[41] == ""){
            tempTick.bids[8].Quantity = 0;
        }else{
            tempTick.bids[8].Quantity = std::stol(fields[41]);
        }


        if(fields[42] == ""){
            tempTick.bids[9].Price = 0;
        }else{
            tempTick.bids[9].Price = std::stof(fields[42]) * 10000;
        }

        if(fields[43] == ""){
            tempTick.bids[9].Quantity = 0;
        }else{
            tempTick.bids[9].Quantity = std::stol(fields[43]);
        }

        

        tempTick.symbol = std::stoi(fields[44]); //26 FOR 5 档
        //std::cout<<"dddddddddddddd: "<<tempTick.symbol<<" "<<std::endl;

        tickV.push_back(tempTick);
    }
    std::cout<<"source tickV size: "<<tickV.size()<<std::endl;

}



bool DataStreamManager::toTheNext(std::string &type, Tick &tick, Trade &trade, Order &order) {

    if(!tickPop.empty() && !tradePop.empty() && !orderPop.empty()){
        Tick temptick = tickPop.front();
        Trade  temptrade  = tradePop.front();
        Order  temporder  = orderPop.front();
        std::vector<int64_t> mintime = {};
        mintime.push_back(temptick.datetime);
        mintime.push_back(temporder.datetime);
        mintime.push_back(temptrade.datetime);
        
        std::stable_sort(mintime.begin(), mintime.end(), mintimecomp);

        if(temptick.datetime == mintime[0]){
            type = "tick";
            tick = temptick;
            tickPop.pop();
        }else if(temporder.datetime == mintime[0]){
            type = "order";
            order = temporder;
            orderPop.pop();
        }else{
            type = "trade";
            trade = temptrade;
            tradePop.pop();
        }
        return true;
    }else if(!tickPop.empty() && !tradePop.empty() && orderPop.empty()){
        Tick temptick = tickPop.front();
        Trade  temptrade  = tradePop.front();
        if(temptick.datetime <= temptrade.datetime){
            type = "tick";
            tick = temptick;
            tickPop.pop();
        }else{
            type = "trade";
            trade = temptrade;
            tradePop.pop();
        }
        return true;
    }else if(!tickPop.empty() && tradePop.empty() && !orderPop.empty()){
        Tick temptick = tickPop.front();
        Order  temporder  = orderPop.front();
        if(temptick.datetime <= temporder.datetime){
            type = "tick";
            tick = temptick;
            tickPop.pop();
        }else{
            type = "order";
            order = temporder;
            orderPop.pop();
        }
        return true;
    }else if(tickPop.empty() && !tradePop.empty() && !orderPop.empty()){
        Trade  temptrade  = tradePop.front();
        Order  temporder  = orderPop.front();
        if(temporder.datetime <= temptrade.datetime){
            type = "order";
            order = temporder;
            orderPop.pop();
        }else{
            type = "trade";
            trade = temptrade;
            tradePop.pop();
        }
        return true;
    }else if(tickPop.empty() && tradePop.empty() && !orderPop.empty()){
        type = "order";
        order = orderPop.front();
        orderPop.pop();
        return true;
    }else if(tickPop.empty() && !tradePop.empty() && orderPop.empty()){
        type = "trade";
        trade = tradePop.front();;
        tradePop.pop();
        return true;
    }else if(!tickPop.empty() && tradePop.empty() && orderPop.empty()){
        type = "tick";
        tick = tickPop.front();
        tickPop.pop();
        return true;
    }

    return false;
}

DataStreamManager::~DataStreamManager() {

}

