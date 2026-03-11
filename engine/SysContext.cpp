//SysContext.cpp
#include <cstdio>
#include <cassert>
#include "SysContext.h"
#include <unistd.h>
#include <IStrategy.h>
#include "common.h"
#include <sstream>
#include <fstream>
#include <thread>
#include "MiscUtils.h"
#include <json.hpp>
#include <iostream>
#include <fstream>

using nmjson = nlohmann::json;
using namespace std;

SysContext::SysContext(std::string configStr) {
    
    
    std::ifstream ifs(configStr);
    nmjson jsonCfg;
    ifs >> jsonCfg;

    std::string tradeDate = jsonCfg["tradeDate"];    // 交易日期
    std::string logName = "SysContext_" + tradeDate;
    std::string logFile = "tiger_" + tradeDate + ".log";
    m_logger = CreateLogger(SYNC_FILE, logName.c_str(), logFile.c_str(), PATTERN_US);
    m_logger->info("SysContext::SysContext()");

    std::string dataPath = jsonCfg["dataPath"];      // 数据路径

    std::string resultPath = jsonCfg["resultPath"];  // 结果路径

    tradedatepath = jsonCfg["tradeDatePath"];

    readTradeDate(tradedatepath);

    for(auto item : tradeDatePaths){
        std::string str = dataPath + item;

        std::vector<std::string> temppath;
        
        if(!get_all_files(str,temppath)){   //filepaths
            m_logger->error("read json config file failed, dataPath  {}", dataPath);
        }
        tradePathMp.insert(std::make_pair(item,temppath));

        for(auto inner : temppath){
            std::cout<<"exec source file date: "<<item<<" exec source  file: "<<inner<<std::endl;
        }
    }
    

    streamManager = nullptr;

}


void SysContext::readTradeDate(std::string tradepath){

    std::ifstream _csvInput(tradepath);

    std::string row;

    int number = -1;
     while (getline(_csvInput,row))
     {
         std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 1);
         if(number == -1){
             number++;
             continue;
         }else{
             if(fields[0] != ""){
                 tradeDatePaths.push_back(fields[0]);
             }
             
         }
     }
     
}


int SysContext::Init(IStrategy* pIStrategy){

    assert(pIStrategy);
    m_logger->info("SysContext::Init()");
    m_pIStrategy = pIStrategy;
    return 0;
}




int SysContext::Start()
{
    printf("SysContext::Start() \n");
   
    for(auto item : tradePathMp){
        

        if(streamManager != nullptr){
            delete streamManager;
            streamManager = new DataStreamManager(item.second,item.first);
        }else{
            streamManager = new DataStreamManager(item.second,item.first);  //"20190103"
        }

        //streamManager = new DataStreamManager(tradePathMp["20190103"],"20190103");

        
        struct  MarketDataField dataField = {};

        dataField.datetime = item.first;
        //dataField.datetime = "20190103";
        dataField.Is_NextDay = true;
        m_pIStrategy->handle_data(dataField);

        int number = 1;

        while(streamManager->stillTrading) {
            std::string type;
            Trade trade;
            Order order;
            Tick  tick;
            
            if (streamManager->toTheNext(type, tick, trade, order)){
                //order、trade、tick，分别为1，2，3

                if(type == "trade") {
                    // std::cout<<"number is: "<<number++<<std::endl;
                    struct  MarketDataField dataField = {};
                    dataField.datatype = 2;
                    dataField.trade.symbol = trade.symbol;
                    dataField.trade.price = trade.price;
                    dataField.trade.volume = trade.volume;
                    dataField.trade.type   = trade.type;
                    dataField.trade.sale_id = trade.sale_id;
                    dataField.trade.sell_p = trade.sell_p;
                    dataField.trade.buy_id = trade.buy_id;
                    dataField.trade.buy_p = trade.buy_p;
                    dataField.trade.datetime = trade.datetime;
                    dataField.Is_NextDay = false;
                    m_pIStrategy->handle_data(dataField);
                } else if(type == "order") {
                    struct  MarketDataField dataField = {};
                    dataField.datatype = 1;
                    dataField.order.ApplSeqNum = order.ApplSeqNum;
                    dataField.order.symbol = order.symbol;
                    dataField.order.price = order.price;
                    dataField.order.orderQty = order.orderQty;
                    dataField.order.side = order.side;
                    dataField.order.datetime = order.datetime;
                    dataField.Is_NextDay = false;
                    dataField.order.ordType = order.ordType;
                    dataField.order.entrust_type = order.entrust_type;
                    m_pIStrategy->handle_data(dataField);
                    
                } else if(type == "tick") {
                    struct  MarketDataField dataField = {};
                    dataField.datatype = 3;
                    dataField.tick.datetime = tick.datetime;
                    dataField.tick.price = tick.price;
                    dataField.tick.total_volume = tick.total_volume;
                    dataField.tick.value = tick.value;
                    dataField.tick.asks = tick.asks;
                    dataField.tick.bids = tick.bids;
                    dataField.tick.symbol = tick.symbol;
                    dataField.Is_NextDay = false;
                    m_pIStrategy->handle_data(dataField);
                } 
            }else{
                int64_t t2 = GetUnixTimestampMS();
                std::cout<<"run one day data total use time:  "<<t2 - streamManager->t1<<std::endl;
                streamManager->stillTrading = false;
                
            }

        }

    }
    
    
   

    return 0;
}






SysContext::~SysContext() {

}

// ISysContext }}

