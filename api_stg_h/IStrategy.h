//IStrategy.h
#ifndef _I_STRATEGY_H_
#define _I_STRATEGY_H_

#include <memory>
#include "stgTypes.h"
#include <string>

class ISysContext;

class IStrategy
{

public:
    /**
     * @brief Construct a new Strategy object
     *
     * @param name
     */
    //IStrategy(std::string name);
    /**
     * @brief Destroy the Strategy object
     *
     */
   //virtual ~IStrategy();

    virtual void pre_start(ISysContext* pSysContext) {}

    /**
     * @brief
     *
     * @param call_back
     */
//    virtual void addThread(std::function<void()> call_back);
    /**
     * @brief Get the Position object
     *
     */
    //virtual void getPosition(){};

     /**
     * @brief
     *
     * @param data
     */
    virtual void handle_data(const MarketDataField& data){};

   
    /**
     * @brief
     *
     */
    //virtual void handle_data_from_file() {};
   

    /**
     * @brief
     *
     */
    virtual void handle_start(){};
    /**
     * @brief
     *
     */
    virtual void handle_stop(){};
    /**
     * @brief
     *
     */
    //virtual void handle_strategyCon(){};
    /**
     * @brief
     *
     */
    virtual void handle_timer(){};
    /**
     * @brief
     *
     * @return true 已停止
     * @return false 正在运行
     */
    //virtual bool isStopped(){};
    /**
     * @brief
     *
     */
    virtual void registerTimer(){};
    /**
     * @brief
     *
     */
    virtual void runTrader(){};
    /**
     * @brief
     *
     */
    virtual void runNewCombo(){};
   
    /**
     * @brief 交易开始后的回调函数
     *
     */
    virtual void startOfTheDay(){};
    /**
     * @brief 交易结束后的回调函数
     *
     */
    virtual void endOfTheDay(){};
    /**
     * @brief 初始化和上场数据
     *
     */
    virtual void initEnv(){};
    /**
     * @brief Get the Cfg object
     *
     * @return true
     * @return false
     */
    // virtual bool getCfg(std::string name, int& value){};
    // virtual bool getCfg(std::string name, std::string& value){};
    // virtual bool getCfg(std::string name, double& value){};
    /**
     * @brief Get the Log object
     *
     */
//    virtual std::shared_ptr<spdlog::logger> getLog();
    /**
     * @brief 等待策略线程结束
     *
     */
    virtual void join(){};

   // virtual std::string getName(){};

    virtual void initialLog(){};

    



protected:
    uint32_t m_status   = 0;  // 0, init; 1, ready
    

private:
    int _cur_stock_volume_info = 0;
    int _stock_volume          = 0;
    int _server_score          = 0;
    int _score_info1           = 0;


    std::string _stg_name      = "";
    bool _stoped               = true;
};

extern "C" IStrategy * CreateStrategy(const char* jsonCfg);
extern "C" IStrategy * CreateStrategyWithDate(const char* jsonCfg, std::string date);

#endif // end _I_STRATEGY_H_
