#ifndef _FUTURE_PRICE_H_
#define _FUTURE_PRICE_H_
#include <stgTypes.h>
#include <map>
#include <fstream>
#include "common.h"
#include <unordered_map>


class FuturePrice{
    public:

    FuturePrice(std::vector<std::string> tradepaths);

    ~FuturePrice();

    void readTradeFile(std::vector<std::string> tradepaths);


    void makeKeyValue();

    void makeResult();

    void makePVPos();

    std::unordered_map<int,std::vector<PriceVolum>> getPVFunction();


    std::vector<Trade> tradeV = {};

    std::ofstream csvINput;

    std::string path;

    std::vector<Trade> tempVector = {}; 

    std::unordered_map<int,std::unordered_map<int64_t,std::vector<Trade>>> mergeSamePos;

    std::map<std::string,std::vector<Trade>> orderedTradeMp;

    std::map<int,std::vector<Trade>> diffSymbolMp;

    std::unordered_map<int,std::vector<Trade>> middlePos;

    std::unordered_map<int,std::unordered_map<int64_t,PriceVolum>> resUnmap;

    std::unordered_map<int,std::vector<PriceVolum>> lastUnmap;

    std::vector<PriceVolum> detailedPV;

};


#endif