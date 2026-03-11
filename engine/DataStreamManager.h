/*
 * @Description: 
 * @Version: 1.0
 * @Author: jiangc
 * @Date: 2022-01-26 14:59:05
 * @LastEditors: jiangc
 * @LastEditTime: 2022-02-10 18:07:59
 */

#include <string>
#include <cstring>
#include <vector>
#include <algorithm> 
#include <queue>
#include <set>
#include <unordered_map>
#include <regex.h>
#include "stgTypes.h"
#include "common.h"

#include <MiscUtils.h>
#include "SpdLogger.h"

class DataStreamManager {

public:
    logger_t m_logger;

    // 是否还在交易
    bool stillTrading;
    int64_t t1 = 0;

    std::vector<Tick> tickV = {};

    std::vector<Order> orderV = {};

    std::vector<Trade> tradeV = {};

    std::queue<Tick>  tickPop = {};

    std::queue<Trade> tradePop = {};

    std::queue<Order>  orderPop = {};

  

    DataStreamManager(std::vector<std::string> file_paths, std::string datetime);

    /**
     * 读取trade
     * @param mSymbol
     * @param dataPath 数据路径
     * @param tradeDate 交易日期
     * @return
     */
    void readTrades(std::string filePath);


    /**
     * 读取orderBook
     * @param mSymbol
     * @param dataPath 数据路径
     * @param tradeDate 交易日期
     * @return
     */
    void readTick(std::string filePath);

    void readOrder(std::string filePath);

    void readOrderSH(std::string filePath);


    bool toTheNext(std::string &type, Tick &tick, Trade &trade, Order &order);


    ~DataStreamManager();

};
