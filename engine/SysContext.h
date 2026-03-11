//SysContext.h 
#pragma once
#include <ISysContext.h>
#include "DataStreamManager.h"
#include <stgTypes.h>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include "SpdLogger.h"

const int DEF_WIN = 30000;


class SysContext : public ISysContext
{
public:

    SysContext(std::string configStr);

    logger_t m_logger;

    std::vector<Trade> trades;

    std::vector<std::string> filepaths;

    std::map<std::string,std::vector<std::string>> tradePathMp;

    std::vector<std::string> tradeDatePaths;


    // 回测核心模块
    DataStreamManager * streamManager;
  

    // 数据的目录
    std::string dataPath;

    // 结果目录
    std::string resultPath;

    // 交易的日期
    std::string tradeDate;

    std::string tradedatepath;


    
    virtual int Init(IStrategy* pIStrategy) override;

    virtual int Start() override ;

    void readTradeDate(std::string tradepath);

    ~SysContext();
   

private:
   
    IStrategy* m_pIStrategy = nullptr;


};
