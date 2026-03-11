
#pragma once

#include <string>
//#include <LightGBM/c_api.h>
#include "hfs_osc.h"
//#include "load_hist_data.h"
#include <queue>
#include <unordered_map>
#include <map>
#include<mutex>
#include <fstream>
#include <IStrategy.h>
#include "futurePrice.h"

#define StockNum 6000
using namespace std;

class ZBOrderData
{
    public:
    long long EntrustBuyAmount = 0;
    long long EntrustSellAmount = 0;
    int EntrustQty = 0;
    int EntrustBuyQty = 0;
    int EntrustSellQty = 0;
    int EntrustPrice = 0;
    int ZB_Entrustprice = 0;
    int timeStamp;
    int mTime = 0;
    int numB = 0;//++
    int numS = 0;//++
    int EntrustPriceChange = 0;
    int VWAP_order_300 = 0;
    int VWAP_order_buy_300 = 0;
    int VWAP_order_sell_300 = 0;
    int sum_order_vol_300 = 0;
    int sum_order_buy_vol_300 = 0;
    int sum_order_sell_vol_300 = 0;
    double trade_order_vol_ratio_300 = 0.0;
    double trade_order_buy_vol_ratio_300 = 0.0;
    double trade_order_sell_vol_ratio_300 = 0.0;
    double order_spread_300 = 0.0;
    double trade_order_vol_ratio_300_avg = 0.0;
    double trade_order_buy_vol_ratio_300_avg = 0.0;
    double trade_order_sell_vol_ratio_300_avg = 0.0;
    double order_spread_300_avg = 0.0;
    int cancel_order_vol = 0;
    int cancel_order_volB = 0;
    int cancel_order_volS = 0;
    int cancel_order_vol_real = 0;
    int cancel_order_volB_real = 0;
    int cancel_order_volS_real = 0;
    int cancel_order_vol_unreal = 0;
    int cancel_order_volB_unreal = 0;
    int cancel_order_volS_unreal = 0;
    int cancel_order_vol_unconscious = 0;
    int cancel_order_volB_unconscious = 0;
    int cancel_order_volS_unconscious = 0;
    double cancel_ratio_300 = 0.0;
    double cancel_buy_ratio_300 = 0.0;
    double cancel_sell_ratio_300 = 0.0;
    double invisible_net_ratio_300 = 0.0;
    double cancel_ratio_300_avg = 0.0;
    double cancel_buy_ratio_300_avg = 0.0;
    double cancel_sell_ratio_300_avg = 0.0;
    int anxious_volB = 0;
    int anxious_volS = 0;
    int willing_volB = 0;
    int willing_volS = 0;
    int iceberg_volB = 0;
    int iceberg_volS = 0;

    int trade_price = 0;
    int trade_TWAP_300 = 0;
    int trade_price_change = 0;
    int trade_dprice_TWAP_300 = 0;
    int trade_abs_dprice_TWAP_300 = 0;

    int stra_num = 0;
    int stra_buy_num = 0;
    int stra_sell_num = 0;
    int stra_qty = 0;
    int buy_stra_qty = 0;
    int sell_stra_qty = 0;
    long long stra_BuyAmount = 0;
    long long stra_SellAmount = 0;
    long long stra_Amount = 0;
    double stra_num_ratio_300 = 0.0;
    double buy_stra_num_ratio_300 = 0.0;
    double sell_stra_num_ratio_300 = 0.0;
    double net_stra_num_ratio_300 = 0.0;
    double stra_qty_ratio_300 = 0.0;
    double buy_stra_qty_ratio_300 = 0.0;
    double sell_stra_qty_ratio_300 = 0.0;
    double net_stra_qty_ratio_300 = 0.0;
    double stra_num_ratio_300_avg = 0.0;
    double buy_stra_num_ratio_300_avg = 0.0;
    double sell_stra_num_ratio_300_avg = 0.0;
    double net_stra_num_ratio_300_avg = 0.0;
    double stra_qty_ratio_300_avg = 0.0;
    double buy_stra_qty_ratio_300_avg = 0.0;
    double sell_stra_qty_ratio_300_avg = 0.0;
    double net_stra_qty_ratio_300_avg = 0.0;

    int further_precent1_volB = 0;
    int further_precent1_volS = 0;

    double angle_state_trade_order_buy_sell_vol_ratio = 0.0;
    double angle_state_cancel_buy_sell_ratio = 0.0;
};

class ZBTickData
{
public:
	long long PriceVolSell = 0;
	long long PriceVolBuy = 0;
	int price = 0;
    int ZB_price = 0;
	int volumeB = 0;
	int volumeS = 0;
	int timeStamp;
    int mTime = 0;
    int volume = 0;
    int numB = 0;//++
    int numS = 0;//++
    int volumeB_A = 0;
    int volumeB_B = 0;
    int volumeS_A = 0;
    int volumeS_B = 0;
    int max_price_300 = 0;
    int min_price_300 = 0;
    int max_vol_300 = 0;
    int min_vol_300 = 0;
    int max_buy_vol_300 = 0;
    int min_buy_vol_300 = 0;
    int max_sell_vol_300 = 0;
    int min_sell_vol_300 = 0;
    int max_net_vol_300 = 0;
    int min_net_vol_300 = 0;   
    int VWAP_300 = 0;
    int TWAP_300 = 0;
    int dprice_VWAP_300 = 0;
    int abs_dprice_VWAP_300 = 0;
    int dprice_TWAP_300 = 0;
    int abs_dprice_TWAP_300 = 0;
    int dprice_up_VWAP_300 = 0;
    int dprice_down_VWAP_300 = 0;
    int dprice_up_TWAP_300 = 0;
    int dprice_down_TWAP_300 = 0;
    int earn_VWAP_buy_vol_300 = 0;
    int earn_VWAP_sell_vol_300 = 0;
    int earn_TWAP_buy_vol_300 = 0;
    int earn_TWAP_sell_vol_300 = 0;
    int volume_exceed_buy_1 = 0;
    int volume_exceed_buy_2 = 0;
    int volume_exceed_buy_3 = 0;
    int volume_exceed_sell_1 = 0;
    int volume_exceed_sell_2 = 0;
    int volume_exceed_sell_3 = 0;
    double EF_300 = 0.0;
    double EFVOL_300 = 0.0;
    double EFNUM_300 = 0.0;
    int PriceChange = 0;
    int PriceChange_UP = 0;
    int PriceChange_DOWN = 0;
    int VolChange = 0;
    int VolChangeB = 0;
    int VolChangeS = 0;
    int VolChangeN = 0;
    int sum_vol_300 = 0;
    int sum_net_vol_300 = 0;
    double sum_net_ratio_300 = 0.0;
    double sum_EF_300 = 0.0;
    double move_QRR_ratio_300 = 0.0;
    double move_net_QRR_ratio_300 = 0.0;
    double buy_move_QRR_ratio_300 = 0.0;
    double sell_move_QRR_ratio_300 = 0.0;
    double sum_buy_move_QRR_ratio_300 = 0.0;
    double sum_sell_move_QRR_ratio_300 = 0.0;
    double sum_move_QRR_ratio_300 = 0.0;
    double sum_move_net_QRR_ratio_300 = 0.0;
    double std_price_VWAP_300 = 0.0;
    double std_dprice_TWAP_300 = 0.0;
    double std_QRR_300 = 0.0;
    double HHI_all_300 = 0.0;
    double HHI_buy_300 = 0.0;
    double HHI_sell_300 = 0.0;
    double HHI_dprice_300 = 0.0;
    double HHI_dprice_up_300 = 0.0;
    double HHI_dprice_down_300 = 0.0;
    double sum_HHI_all_300 = 0.0;
    double sum_HHI_buy_300 = 0.0;
    double sum_HHI_sell_300 = 0.0;
    double sum_HHI_dprice_300 = 0.0;
    double sum_HHI_dprice_up_300 = 0.0;
    double sum_HHI_dprice_down_300 = 0.0;
    double inefficiency_vol_ratio_300 = 0.0;
    double inefficiency_buy_vol_ratio_300 = 0.0;
    double inefficiency_sell_vol_ratio_300 = 0.0;
    double sum_inefficiency_vol_ratio_300 = 0.0;
    double sum_inefficiency_buy_vol_ratio_300 = 0.0;
    double sum_inefficiency_sell_vol_ratio_300 = 0.0;
    double D_price = 0.0;//Duration
    double D_QRR = 0.0;
    double D_QRR_buy = 0.0;
    double D_QRR_sell = 0.0;
    double D_QRR_net = 0.0;
    double D_real_QRR = 0.0;
    double D_real_QRR_buy = 0.0;
    double D_real_QRR_sell = 0.0;
    double D_real_QRR_net = 0.0;
    int percent_90_volume = 0;
    int percent_90_volumeB = 0;
    int percent_90_volumeS = 0;
    int percent_25_volume = 0;
    int percent_25_volumeB = 0;
    int percent_25_volumeS = 0;

    double residual = 0.0;
    long long wait_numB = 0;
    long long wait_numS = 0;
    long long wait_numB_vol_weighted = 0;
    long long wait_numS_vol_weighted = 0;

    double dl_price = 0.0;
    double dl_price_up = 0.0;
    double dl_price_down = 0.0;
    double dl_QRR = 0.0;
    double dl_buy_QRR = 0.0;
    double dl_sell_QRR = 0.0;
    double dl_net_QRR = 0.0;
    double entropy1 = 0.0;
    double entropy2 = 0.0;
    double avg_entropy1_300 = 0.0;
    double avg_entropy2_300 = 0.0;

    double TWAP_VWAP_minus_diff = 1.0;
    double std_price_diff = 1.0;
    double std_dprice_diff = 1.0;
    double net_ratio_diff = 1.0;

    double DDTW_price = 0.0;
    double DDTW_vol = 0.0;
    double DDTW_net_vol = 0.0;
    double DDTW_EFVOL = 0.0;
    double DDTW_EF = 0.0;
    double DDTW_price_vol_bar = 0.0;
    double DDTW_EF_vol_bar = 0.0;
    double DDTW_EFVOL_vol_bar = 0.0;
    double DDTW_net_time_ratio = 0.0;

    int price_vol_bar = 0;
    double net_time_ratio_300 = 0.0;
    double EF_vol_bar_300 = 0.0;
    double EFVOL_vol_bar_300 = 0.0;

    double real_QRR = 0.0;
    double real_buy_QRR = 0.0;
    double real_sell_QRR = 0.0;
    double avg_real_QRR_300 = 0.0;
    double avg_real_buy_QRR_300 = 0.0;
    double avg_real_sell_QRR_300 = 0.0;
    double dl_real_QRR = 0.0;
    double dl_real_buy_QRR = 0.0;
    double dl_real_sell_QRR = 0.0;
    double dl_real_net_QRR = 0.0;

    double angle_state_EF_EFVOL = 0.0;
    double angle_state_buy_sell_move_ratio = 0.0;
    double angle_state_buy_sell_HHI = 0.0;
    double angle_state_up_down_HHI = 0.0;
    double angle_state_buy_sell_inefficiency = 0.0;

    double angle_state_move_300_900 = 0.0;
    double angle_state_buy_sell_QRR = 0.0;

    double entropy_vol_300 = 0.0;
    double entropy_volB_300 = 0.0;
    double entropy_volS_300 = 0.0;
    double entropy_dprice_300 = 0.0;
    double entropy_dprice_UP_300 = 0.0;
    double entropy_dprice_DOWN_300 = 0.0;

    double entropy_dprice_vol_300 = 0.0;
    double entropy_dprice_UP_volB_300 = 0.0;
    double entropy_dprice_DOWN_volS_300 = 0.0;

    double entropy_time_price_vol_bar_300 = 0.0;
    double entropy_timeB_price_vol_bar_300 = 0.0;
    double entropy_timeS_price_vol_bar_300 = 0.0;

    double avg_vol_allday = 0.0;
    double avg_vol_300 = 0.0;
    double dprice_TWAP_allday = 0.0;
    double EF_allday = 0.0;
    double EFVOL_allday = 0.0;
    double std_EF_300 = 0.0;
    double std_EFVOL_300 = 0.0;
    double inefficiency_vol_ratio_allday = 0.0;
    double inefficiency_buy_vol_ratio_allday = 0.0;
    double inefficiency_sell_vol_ratio_allday = 0.0;
    double std_inefficiency_vol_300 = 0.0;
    double std_inefficiency_volB_300 = 0.0;
    double std_inefficiency_volS_300 = 0.0;
};

class BidAskSnapData
{
public:
	int AskPrices[10];
	int BidPrices[10];
	int AskVol[10];
	int BidVol[10];
    int LastPrice;
    int TimeStamp;
    long long CumVol;
    double spread = 0.0;
    double HHI_ask_vol = 0.0;
    double HHI_bid_vol = 0.0;
    double std_bid_price = 0.0;
    double std_ask_price = 0.0;
    double skew_bid_price = 0.0;
    double skew_ask_price = 0.0;

    double std_bid_dprice = 0.0;
    double std_ask_dprice = 0.0;
    double skew_bid_dprice = 0.0;
    double skew_ask_dprice = 0.0;

    double real_mid_minus = 0.0;
    double span_odds_multiple = 0.0;
    double span_odds_disivise = 0.0;
    double ask_bid_ratio_percent1 = 0.0;
    double real_spread = 0.0;
    double percent1_resist_buy_vol_ratio = 0.0;
    double percent1_support_sell_vol_ratio = 0.0;
    double spread_avg_300 = 0.0;
    double HHI_ask_vol_avg_300 = 0.0;
    double HHI_bid_vol_avg_300 = 0.0;
    double real_mid_minus_avg_300 = 0.0;
    double span_odds_multiple_avg_300 = 0.0;
    double span_odds_disivise_avg_300 = 0.0;
    double ask_bid_ratio_percent1_avg_300 = 0.0;
    double real_spread_avg_300 = 0.0;

    double ask_pressure_price_ratio = 0.0;
    double ask_price_avg_std_ratio = 0.0;
    double bid_price_avg_std_ratio = 0.0;
    double ask_slope_percent1 = 0.0;
    double bid_slope_percent1 = 0.0;
    double ask_max_to_total_vol_ratio = 0.0;
    double bid_max_to_total_vol_ratio = 0.0;
    double ask_bid_max_vol_ratio = 0.0;
    double ask_bid_max_vol_ratio_avg_300 = 0.0;

    int tick_price_avg_300 = 0;
    int tick_dprice = 0;
    int tick_dprice_avg_300 = 0;
    int tick_abs_dprice_avg_300 = 0;

    double std_ask_price_avg_300 = 0.0;
    double std_bid_price_avg_300 = 0.0;
    double skew_ask_price_avg_300 = 0.0;
    double skew_bid_price_avg_300 = 0.0;
    double std_ask_dprice_avg_300 = 0.0;
    double std_bid_dprice_avg_300 = 0.0;
    double skew_ask_dprice_avg_300 = 0.0;
    double skew_bid_dprice_avg_300 = 0.0;

    double std_spread_300 = 0.0;
    double std_spread_avg_300 = 0.0;
    double ask_pressure_price_ratio_avg_300 = 0.0;

};

class ZVTickData
{
public:
	long long PriceVolSell = 0;
	long long PriceVolBuy = 0;
	int price = 0;
    int ZB_price = 0;
	int volumeB = 0;
	int volumeS = 0;
	int timeStamp;
    int mTime = 0;
    int volume = 0;
    int numB = 0;//++
    int numS = 0;//++
    int vol_no_Stamp = 0;
    int PriceChange = 0;
    double timechange = 0.0;
    double timeBchange = 0.0;
    double timeSchange = 0.0;
    int TWAP_vol_bar_300 = 0;
    int dprice_TWAP_vol_bar_300 = 0;
    int abs_dprice_TWAP_vol_bar_300 = 0;
    double last_seconds = 0.0;
    double last_secondsB = 0.0;
    double last_secondsS = 0.0;
    double TWAP_earned_timeB = 0.0;
    double TWAP_earned_timeS = 0.0;
    double last_seconds_avg_300 = 0.0;
    double last_secondsB_avg_300 = 0.0;
    double last_secondsS_avg_300 = 0.0;
    double D_price_vol_bar = 0.0;
    double D_time_vol_bar = 0.0;
    double D_timeB_vol_bar = 0.0;
    double D_timeS_vol_bar = 0.0;

    double entropy_time_vol_bar = 0.0;
    double entropy_timeB_vol_bar = 0.0;
    double entropy_timeS_vol_bar = 0.0;
};

class ZPTickData
{
public:
	long long PriceVolSell = 0;
	long long PriceVolBuy = 0;
	int price = 0;
    int ZB_price = 0;
	int volumeB = 0;
	int volumeS = 0;
	int timeStamp;
    int mTime = 0;
    int volume = 0;
    int distance_no_Stamp = 0;
    int VolChange = 0;
    double last_seconds = 0.0;
    double last_secondsB = 0.0;
    double last_secondsS = 0.0;
    double avg_time_300 = 0.0;
    double avg_timeB_300 = 0.0;
    double avg_timeS_300 = 0.0;
    double avg_QRR_300 = 0.0;
    double avg_QRRB_300 = 0.0;
    double avg_QRRS_300 = 0.0;

    double entropy_time_price_bar = 0.0;
    double entropy_timeB_price_bar = 0.0;
    double entropy_timeS_price_bar = 0.0;
};

class StrategySample : public IStrategy {
public:
    StrategySample(std::string configstr);

    ~StrategySample();

   virtual void handle_start() override;

   virtual void handle_stop() override;

    //void handle_serverStatus(starvast::Meta& server);
    //void handle_strategyCon(starvast::Meta& client);
   virtual void handle_timer() override;

   virtual void registerTimer() override;

   virtual void runTrader() override;

   virtual void join() override;

   virtual void initialLog() override;

   virtual void handle_data(const MarketDataField& data) override;

   void handle_data_order(const Order& order);

   void handle_data_trade_one(const Trade& trade);

   void handle_data_trade_two(const Trade& trade);

   void handle_data_trade_three(const Trade& trade);

   void handle_data_tick(const Tick& tick);

   virtual void runNewCombo() override;

    int LoadDailyList(std::string file_path) ;

    void readStockList(std::string stockpath);

    void readFactorPath(std::string factorpath);

    void readTimeList(std::string timelistpath);

    void readTradeDate(std::string tradeDate);

    void getTradePath(std::string pathstr);

    virtual void pre_start(ISysContext* pSysContext) override;



    ISysContext* m_pSysContext;

    //cycling Array
    hfs_cbuffer<ZBTickData>** ZBTickDataCbuff;
    hfs_cbuffer<BidAskSnapData>** BidAskSnapDataCbuff;
    hfs_cbuffer<ZBOrderData>** ZBOrderDataCbuff;

    hfs_cbuffer<ZVTickData>** ZVTickDataCbuff;
    hfs_cbuffer<ZPTickData>** ZPTickDataCbuff;

    std::map<int ,int> StockIdMap;

    std::unordered_map<int,DayFactor> dayFactorMp;

    std::unordered_map<int, int> DateIdMap;

    std::map<int,int> timelistMp;

    std::map<int,int> timereverseMp;

    std::vector<std::string> datetrade;

    std::map<std::string,std::vector<std::string>> tradePathMp;

    std::string path_trade_sh = "/data/HFT_data_0/20190320/data_trade_sh_20190320.csv" ;

    std::string path_trade_sz = "/data/HFT_data_0/20190320/data_trade_sz_20190320.csv" ;

    std::vector<std::string> tempV = {};

    FuturePrice * FP = nullptr;

    std::unordered_map<int,std::vector<PriceVolum>> lastMP;


    std::string filepath ;

    ofstream ofi;

    std::string filepath2 ;

    ofstream ofi2;

    std::string filepath3 ;

    ofstream ofi3;

    std::string filepath4 ;

    ofstream ofi4;

    std::string filepath5 ;

    ofstream ofi5;

    std::string filepath6 ;

    ofstream ofi6;

    std::string filepath7 ;

    ofstream ofi7;

    std::string filepath8 ;

    ofstream ofi8;

    std::string filepath9 ;

    ofstream ofi9;

    std::string filepath10 ;

    ofstream ofi10;

    std::string filepath11 ;

    ofstream ofi11;

    std::string filepath12 ;

    ofstream ofi12;

    std::string filepath13 ;

    ofstream ofi13;

    std::string filepath14 ;

    ofstream ofi14;

    std::string filepath15 ;

    ofstream ofi15;

    std::string filepath16 ;

    ofstream ofi16;

    std::string filepath17 ;

    ofstream ofi17;

    std::string filepath18 ;

    ofstream ofi18;

    std::string filepath19 ;

    ofstream ofi19;

    std::string filepath20 ;

    ofstream ofi20;

    std::string filepath21 ;

    ofstream ofi21;

    std::string filepath22 ;

    ofstream ofi22;

    std::string filepath23 ;

    ofstream ofi23;

    std::string filepath24 ;

    ofstream ofi24;

    std::string filepath25 ;

    ofstream ofi25;

    std::string filepath26 ;

    ofstream ofi26;

    std::string filepath27 ;

    ofstream ofi27;

    std::string filepath28 ;

    ofstream ofi28;

    std::string filepath29 ;

    ofstream ofi29;

    std::string filepath30 ;

    ofstream ofi30;

    std::string filepath31 ;

    ofstream ofi31;

   std::string filepath32 ;

    ofstream ofi32; 

    std::string filepath33 ;

    ofstream ofi33;

    std::string filepath34 ;

    ofstream ofi34;

    std::string filepath35 ;

    ofstream ofi35;

    std::string filepath36 ;

    ofstream ofi36;

    std::string filepath37 ;

    ofstream ofi37;

    std::string filepath38 ;

    ofstream ofi38;

    std::string filepath39 ;

    ofstream ofi39;

    std::string filepath40 ;

    ofstream ofi40;

    std::string filepath41 ;

    ofstream ofi41;

    std::string filepath42 ;

    ofstream ofi42;

    int CyclingArraySize = 0;
    int CyclingBrraySize = 0;
    int CyclingCrraySize = 0;

    int PrePriceChange = 0;
    std::string dataPath;
    std::string jsonpath;
    int CurDateId;

    int StockId;
    int TimeStamp;
    int Vol_no_Stamp;
    int Distance_no_Stamp;
    int BJTime;
    int mTime;
    
    int nPrice;
    int nVolume;
    int nVolume_VB;
    int nVolume_PB;
    double distance_ratio;
    int ChBSFlag;
    int TimeInterVal;
    int VB_InterVal;
    int PB_InterVal;

    ZBTickData TempZBTickData;
    ZBOrderData TempZBOrderData;

    ZVTickData TempZVTickData;
    ZPTickData TempZPTickData;

public:
    int exitIdx;


    bool get_all_files(const std::string& dir_in, std::vector<std::string>& files) ;

    void get_norm_tables(std::string table_path);

private:
    virtual void startOfTheDay() override;
    virtual void endOfTheDay() override;
     void initenv() ;

    std::string table_path;

    //std::unordered_map<double,double> norm_tables;
    std::unordered_map<int,double> norm_tables;

    std::string tradeDate;

bool FactorInit_trade_30[StockNum] = {0};
bool FactorInit_trade_30_2[StockNum] = {0};
bool FactorInit_trade_60[StockNum] = {0};
bool FactorInit_trade_300_1[StockNum] = {0};
bool FactorInit_trade_300_2[StockNum] = {0};
bool FactorInit_trade_300_3[StockNum] = {0};
bool FactorInit_trade_300_4[StockNum] = {0};
bool FactorInit_trade_301_1[StockNum] = {0};
bool FactorInit_trade_301_2[StockNum] = {0};
bool FactorInit_market_trade_30[StockNum] = {0};
bool FactorInit_trade_30_3[StockNum] = {0};
bool FactorInit_trade_30_math_1[StockNum] = {0};
bool FactorInit_trade_30_math_2[StockNum] = {0};
bool FactorInit_trade_30_math_3[StockNum] = {0};
bool FactorInit_trade_30_math_4[StockNum] = {0};
bool FactorInit_trade_30_math_5[StockNum] = {0};

int time_ter_last_trade[StockNum] = {0};
int mTime_last_trade[StockNum] = {0};
int last_ZB_price[StockNum] = {0};
int last_cbuffer_price[StockNum] = {0};
int last_dprice[StockNum] = {0};
double last_D_price[StockNum] = {0.0};
double last_D_QRR[StockNum] = {0.0};
double last_D_buy_QRR[StockNum] = {0.0};
double last_D_sell_QRR[StockNum] = {0.0};
double last_D_net_QRR[StockNum] = {0.0};
double last_ZB_fish_300[StockNum] = {0.0};
double last_ZB_fish_vol_300[StockNum] = {0.0};
double last_ZB_fish_buy_vol_300[StockNum] = {0.0};
double last_ZB_fish_sell_vol_300[StockNum] = {0.0};
double last_ZB_fish_net_vol_300[StockNum] = {0.0};
double last_location_vol_300[StockNum] = {0.0};
double last_location_buy_vol_300[StockNum] = {0.0};
double last_location_sell_vol_300[StockNum] = {0.0};
double last_location_net_vol_300[StockNum] = {0.0};
double last_fish_vol_300[StockNum] = {0.0};
double last_fish_buy_vol_300[StockNum] = {0.0};
double last_fish_sell_vol_300[StockNum] = {0.0};
double last_fish_net_vol_300[StockNum] = {0.0};
double EF_300_pre[StockNum] = {0.0};
double EFVOL_300_pre[StockNum] = {0.0};
double EFVOL_allday_pre[StockNum] = {0.0};
double EFNUM_300_pre[StockNum] = {0.0};
double Inefficiency_vol_ratio_300_pre[StockNum] = {0.0};
double Inefficiency_buy_vol_ratio_300_pre[StockNum] = {0.0};
double Inefficiency_sell_vol_ratio_300_pre[StockNum] = {0.0};
double std_price_VWAP_300_pre[StockNum] = {0.0};
double std_QRR_300_pre[StockNum] = {0.0};
double HHI_all_300_pre[StockNum] = {0.0};
double HHI_buy_300_pre[StockNum] = {0.0};
double HHI_sell_300_pre[StockNum] = {0.0};
double HHI_dprice_300_pre[StockNum] = {0.0};
double HHI_dprice_up_300_pre[StockNum] = {0.0};
double HHI_dprice_down_300_pre[StockNum] = {0.0};
int last_EM_300[StockNum] = {0};
int Sum_abs_dprice_300[StockNum] = {0};
int Sum_abs_c_dprice_300[StockNum] = {0};
double Sum_abs_dprice_netQRR_weighted_300[StockNum] = {0.0}; //check
double Sum_dprice_netQRR_weighted_300[StockNum] = {0.0}; // check
double Sum_abs_dprice_netQRR_weighted_allday[StockNum] = {0.0}; // check
double Sum_dprice_netQRR_weighted_allday[StockNum] = {0.0}; // check
double Sum_vol_w_dprice_300[StockNum] = {0.0};
int Sum_num_300[StockNum] = {0};
int Sum_net_num_300[StockNum] = {0};
int Sum_vol_300[StockNum] = {0};
double Sum_QRR_allday[StockNum] = {0.0};
double Sum_net_QRR_allday[StockNum] = {0.0};
long long Sum_abs_dprice_allday[StockNum] = {0};
long long Sum_dprice_allday[StockNum] = {0};
int max_price_allday[StockNum] = {0};
int min_price_allday[StockNum] = {0};
int max_price_allday_timestamp[StockNum] = {0};
int min_price_allday_timestamp[StockNum] = {0};
int Sum_net_vol_300[StockNum] = {0};
int Sum_direction_vol_300[StockNum] = {0};
int Sum_direction_vol_allday[StockNum] = {0};
long long Sum_inefficiency_vol_300[StockNum] = {0};
long long Sum_inefficiency_vol_allday[StockNum] = {0};
long long Sum_inefficiency_buy_vol_300[StockNum] = {0};
long long Sum_inefficiency_buy_vol_allday[StockNum] = {0};
long long Sum_inefficiency_sell_vol_300[StockNum] = {0};
long long Sum_inefficiency_sell_vol_allday[StockNum] = {0};
double Sum_inefficiency_time_vol_bar_300[StockNum] = {0};
double Sum_inefficiency_time_vol_bar_allday[StockNum] = {0};
double Sum_inefficiency_timeB_vol_bar_300[StockNum] = {0};
double Sum_inefficiency_timeB_vol_bar_allday[StockNum] = {0};
double Sum_inefficiency_timeS_vol_bar_300[StockNum] = {0};
double Sum_inefficiency_timeS_vol_bar_allday[StockNum] = {0};
long long Sum_inefficiency_vol_vol_bar_300[StockNum] = {0};
long long Sum_inefficiency_volB_vol_bar_300[StockNum] = {0};
long long Sum_inefficiency_volS_vol_bar_300[StockNum] = {0};
int Sum_net_vol_A_300[StockNum] = {0};
int Sum_vol_A_300[StockNum] = {0};
int Sum_net_vol_B_300[StockNum] = {0};
int Sum_vol_B_300[StockNum] = {0};
int last_VWAP_300[StockNum] = {0};
int last_TWAP_300[StockNum] = {0};
int last_Sum_abs_dprice_300[StockNum] = {0};
int last_dprice_TWAP_300[StockNum] = {0};
int last_dprice_VWAP_300[StockNum] = {0};
int last_dprice_up_TWAP_300[StockNum] = {0};
int last_dprice_up_VWAP_300[StockNum] = {0};
int last_dprice_down_TWAP_300[StockNum] = {0};
int last_dprice_down_VWAP_300[StockNum] = {0};
int last_abs_dprice_TWAP_300[StockNum] = {0};
int last_abs_dprice_VWAP_300[StockNum] = {0};
long long vol_2_300[StockNum] = {0}; // no nan
long long buy_vol_2_300[StockNum] = {0}; // no nan
long long sell_vol_2_300[StockNum] = {0}; // no nan
long long dprice_2_300[StockNum] = {0}; // no nan
long long up_dprice_2_300[StockNum] = {0}; // no nan
long long down_dprice_2_300[StockNum] = {0}; // no nan
double flipping_depth_price_300[StockNum] = {0.0};
double flipping_depth_vol_300[StockNum] = {0.0};
double flipping_depth_num_300[StockNum] = {0.0};
double sum_fish_300[StockNum] = {0.0};
double sum_fish_vol_300[StockNum] = {0.0};
double sum_fish_buy_vol_300[StockNum] = {0.0};
double sum_fish_sell_vol_300[StockNum] = {0.0};
double sum_fish_net_vol_300[StockNum] = {0.0};
int Espread_300[StockNum] = {0};
int max_price_300_900_pre[StockNum] = {0};
int min_price_300_900_pre[StockNum] = {0};
int max_price_300_900_timestamp_pre[StockNum] = {0};
int min_price_300_900_timestamp_pre[StockNum] = {0};
long long Sum_amount_300[StockNum] = {0};
long long Sum_buy_amount_300[StockNum] = {0};
long long Sum_sell_amount_300[StockNum] = {0};
long long Sum_price_300[StockNum] = {0};
long long S1_VWAP_300[StockNum] = {0};
long long S2_VWAP_300[StockNum] = {0}; // ok & ok
long long S3_VWAP_300[StockNum] = {0};
long long S4_VWAP_300[StockNum] = {0}; // ok
long long S1_TWAP_300[StockNum] = {0};
long long S2_TWAP_300[StockNum] = {0}; // ok & ok
long long S3_TWAP_300[StockNum] = {0};
long long S4_TWAP_300[StockNum] = {0}; // ok
long long Sum_dprice_vol_300[StockNum] = {0};
long long Sum_abs_dprice_vol_300[StockNum] = {0};
int sum_dprice_up_num_300[StockNum] = {0};
int sum_dprice_down_num_300[StockNum] = {0};
long long S1_dprice_TWAP_300[StockNum] = {0};
long long S1_dprice_VWAP_300[StockNum] = {0};
long long S2_dprice_TWAP_300[StockNum] = {0};
long long S2_dprice_VWAP_300[StockNum] = {0};
long long S3_dprice_TWAP_300[StockNum] = {0};
long long S3_dprice_VWAP_300[StockNum] = {0};
long long S4_dprice_TWAP_300[StockNum] = {0};
long long S4_dprice_VWAP_300[StockNum] = {0};
long long S1_dprice_up_TWAP_300[StockNum] = {0};
long long S1_dprice_up_VWAP_300[StockNum] = {0};
long long S2_dprice_up_TWAP_300[StockNum] = {0};
long long S2_dprice_up_VWAP_300[StockNum] = {0};
long long S3_dprice_up_TWAP_300[StockNum] = {0};
long long S3_dprice_up_VWAP_300[StockNum] = {0};
long long S4_dprice_up_TWAP_300[StockNum] = {0};
long long S4_dprice_up_VWAP_300[StockNum] = {0};
long long S1_dprice_down_TWAP_300[StockNum] = {0};
long long S1_dprice_down_VWAP_300[StockNum] = {0};
long long S2_dprice_down_TWAP_300[StockNum] = {0};
long long S2_dprice_down_VWAP_300[StockNum] = {0};
long long S3_dprice_down_TWAP_300[StockNum] = {0};
long long S3_dprice_down_VWAP_300[StockNum] = {0};
long long S4_dprice_down_TWAP_300[StockNum] = {0};
long long S4_dprice_down_VWAP_300[StockNum] = {0};
long long S1_abs_dprice_TWAP_300[StockNum] = {0};
long long S1_abs_dprice_VWAP_300[StockNum] = {0};
long long S2_abs_dprice_TWAP_300[StockNum] = {0};
long long S2_abs_dprice_VWAP_300[StockNum] = {0};
long long S3_abs_dprice_TWAP_300[StockNum] = {0};
long long S3_abs_dprice_VWAP_300[StockNum] = {0};
long long S4_abs_dprice_TWAP_300[StockNum] = {0};
long long S4_abs_dprice_VWAP_300[StockNum] = {0};
long long S1_QRR_300[StockNum] = {0};
long long S2_QRR_300[StockNum] = {0}; // ok & ok
long long S3_QRR_300[StockNum] = {0};
long long S1_buy_QRR_300[StockNum] = {0};
long long S2_buy_QRR_300[StockNum] = {0}; // ok && ok
long long S3_buy_QRR_300[StockNum] = {0};
long long S1_sell_QRR_300[StockNum] = {0};
long long S2_sell_QRR_300[StockNum] = {0}; // ok && ok
long long S3_sell_QRR_300[StockNum] = {0};
long long S_price_QRR_cov_300[StockNum] = {0};
long long S_dprice_QRR_cov_300[StockNum] = {0}; // not yet
long long S_abs_dprice_QRR_cov_300[StockNum] = {0};//not yet
long long S_dprice_buy_QRR_cov_300[StockNum] = {0};//not yet
long long S_dprice_sell_QRR_cov_300[StockNum] = {0};// not yet
long long S_abs_dprice_buy_QRR_cov_300[StockNum] = {0};//not yet
long long S_abs_dprice_sell_QRR_cov_300[StockNum] = {0};// not yet
long long S_price_buy_QRR_cov_300[StockNum] = {0};
long long S_price_sell_QRR_cov_300[StockNum] = {0};
long long S_price_buy_QRR_cov_60later_300[StockNum] = {0};
long long S_price_sell_QRR_cov_60later_300[StockNum] = {0};
long long S_buy_QRR_price_cov_60later_300[StockNum] = {0};
long long S_sell_QRR_price_cov_60later_300[StockNum] = {0};
long long S_price_price_cov_60later_300[StockNum] = {0};
long long S_price_QRR_cov_60later_300[StockNum] = {0};
long long S_QRR_price_cov_60later_300[StockNum] = {0};
double S_price_EFVOL_cov_300[StockNum] = {0};
double S_price_EF_cov_300[StockNum] = {0}; 
long long S_QRR_QRR_cov_60later_300[StockNum] = {0};
long long S_buy_buy_QRR_cov_60later_300[StockNum] = {0};
long long S_sell_sell_QRR_cov_60later_300[StockNum] = {0};
long long S_buy_sell_QRR_cov_60later_300[StockNum] = {0};
long long S_sell_buy_QRR_cov_60later_300[StockNum] = {0};
long long S_buy_total_QRR_cov_60later_300[StockNum] = {0}; 
long long S_sell_total_QRR_cov_60later_300[StockNum] = {0};
double S1_net_QRR_ratio_300[StockNum] = {0.0};
double S2_net_QRR_ratio_300[StockNum] = {0.0}; // ok & ok
double S3_net_QRR_ratio_300[StockNum] = {0.0};
double S1_EF_ratio_300[StockNum] = {0.0};
double S2_EF_ratio_300[StockNum] = {0.0}; // ok & ok
double S3_EF_ratio_300[StockNum] = {0.0};
double S1_buy_move_QRR_ratio_300[StockNum] = {0.0};
double S1_sell_move_QRR_ratio_300[StockNum] = {0.0};
double S1_move_QRR_ratio_300[StockNum] = {0.0};
double S1_move_net_QRR_ratio_300[StockNum] = {0.0};
double S2_buy_move_QRR_ratio_300[StockNum] = {0.0}; // ok && ok
double S2_sell_move_QRR_ratio_300[StockNum] = {0.0}; // ok && ok
double S2_move_QRR_ratio_300[StockNum] = {0.0}; // ok && ok
double S2_move_net_QRR_ratio_300[StockNum] = {0.0};//ok && ok
double S3_buy_move_QRR_ratio_300[StockNum] = {0.0};
double S3_sell_move_QRR_ratio_300[StockNum] = {0.0};
double S3_move_QRR_ratio_300[StockNum] = {0.0};
double S3_move_net_QRR_ratio_300[StockNum] = {0.0};
double S1_HHI_all_300[StockNum] = {0.0};
double S2_HHI_all_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_all_300[StockNum] = {0.0};
double S1_HHI_buy_300[StockNum] = {0.0};
double S2_HHI_buy_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_buy_300[StockNum] = {0.0};
double S1_HHI_sell_300[StockNum] = {0.0};
double S2_HHI_sell_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_sell_300[StockNum] = {0.0};
double S1_HHI_dprice_300[StockNum] = {0.0};
double S2_HHI_dprice_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_dprice_300[StockNum] = {0.0};
double S1_HHI_dprice_up_300[StockNum] = {0.0};
double S2_HHI_dprice_up_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_dprice_up_300[StockNum] = {0.0};
double S1_HHI_dprice_down_300[StockNum] = {0.0};
double S2_HHI_dprice_down_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_dprice_down_300[StockNum] = {0.0};
double S1_inefficiency_vol_ratio_300[StockNum] = {0.0};
double S2_inefficiency_vol_ratio_300[StockNum] = {0.0}; // ok && ok
double S3_inefficiency_vol_ratio_300[StockNum] = {0.0};
double S1_inefficiency_buy_vol_ratio_300[StockNum] = {0.0};
double S2_inefficiency_buy_vol_ratio_300[StockNum] = {0.0}; // ok && ok
double S3_inefficiency_buy_vol_ratio_300[StockNum] = {0.0};
double S1_inefficiency_sell_vol_ratio_300[StockNum] = {0.0};
double S2_inefficiency_sell_vol_ratio_300[StockNum] = {0.0}; // ok && ok
double S3_inefficiency_sell_vol_ratio_300[StockNum] = {0.0};
int sum_earn_VWAP_buy_vol_300[StockNum] = {0};
int sum_earn_VWAP_sell_vol_300[StockNum] = {0};
int sum_earn_TWAP_buy_vol_300[StockNum] = {0};
int sum_earn_TWAP_sell_vol_300[StockNum] = {0};
long long sum_weighted_price_300[StockNum] = {0};
long long sum_weighted_dprice_300[StockNum] = {0};
long long sum_volume[StockNum] = {0};

long long sum_weighted_vol_300[StockNum] = {0};
long long sum_weighted_net_vol_300[StockNum] = {0};
long long sum_weighted_buy_vol_300[StockNum] = {0};
long long sum_weighted_sell_vol_300[StockNum] = {0};
double sum_weighted_EF_300[StockNum] = {0.0};
double sum_weighted_EFVOL_300[StockNum] = {0.0};
double sum_weighted_std_price_VWAP_300[StockNum] = {0.0};
double sum_weighted_std_QRR_300[StockNum] = {0.0};
double sum_weighted_HHI_all_300[StockNum] = {0.0};
double sum_weighted_HHI_buy_300[StockNum] = {0.0};
double sum_weighted_HHI_sell_300[StockNum] = {0.0};
double sum_weighted_HHI_dprice_300[StockNum] = {0.0};
double sum_weighted_HHI_dprice_up_300[StockNum] = {0.0};
double sum_weighted_HHI_dprice_down_300[StockNum] = {0.0};
int Sum_vol_300_last[StockNum] = {0};
int Sum_net_vol_300_last[StockNum] = {0};
long long Sum_amount_300_last[StockNum] = {0};
long long Sum_buy_amount_300_last[StockNum] = {0};
long long Sum_sell_amount_300_last[StockNum] = {0};
double Sum_net_ratio_300[StockNum] = {0.0};
double Sum_net_ratio_300_pre[StockNum] = {0.0};
double Sum_EF_300[StockNum] = {0.0};
double Sum_EF_300_pre[StockNum] = {0.0};
double Sum_inefficiency_vol_ratio_300[StockNum] = {0.0};
double Sum_inefficiency_vol_ratio_300_pre[StockNum] = {0.0};
double Sum_inefficiency_buy_vol_ratio_300[StockNum] = {0.0};
double Sum_inefficiency_buy_vol_ratio_300_pre[StockNum] = {0.0};
double Sum_inefficiency_sell_vol_ratio_300[StockNum] = {0.0};
double Sum_inefficiency_sell_vol_ratio_300_pre[StockNum] = {0.0};
double Sum_std_price_VWAP_300[StockNum] = {0.0};
double Sum_std_QRR_300[StockNum] = {0.0};
double Sum_HHI_all_300[StockNum] = {0.0};
double Sum_HHI_buy_300[StockNum] = {0.0};
double Sum_HHI_sell_300[StockNum] = {0.0};
double Sum_HHI_dprice_300[StockNum] = {0.0};
double Sum_HHI_dprice_up_300[StockNum] = {0.0};
double Sum_HHI_dprice_down_300[StockNum] = {0.0};
double Sum_HHI_all_300_pre[StockNum] = {0.0};
double Sum_HHI_buy_300_pre[StockNum] = {0.0};
double Sum_HHI_sell_300_pre[StockNum] = {0.0};
double Sum_HHI_dprice_300_pre[StockNum] = {0.0};
double Sum_HHI_dprice_up_300_pre[StockNum] = {0.0};
double Sum_HHI_dprice_down_300_pre[StockNum] = {0.0};
double Sum_buy_move_QRR_ratio_300[StockNum] = {0.0};
double Sum_buy_move_QRR_ratio_300_pre[StockNum] = {0.0};
double Sum_sell_move_QRR_ratio_300[StockNum] = {0.0};
double Sum_sell_move_QRR_ratio_300_pre[StockNum] = {0.0};
double Sum_move_QRR_ratio_300[StockNum] = {0.0};
double Sum_move_QRR_ratio_300_pre[StockNum] = {0.0};
double Sum_move_net_QRR_ratio_300[StockNum] = {0.0};
double Sum_move_net_QRR_ratio_300_pre[StockNum] = {0.0};
double buy_move_QRR_ratio_300_pre[StockNum] = {0.0};
double sell_move_QRR_ratio_300_pre[StockNum] = {0.0};
double move_sumQRR_ratio_300_pre[StockNum] = {0.0};
double move_sum_net_QRR_ratio_300_pre[StockNum] = {0.0};
int sum_buy_vol_exceed1_300[StockNum] = {0};
int sum_buy_vol_exceed2_300[StockNum] = {0};
int sum_buy_vol_exceed3_300[StockNum] = {0};
int sum_sell_vol_exceed1_300[StockNum] = {0};
int sum_sell_vol_exceed2_300[StockNum] = {0};
int sum_sell_vol_exceed3_300[StockNum] = {0};
double sum_D_price_300[StockNum] = {0.0};
double sum_D_price_up_300[StockNum] = {0.0};
double sum_D_price_down_300[StockNum] = {0.0};
double sum_D_QRR_300[StockNum] = {0.0};
double sum_D_QRR_allday[StockNum] = {0.0};
double sum_D_QRR_buy_300[StockNum] = {0.0};
double sum_D_QRR_buy_allday[StockNum] = {0.0};
double sum_D_QRR_sell_300[StockNum] = {0.0};
double sum_D_QRR_sell_allday[StockNum] = {0.0};
double sum_D_QRR_net_300[StockNum] = {0.0};
double sum_D_QRR_net_allday[StockNum] = {0.0};
int sum_up_time_300[StockNum] = {0};
int sum_down_time_300[StockNum] = {0};
double sum_D_price_allday[StockNum] = {0.0};
double sum_D_price_up_allday[StockNum] = {0.0};
double sum_D_price_down_allday[StockNum] = {0.0};
int sum_up_time_allday[StockNum] = {0};
int sum_down_time_allday[StockNum] = {0};
long long sum_norm_net_vol_300[StockNum] = {0};
long long sum_VPIN_vol_300[StockNum] = {0};
long long sum_VWPIN_vol_300[StockNum] = {0};
double last_std_dprice_TWAP_300[StockNum] = {0.0};
int last_max_vol_300[StockNum] = {0};
int last_min_vol_300[StockNum] = {0};
int last_max_buy_vol_300[StockNum] = {0};
int last_min_buy_vol_300[StockNum] = {0};
int last_max_sell_vol_300[StockNum] = {0};
int last_min_sell_vol_300[StockNum] = {0};
int last_max_net_vol_300[StockNum] = {0};
int last_min_net_vol_300[StockNum] = {0};    
long long sum_90_percent_vol_300[StockNum] = {0};
long long sum_90_percent_buy_vol_300[StockNum] = {0};
long long sum_90_percent_sell_vol_300[StockNum] = {0};
long long sum_25_percent_vol_300[StockNum] = {0};
long long sum_25_percent_buy_vol_300[StockNum] = {0};
long long sum_25_percent_sell_vol_300[StockNum] = {0};
int sum_above_rectangle_half_a_percent_time_300[StockNum] = {0};
int sum_below_rectangle_half_a_percent_time_300[StockNum] = {0};
int sum_earned_rectangle_half_a_percent_buy_vol_300[StockNum] = {0};
int sum_earned_rectangle_half_a_percent_sell_vol_300[StockNum] = {0};
int sum_followed_rectangle_half_a_percent_buy_vol_300[StockNum] = {0};
int sum_followed_rectangle_half_a_percent_sell_vol_300[StockNum] = {0};
int sum_queried_rectangle_half_a_percent_buy_vol_300[StockNum] = {0};
int sum_queried_rectangle_half_a_percent_sell_vol_300[StockNum] = {0};
double move_300_factor_last[StockNum] = {0.0};
double move_900_factor_last[StockNum] = {0.0};
double to_pre_close_last[StockNum] = {0.0};
double std_price_TWAP_300_last[StockNum] = {0.0};
double avg_QRR_300_factor_last[StockNum] = {0.0};
double avg_net_QRR_300_factor_last[StockNum] = {0.0};
double avg_QRR_factor_last[StockNum] = {0.0};
double avg_net_QRR_factor_last[StockNum] = {0.0};
double last_VWAP_change_300[StockNum] = {0.0};

double market_move_300_equal_weighted = 0.0;
double market_sum_abs_dprice_300_equal_weighted = 0.0;
double market_move_900_equal_weighted = 0.0;
double market_D_TWAP_300_equal_weighted = 0.0;
double market_to_pre_close_equal_weighted = 0.0;
double market_avg_QRR_300_equal_weighted = 0.0;
double market_avg_QRR_equal_weighted = 0.0; 
double market_avg_net_QRR_300_equal_weighted = 0.0;
double market_avg_net_QRR_equal_weighted = 0.0;
int market_up_num_300 = 0;
int market_up_num_900 = 0;
int market_up_num = 0;
int market_vol_in_num = 0;
int market_vol_in_num_300 = 0;
double market_EFvol_equal_weighted_300 = 0.0;
double market_EF_equal_weighted_300 = 0.0;
double market_abs_EF_equal_weighted_300 = 0.0;
double market_avg_vol_300 = 0.0;
double market_avg_buy_vol_300 = 0.0;
double market_avg_sell_vol_300 = 0.0;
double market_avg_amount_300 = 0.0;
double market_avg_buy_amount_300 = 0.0;
double market_avg_sell_amount_300 = 0.0;
double market_VWAP_change_300_equal_weighted = 0.0;
long long market_trade_num_300 = 0;

int Sum_num_300_pre[StockNum] = {0};
long long Sum_wait_nums_300[StockNum] = {0};
long long Sum_buy_wait_nums_300[StockNum] = {0};
long long Sum_sell_wait_nums_300[StockNum] = {0};
long long Sum_wait_nums_vol_adjusted_300[StockNum] = {0};
long long Sum_buy_wait_nums_vol_adjusted_300[StockNum] = {0};
long long Sum_sell_wait_nums_vol_adjusted_300[StockNum] = {0};

long long sum_weighted_dprice_abs_300[StockNum] = {0};
double sum_residual_300[StockNum] = {0.0};
double last_residual[StockNum] = {0.0};

int PriceChange_UP[StockNum] = {0};
int PriceChange_DOWN[StockNum] = {0};

double dl_price_last[StockNum] = {0.0};
double dl_price_up_last[StockNum] = {0.0};
double dl_price_down_last[StockNum] = {0.0};
double dl_QRR_last[StockNum] = {0.0};
double dl_buy_QRR_last[StockNum] = {0.0};
double dl_sell_QRR_last[StockNum] = {0.0};
double dl_net_QRR_last[StockNum] = {0.0};

double Sum_abs_dl_price_300[StockNum] = {0.0};
double Sum_abs_dl_price_up_300[StockNum] = {0.0};
double Sum_abs_dl_price_down_300[StockNum] = {0.0};
double Sum_abs_dl_QRR_300[StockNum] = {0.0};
double Sum_abs_dl_buy_QRR_300[StockNum] = {0.0};
double Sum_abs_dl_sell_QRR_300[StockNum] = {0.0};
double Sum_abs_dl_net_QRR_300[StockNum] = {0.0};
double TWAP_VWAP_minus_diff_last[StockNum] = {0.0};
double std_price_diff_last[StockNum] = {0.0};
double std_dprice_diff_last[StockNum] = {0.0};
double net_ratio_diff_last[StockNum] = {0.0};

double Sum_entropy1_300[StockNum] = {0.0};
double Sum_entropy2_300[StockNum] = {0.0};
double S1_entropy1_300[StockNum] = {0.0};
double S2_entropy1_300[StockNum] = {0.0};
double S3_entropy1_300[StockNum] = {0.0};
double S1_entropy2_300[StockNum] = {0.0};
double S2_entropy2_300[StockNum] = {0.0};
double S3_entropy2_300[StockNum] = {0.0};
double entropy1_last[StockNum] = {0.0};
double entropy2_last[StockNum] = {0.0};
double avg_entropy1_300_last[StockNum] = {0.0};
double avg_entropy2_300_last[StockNum] = {0.0};

double Sum_Lya_TWAP_VWAP_minus_300[StockNum] = {0.0};
double Sum_Lya_std_price_300[StockNum] = {0.0};
double Sum_Lya_std_dprice_300[StockNum] = {0.0};
double Sum_Lya_net_ratio_300[StockNum] = {0.0};

double Sum_DDTW_price_vol_minus_300[StockNum] = {0.0};
double Sum_DDTW_price_net_vol_minus_300[StockNum] = {0.0};
double Sum_DDTW_price_EFVOL_minus_300[StockNum] = {0.0};
double Sum_DDTW_price_EF_minus_300[StockNum] = {0.0};
double Sum_DDTW_vol_net_vol_minus_300[StockNum] = {0.0};
double Sum_DDTW_vol_EF_minus_300[StockNum] = {0.0};
double Sum_DDTW_vol_EFVOL_minus_300[StockNum] = {0.0};
double Sum_DDTW_net_vol_EF_minus_300[StockNum] = {0.0};
double Sum_DDTW_net_vol_EFVOL_minus_300[StockNum] = {0.0};
double Sum_DDTW_EF_EFVOL_minus_300[StockNum] = {0.0};
double Sum_DDTW_prices_minus_300[StockNum] = {0.0};
double Sum_DDTW_EFs_minus_300[StockNum] = {0.0};
double Sum_DDTW_EFVOLs_minus_300[StockNum] = {0.0};
double Sum_DDTW_net_ratios_minus_300[StockNum] = {0.0};

double DDTW_price_last[StockNum] = {0.0};
double DDTW_vol_last[StockNum] = {0.0};
double DDTW_net_vol_last[StockNum] = {0.0};
double DDTW_EF_last[StockNum] = {0.0};
double DDTW_EFVOL_last[StockNum] = {0.0};
double DDTW_price_vol_bar_last[StockNum] = {0.0};
double DDTW_EF_vol_bar_last[StockNum] = {0.0};
double DDTW_EFVOL_vol_bar_last[StockNum] = {0.0};
double DDTW_net_ratio_vol_bar_last[StockNum] = {0.0};

bool FactorInit_trade_vol_bar_20[StockNum] = {0};
bool FactorInit_trade_vol_bar_20_2[StockNum] = {0};
int vol_no_stamp_trade_last[StockNum] = {0};
long long Sum_price_vol_bar_300[StockNum] = {0};
int Sum_dprice_vol_bar_allday[StockNum] = {0};
int Sum_abs_dprice_vol_bar_300[StockNum] = {0};
int Sum_abs_dprice_vol_bar_allday[StockNum] = {0};
int Sum_volB_vol_bar_300[StockNum] = {0};
int Sum_volS_vol_bar_300[StockNum] = {0};
int64_t Sum_volB_2_vol_bar_300[StockNum] = {0};
int64_t Sum_volS_2_vol_bar_300[StockNum] = {0};
int64_t Sum_dprice_2_vol_bar_300[StockNum] = {0};
int64_t Sum_dprice_up_2_vol_bar_300[StockNum] = {0};
int64_t Sum_dprice_down_2_vol_bar_300[StockNum] = {0};
double Sum_E_timeB_vol_bar_300[StockNum] = {0.0};
double Sum_E_timeS_vol_bar_300[StockNum] = {0.0};
double Sum_time_vol_bar_300[StockNum] = {0.0};
double Sum_time_vol_bar_allday[StockNum] = {0.0};
int Sum_vol_no_stamp_allday[StockNum] = {0};
int Sum_difference_of_prices_300[StockNum] = {0};
double Sum_difference_of_EFs_300[StockNum] = {0};
double Sum_difference_of_EFVOLs_300[StockNum] = {0};
double Sum_difference_of_net_ratios_300[StockNum] = {0};
double Sum_E_timeB_2_vol_bar_300[StockNum] = {0.0};
double Sum_E_timeS_2_vol_bar_300[StockNum] = {0.0};
double Sum_time_2_vol_bar_300[StockNum] = {0.0};
double Sum_timeB_vol_bar_300[StockNum] = {0.0};
double Sum_timeB_vol_bar_allday[StockNum] = {0.0};
double Sum_timeS_vol_bar_300[StockNum] = {0.0};
double Sum_timeS_vol_bar_allday[StockNum] = {0.0};
double Sum_timeB_2_vol_bar_300[StockNum] = {0.0};
double Sum_timeS_2_vol_bar_300[StockNum] = {0.0};
double Sum_TWAP_earned_timeB_vol_bar_300[StockNum] = {0.0};
double Sum_TWAP_earned_timeS_vol_bar_300[StockNum] = {0.0};
double Sum_dprice_time_weighted_vol_bar_300[StockNum] = {0.0};
double Sum_abs_dprice_time_weighted_vol_bar_300[StockNum] = {0.0};
double Sum_dprice_time_weighted_vol_bar_allday[StockNum] = {0.0};
double Sum_abs_dprice_time_weighted_vol_bar_allday[StockNum] = {0.0};
long long S1_price_vol_bar_300[StockNum] = {0};
long long S2_price_vol_bar_300[StockNum] = {0};
long long S3_price_vol_bar_300[StockNum] = {0};
long long S1_dprice_vol_bar_300[StockNum] = {0};
long long S2_dprice_vol_bar_300[StockNum] = {0};
long long S3_dprice_vol_bar_300[StockNum] = {0};
long long S1_abs_dprice_vol_bar_300[StockNum] = {0};
long long S2_abs_dprice_vol_bar_300[StockNum] = {0};
long long S3_abs_dprice_vol_bar_300[StockNum] = {0};
double S1_time_vol_bar_300[StockNum] = {0};
double S2_time_vol_bar_300[StockNum] = {0};
double S3_time_vol_bar_300[StockNum] = {0};
double S1_timeB_vol_bar_300[StockNum] = {0};
double S2_timeB_vol_bar_300[StockNum] = {0};
double S3_timeB_vol_bar_300[StockNum] = {0};
double S1_timeS_vol_bar_300[StockNum] = {0};
double S2_timeS_vol_bar_300[StockNum] = {0};
double S3_timeS_vol_bar_300[StockNum] = {0};

int last_vb_price[StockNum] = {0};
int last_vb_vol[StockNum] = {0};
int last_vb_volB[StockNum] = {0};
int last_vb_volS[StockNum] = {0};
int last_vb_TWAP_300[StockNum] = {0};
int last_vb_dprice[StockNum] = {0};
int last_vb_dprice_TWAP_300[StockNum] = {0};
int last_vb_abs_dprice_TWAP_300[StockNum] = {0};
double pre_last_seconds[StockNum] = {0.0};
double pre_last_secondsB[StockNum] = {0.0};
double pre_last_secondsS[StockNum] = {0.0};
double pre_last_seconds_avg_300[StockNum] = {0.0};
double pre_last_secondsB_avg_300[StockNum] = {0.0};
double pre_last_secondsS_avg_300[StockNum] = {0.0};
double last_vb_EF_300[StockNum] = {0.0};
double last_vb_EFVOL_300[StockNum] = {0.0};
double last_vb_net_ratio_300[StockNum] = {0.0};
double last_TWAP_earned_timeB[StockNum] = {0.0};
double last_TWAP_earned_timeS[StockNum] = {0.0};
double Sum_D_price_vol_bar_300[StockNum] = {0.0};
double Sum_D_price_up_vol_bar_300[StockNum] = {0.0};
double Sum_D_price_down_vol_bar_300[StockNum] = {0.0};
double Sum_D_price_vol_bar_allday[StockNum] = {0.0};
double Sum_D_price_up_vol_bar_allday[StockNum] = {0.0};
double Sum_D_price_down_vol_bar_allday[StockNum] = {0.0};
double Sum_D_time_vol_bar_300[StockNum] = {0.0};
double Sum_D_timeB_vol_bar_300[StockNum] = {0.0};
double Sum_D_timeS_vol_bar_300[StockNum] = {0.0};
double Sum_D_time_vol_bar_allday[StockNum] = {0.0};
double Sum_D_timeB_vol_bar_allday[StockNum] = {0.0};
double Sum_D_timeS_vol_bar_allday[StockNum] = {0.0};
double last_D_price_second_vol_bar[StockNum] = {0.0};
double last_D_time_second_vol_bar[StockNum] = {0.0};
double last_D_timeB_second_vol_bar[StockNum] = {0.0};
double last_D_timeS_second_vol_bar[StockNum] = {0.0};

double S1_real_QRR_300[StockNum] = {0.0};
double S2_real_QRR_300[StockNum] = {0.0};
double S3_real_QRR_300[StockNum] = {0.0};
double S1_real_buy_QRR_300[StockNum] = {0.0};
double S2_real_buy_QRR_300[StockNum] = {0.0};
double S3_real_buy_QRR_300[StockNum] = {0.0};
double S1_real_sell_QRR_300[StockNum] = {0.0};
double S2_real_sell_QRR_300[StockNum] = {0.0};
double S3_real_sell_QRR_300[StockNum] = {0.0};
double real_QRR_pre[StockNum] = {0.0};
double real_buy_QRR_pre[StockNum] = {0.0};
double real_sell_QRR_pre[StockNum] = {0.0};
double avg_real_QRR_300_pre[StockNum] = {0.0};
double avg_real_buy_QRR_300_pre[StockNum] = {0.0};
double avg_real_sell_QRR_300_pre[StockNum] = {0.0};
double Sum_difference_of_QRRs_300[StockNum] = {0.0};
double Sum_difference_of_net_QRRs_300[StockNum] = {0.0};

double sum_D_real_QRR_300[StockNum] = {0.0};
double sum_D_real_QRR_allday[StockNum] = {0.0};
double sum_D_real_QRR_buy_300[StockNum] = {0.0};
double sum_D_real_QRR_buy_allday[StockNum] = {0.0};
double sum_D_real_QRR_sell_300[StockNum] = {0.0};
double sum_D_real_QRR_sell_allday[StockNum] = {0.0};
double sum_D_real_QRR_net_300[StockNum] = {0.0};
double sum_D_real_QRR_net_allday[StockNum] = {0.0};
double last_D_real_QRR[StockNum] = {0.0};
double last_D_real_buy_QRR[StockNum] = {0.0};
double last_D_real_sell_QRR[StockNum] = {0.0};
double last_D_real_net_QRR[StockNum] = {0.0};
double Sum_abs_dl_real_QRR_300[StockNum] = {0.0};
double Sum_abs_dl_real_buy_QRR_300[StockNum] = {0.0};
double Sum_abs_dl_real_sell_QRR_300[StockNum] = {0.0};
double Sum_abs_dl_real_net_QRR_300[StockNum] = {0.0};
double last_dl_real_QRR[StockNum] = {0.0};
double last_dl_real_buy_QRR[StockNum] = {0.0};
double last_dl_real_sell_QRR[StockNum] = {0.0};
double last_dl_real_net_QRR[StockNum] = {0.0};

double Sum_angle_state_EF_EFVOL_300[StockNum] = {0.0};
double Sum_angle_state_buy_sell_move_ratio_300[StockNum] = {0.0};
double Sum_angle_state_buy_sell_HHI_300[StockNum] = {0.0};
double Sum_angle_state_up_down_HHI_300[StockNum] = {0.0};
double Sum_angle_state_buy_sell_inefficiency_300[StockNum] = {0.0};
double Sum_angle_state_move_300_900_300[StockNum] = {0.0};
double Sum_angle_state_buy_sell_QRR_300[StockNum] = {0.0};
double Last_angle_state_EF_EFVOL[StockNum] = {0.0};
double Last_angle_state_buy_sell_move_ratio[StockNum] = {0.0};
double Last_angle_state_buy_sell_HHI[StockNum] = {0.0};
double Last_angle_state_up_down_HHI[StockNum] = {0.0};
double Last_angle_state_buy_sell_inefficiency[StockNum] = {0.0};
double last_angle_state_move_300_900[StockNum] = {0.0};
double last_angle_state_buy_sell_QRR[StockNum] = {0.0};

bool FactorInit_trade_price_bar_20[StockNum] = {0};
bool FactorInit_trade_price_bar_20_2[StockNum] = {0};
double sum_distance[StockNum] = {0.0};
int distance_no_stamp_trade_last[StockNum] = {0};
int64_t Sum_vol_price_bar_300[StockNum] = {0};
int64_t Sum_volB_price_bar_300[StockNum] = {0};
int64_t Sum_volS_price_bar_300[StockNum] = {0};
double Sum_time_price_bar_300[StockNum] = {0.0};
double Sum_timeB_price_bar_300[StockNum] = {0.0};
double Sum_timeS_price_bar_300[StockNum] = {0.0};
int last_volume_price_bar[StockNum] = {0};
int last_volumeB_price_bar[StockNum] = {0};
int last_volumeS_price_bar[StockNum] = {0};
double pre_last_seconds_price_bar[StockNum] = {0.0};
double pre_last_secondsB_price_bar[StockNum] = {0.0};
double pre_last_secondsS_price_bar[StockNum] = {0.0};
double S1_QRR_price_bar_300[StockNum] = {0.0};
double S2_QRR_price_bar_300[StockNum] = {0.0};
double S3_QRR_price_bar_300[StockNum] = {0.0};
double S1_QRRB_price_bar_300[StockNum] = {0.0};
double S2_QRRB_price_bar_300[StockNum] = {0.0};
double S3_QRRB_price_bar_300[StockNum] = {0.0};
double S1_QRRS_price_bar_300[StockNum] = {0.0};
double S2_QRRS_price_bar_300[StockNum] = {0.0};
double S3_QRRS_price_bar_300[StockNum] = {0.0};
double S1_time_price_bar_300[StockNum] = {0.0};
double S2_time_price_bar_300[StockNum] = {0.0};
double S3_time_price_bar_300[StockNum] = {0.0};
double S1_timeB_price_bar_300[StockNum] = {0.0};
double S2_timeB_price_bar_300[StockNum] = {0.0};
double S3_timeB_price_bar_300[StockNum] = {0.0};
double S1_timeS_price_bar_300[StockNum] = {0.0};
double S2_timeS_price_bar_300[StockNum] = {0.0};
double S3_timeS_price_bar_300[StockNum] = {0.0};
double last_avg_QRR_price_bar_300[StockNum] = {0.0};
double last_avg_QRRB_price_bar_300[StockNum] = {0.0};
double last_avg_QRRS_price_bar_300[StockNum] = {0.0};
double last_avg_time_price_bar_300[StockNum] = {0.0};
double last_avg_timeB_price_bar_300[StockNum] = {0.0};
double last_avg_timeS_price_bar_300[StockNum] = {0.0};
double Sum_QRR_2_price_bar_300[StockNum] = {0.0};
double Sum_QRRB_2_price_bar_300[StockNum] = {0.0};
double Sum_QRRS_2_price_bar_300[StockNum] = {0.0};
double Sum_time_2_price_bar_300[StockNum] = {0.0};
double Sum_timeB_2_price_bar_300[StockNum] = {0.0};
double Sum_timeS_2_price_bar_300[StockNum] = {0.0};

double Sum_entropy_vol_300[StockNum] = {0.0};
double Sum_entropy_volB_300[StockNum] = {0.0};
double Sum_entropy_volS_300[StockNum] = {0.0};
double Sum_entropy_dprice_300[StockNum] = {0.0};
double Sum_entropy_dprice_UP_300[StockNum] = {0.0};
double Sum_entropy_dprice_DOWN_300[StockNum] = {0.0};
double Sum_entropy_time_vol_bar_300[StockNum] = {0.0};
double Sum_entropy_timeB_vol_bar_300[StockNum] = {0.0};
double Sum_entropy_timeS_vol_bar_300[StockNum] = {0.0};
double Sum_entropy_time_price_bar_300[StockNum] = {0.0};
double Sum_entropy_timeB_price_bar_300[StockNum] = {0.0};
double Sum_entropy_timeS_price_bar_300[StockNum] = {0.0};
double Sum_entropy_dprice_vol_300[StockNum] = {0.0};
double Sum_entropy_dprice_UP_volB_300[StockNum] = {0.0};
double Sum_entropy_dprice_DOWN_volS_300[StockNum] = {0.0};

double Sum_entropy_time_price_vol_bar_300[StockNum] = {0.0};
double Sum_entropy_timeB_price_vol_bar_300[StockNum] = {0.0};
double Sum_entropy_timeS_price_vol_bar_300[StockNum] = {0.0};

double last_entrop_vol[StockNum] = {0.0};
double last_entrop_volB[StockNum] = {0.0};
double last_entrop_volS[StockNum] = {0.0};
double last_entrop_dprice[StockNum] = {0.0};
double last_entrop_dprice_UP[StockNum] = {0.0};
double last_entrop_dprice_DOWN[StockNum] = {0.0};
double last_entrop_time_vol_bar[StockNum] = {0.0};
double last_entrop_timeB_vol_bar[StockNum] = {0.0};
double last_entrop_timeS_vol_bar[StockNum] = {0.0};
double last_entrop_time_price_bar[StockNum] = {0.0};
double last_entrop_timeB_price_bar[StockNum] = {0.0};
double last_entrop_timeS_price_bar[StockNum] = {0.0};
double last_entrop_dprice_vol[StockNum] = {0.0};
double last_entrop_dprice_UP_volB[StockNum] = {0.0};
double last_entrop_dprice_DOWN_volS[StockNum] = {0.0};

double last_entrop_time_price_vol_bar[StockNum] = {0.0};
double last_entrop_timeB_price_vol_bar[StockNum] = {0.0};
double last_entrop_timeS_price_vol_bar[StockNum] = {0.0};

double Sum_fish_score_vol_300[StockNum] = {0.0};
double Sum_fish_score_move_300[StockNum] = {0.0};
double Sum_fish_score_EF_300[StockNum] = {0.0};
double Sum_fish_score_EFVOL_300[StockNum] = {0.0};
double Sum_fish_score_inefficiency_vol_300[StockNum] = {0.0};
double Sum_fish_score_inefficiency_volB_300[StockNum] = {0.0};
double Sum_fish_score_inefficiency_volS_300[StockNum] = {0.0};
double last_avg_vol_300[StockNum] = {0.0};
double last_avg_vol_allday[StockNum] = {0.0};
double last_dprice_TWAP_allday[StockNum] = {0.0};
double last_std_EF_300[StockNum] = {0.0};
double last_std_EFVOL_300[StockNum] = {0.0};
double EF_allday_pre[StockNum] = {0.0};

double last_std_inefficiency_vol_300[StockNum] = {0.0};
double last_std_inefficiency_volB_300[StockNum] = {0.0};
double last_std_inefficiency_volS_300[StockNum] = {0.0};
double Inefficiency_vol_ratio_allday_pre[StockNum] = {0.0};
double Inefficiency_buy_vol_ratio_allday_pre[StockNum] = {0.0};
double Inefficiency_sell_vol_ratio_allday_pre[StockNum] = {0.0};

double std_dprice_VWAP_300_last[StockNum] = {0.0};

bool FactorInit_tick1[StockNum] = {0};
bool FactorInit_tick2[StockNum] = {0};
bool FactorInit_tick3[StockNum] = {0};
bool FactorInit_tick4[StockNum] = {0};

int ask_price_1_pre[StockNum] = {0};
int ask_price_2_pre[StockNum] = {0};
int ask_price_3_pre[StockNum] = {0};
int bid_price_1_pre[StockNum] = {0};
int bid_price_2_pre[StockNum] = {0};
int bid_price_3_pre[StockNum] = {0};
int ask_price_10_end[StockNum] = {0};
int bid_price_10_end[StockNum] = {0};
int time_ter_last_tick[StockNum] = {0};
double sum_spread_300[StockNum] = {0.0};
double sum_weighted_spread_300[StockNum] = {0.0};
double S1_spread_300[StockNum] = {0.0};
double S2_spread_300[StockNum] = {0.0}; // ok && ok
double S3_spread_300[StockNum] = {0.0};
double sum_HHI_ask_vol_300[StockNum] = {0.0};
double sum_HHI_bid_vol_300[StockNum] = {0.0};
double sum_weighted_HHI_ask_vol_300[StockNum] = {0.0};
double sum_weighted_HHI_bid_vol_300[StockNum] = {0.0};
double sum_std_ask_price_300[StockNum] = {0.0};
double sum_std_bid_price_300[StockNum] = {0.0};
double sum_weighted_std_ask_price_300[StockNum] = {0.0};
double sum_weighted_std_bid_price_300[StockNum] = {0.0};
double sum_skew_ask_price_300[StockNum] = {0.0};
double sum_skew_bid_price_300[StockNum] = {0.0};
double sum_weighted_skew_ask_price_300[StockNum] = {0.0};
double sum_weighted_skew_bid_price_300[StockNum] = {0.0};
double sum_real_mid_minus_300[StockNum] = {0.0};
double sum_weighted_real_mid_minus_300[StockNum] = {0.0};
double sum_span_odds_multiple_300[StockNum] = {0.0};
double sum_span_odds_disivise_300[StockNum] = {0.0};
double sum_weighted_span_odds_multiple_300[StockNum] = {0.0};
double sum_weighted_span_odds_disivise_300[StockNum] = {0.0};
double sum_ask_bid_ratio_percent1_300[StockNum] = {0.0};
double sum_weighted_ask_bid_ratio_percent1_300[StockNum] = {0.0};
double sum_real_spread_300[StockNum] = {0.0};
double sum_weighted_real_spread_300[StockNum] = {0.0};
double sum_percent1_support_sell_vol_ratio_300[StockNum] = {0.0};
double sum_weighted_percent1_support_sell_vol_ratio_300[StockNum] = {0.0};
double sum_percent1_resist_buy_vol_ratio_300[StockNum] = {0.0};
double sum_weighted_percent1_resist_buy_vol_ratio_300[StockNum] = {0.0};
double S1_HHI_ask_vol_300[StockNum] = {0.0};
double S2_HHI_ask_vol_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_ask_vol_300[StockNum] = {0.0};
double S1_HHI_bid_vol_300[StockNum] = {0.0};
double S2_HHI_bid_vol_300[StockNum] = {0.0}; // ok && ok
double S3_HHI_bid_vol_300[StockNum] = {0.0};
double S1_real_mid_minus_300[StockNum] = {0.0};
double S2_real_mid_minus_300[StockNum] = {0.0}; // ok && ok
double S3_real_mid_minus_300[StockNum] = {0.0};
double S1_span_odds_multiple_300[StockNum] = {0.0};
double S2_span_odds_multiple_300[StockNum] = {0.0}; // ok && ok
double S3_span_odds_multiple_300[StockNum] = {0.0};
double S1_span_odds_disivise_300[StockNum] = {0.0};
double S2_span_odds_disivise_300[StockNum] = {0.0}; // ok && ok
double S3_span_odds_disivise_300[StockNum] = {0.0};
double S1_ask_bid_ratio_percent1_300[StockNum] = {0.0};
double S2_ask_bid_ratio_percent1_300[StockNum] = {0.0}; // ok && ok
double S3_ask_bid_ratio_percent1_300[StockNum] = {0.0};
double S1_real_spread_300[StockNum] = {0.0};
double S2_real_spread_300[StockNum] = {0.0}; // ok && ok
double S3_real_spread_300[StockNum] = {0.0};
double total_volume_pre[StockNum] = {0.0};
double sum_ask_slope_percent1_300[StockNum] = {0.0};
double sum_bid_slope_percent1_300[StockNum] = {0.0};

double sum_ask_pressure_price_ratio_300[StockNum] = {0.0};
double sum_ask_price_avg_std_ratio_300[StockNum] = {0.0};
double sum_bid_price_avg_std_ratio_300[StockNum] = {0.0};
double sum_ask_max_to_total_vol_ratio_300[StockNum] = {0.0};
double sum_bid_max_to_total_vol_ratio_300[StockNum] = {0.0};
double sum_ask_bid_max_vol_ratio_300[StockNum] = {0.0};
double sum_std_ask_dprice_300[StockNum] = {0.0};
double sum_std_bid_dprice_300[StockNum] = {0.0};
double sum_skew_ask_dprice_300[StockNum] = {0.0};
double sum_skew_bid_dprice_300[StockNum] = {0.0};

int sum_tick_price_300[StockNum] = {0};
int sum_tick_abs_dprice_300[StockNum] = {0};

double S1_std_bid_price_300[StockNum] = {0.0};
double S2_std_bid_price_300[StockNum] = {0.0};
double S3_std_bid_price_300[StockNum] = {0.0};
double S1_std_ask_price_300[StockNum] = {0.0};
double S2_std_ask_price_300[StockNum] = {0.0};
double S3_std_ask_price_300[StockNum] = {0.0};
double S1_skew_bid_price_300[StockNum] = {0.0};
double S2_skew_bid_price_300[StockNum] = {0.0};
double S3_skew_bid_price_300[StockNum] = {0.0};
double S1_skew_ask_price_300[StockNum] = {0.0};
double S2_skew_ask_price_300[StockNum] = {0.0};
double S3_skew_ask_price_300[StockNum] = {0.0};

double S1_std_bid_dprice_300[StockNum] = {0.0};
double S2_std_bid_dprice_300[StockNum] = {0.0};
double S3_std_bid_dprice_300[StockNum] = {0.0};
double S1_std_ask_dprice_300[StockNum] = {0.0};
double S2_std_ask_dprice_300[StockNum] = {0.0};
double S3_std_ask_dprice_300[StockNum] = {0.0};
double S1_skew_bid_dprice_300[StockNum] = {0.0};
double S2_skew_bid_dprice_300[StockNum] = {0.0};
double S3_skew_bid_dprice_300[StockNum] = {0.0};
double S1_skew_ask_dprice_300[StockNum] = {0.0};
double S2_skew_ask_dprice_300[StockNum] = {0.0};
double S3_skew_ask_dprice_300[StockNum] = {0.0};
double S1_ask_bid_max_vol_ratio_300[StockNum] = {0.0};
double S2_ask_bid_max_vol_ratio_300[StockNum] = {0.0};
double S3_ask_bid_max_vol_ratio_300[StockNum] = {0.0};

double sum_std_spread_300[StockNum] = {0.0};
double S1_std_spread_300[StockNum] = {0.0};
double S2_std_spread_300[StockNum] = {0.0};
double S3_std_spread_300[StockNum] = {0.0};
double S1_ask_pressure_price_ratio_300[StockNum] = {0.0};
double S2_ask_pressure_price_ratio_300[StockNum] = {0.0};
double S3_ask_pressure_price_ratio_300[StockNum] = {0.0};

double S_tick_price_ask_bid_ratio_precent1_cov_300[StockNum] = {0.0};
double S_tick_price_std_bid_price_cov_300[StockNum] = {0.0};
double S_tick_price_std_ask_price_cov_300[StockNum] = {0.0};
double S_tick_dprice_ask_bid_ratio_precent1_cov_300[StockNum] = {0.0};
double S_tick_dprice_std_bid_price_cov_300[StockNum] = {0.0};
double S_tick_dprice_std_ask_price_cov_300[StockNum] = {0.0};
double S_tick_price_std_spread_cov_300[StockNum] = {0.0};
double S_tick_price_real_spread_cov_300[StockNum] = {0.0};
double S_tick_dprice_ask_pressure_price_ratio_cov_300[StockNum] = {0.0};
double S_tick_dprice_real_spread_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_ask_bid_ratio_precent1_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_std_bid_price_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_std_ask_price_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_skew_bid_price_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_skew_ask_price_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_std_bid_dprice_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_std_ask_dprice_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_ask_bid_max_vol_ratio_cov_300[StockNum] = {0.0};
double S_tick_abs_dprice_std_spread_cov_300[StockNum] = {0.0};

long long S2_tick_price_300[StockNum] = {0};
long long S2_tick_dprice_300[StockNum] = {0};
long long S2_tick_abs_dprice_300[StockNum] = {0};

double Percent1SupportVol_last[StockNum] = {0.0};
double Percent1ResistVol_last[StockNum] = {0.0};
double Resist10_last[StockNum] = {0.0};
double Support10_last[StockNum] = {0.0};

bool FactorInit_order_30_1[StockNum] = {0};
bool FactorInit_order_30_2[StockNum] = {0};
bool FactorInit_order_30_3[StockNum] = {0};
bool FactorInit_order_30_4[StockNum] = {0};
bool FactorInit_order_30_5[StockNum] = {0};
bool FactorInit_order_301_1[StockNum] = {0};
bool FactorInit_market_order_30[StockNum] = {0};

int time_ter_last_order[StockNum] = {0};
int mTime_last_order[StockNum] = {0};
int sum_order_vol_300[StockNum] = {0};
int sum_order_buy_vol_300[StockNum] = {0};
int sum_order_sell_vol_300[StockNum] = {0};
long long sum_order_amount_300[StockNum] = {0};
long long sum_order_buy_amount_300[StockNum] = {0};
long long sum_order_sell_amount_300[StockNum] = {0};
int last_sum_order_num_300[StockNum] = {0}; 
int sum_order_num_300[StockNum] = {0};

long long sum_market_order_num_300 = 0;
long long sum_market_order_buy_num_300 = 0;
long long sum_market_order_sell_num_300 = 0;

int last_sum_order_buy_num_300[StockNum] = {0}; 
int sum_order_buy_num_300[StockNum] = {0};
int last_sum_order_sell_num_300[StockNum] = {0}; 
int sum_order_sell_num_300[StockNum] = {0};
double sum_trade_order_vol_ratio_300[StockNum] = {0.0};
double sum_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double sum_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double sum_order_spread_300[StockNum] = {0.0};
int sum_cancel_order_vol_300[StockNum] = {0};
int sum_cancel_order_buy_vol_300[StockNum] = {0};
int sum_cancel_order_sell_vol_300[StockNum] = {0};
double sum_cancel_ratio_300[StockNum] = {0.0};
double sum_cancel_buy_ratio_300[StockNum] = {0.0};
double sum_cancel_sell_ratio_300[StockNum] = {0.0};
long long S1_order_VWAP_300[StockNum] = {0};
long long S2_order_VWAP_300[StockNum] = {0};
long long S3_order_VWAP_300[StockNum] = {0};
long long S1_order_buy_VWAP_300[StockNum] = {0};
long long S2_order_buy_VWAP_300[StockNum] = {0};
long long S3_order_buy_VWAP_300[StockNum] = {0};
long long S1_order_sell_VWAP_300[StockNum] = {0};
long long S2_order_sell_VWAP_300[StockNum] = {0};
long long S3_order_sell_VWAP_300[StockNum] = {0};
long long S1_order_QRR_300[StockNum] = {0};
long long S2_order_QRR_300[StockNum] = {0}; 
long long S3_order_QRR_300[StockNum] = {0};
long long S1_order_buy_QRR_300[StockNum] = {0};
long long S2_order_buy_QRR_300[StockNum] = {0}; 
long long S3_order_buy_QRR_300[StockNum] = {0};
long long S1_order_sell_QRR_300[StockNum] = {0};
long long S2_order_sell_QRR_300[StockNum] = {0}; 
long long S3_order_sell_QRR_300[StockNum] = {0};
double S1_trade_order_vol_ratio_300[StockNum] = {0.0};
double S1_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double S1_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double S1_order_spread_300[StockNum] = {0.0};
double S2_trade_order_vol_ratio_300[StockNum] = {0.0};
double S2_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double S2_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double S2_order_spread_300[StockNum] = {0.0};
double S3_trade_order_vol_ratio_300[StockNum] = {0.0};
double S3_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double S3_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double S3_order_spread_300[StockNum] = {0.0};
double S1_cancel_ratio_300[StockNum] = {0.0};
double S2_cancel_ratio_300[StockNum] = {0.0};
double S3_cancel_ratio_300[StockNum] = {0.0};
double S1_cancel_buy_ratio_300[StockNum] = {0.0};
double S2_cancel_buy_ratio_300[StockNum] = {0.0};
double S3_cancel_buy_ratio_300[StockNum] = {0.0};
double S1_cancel_sell_ratio_300[StockNum] = {0.0};
double S2_cancel_sell_ratio_300[StockNum] = {0.0};
double S3_cancel_sell_ratio_300[StockNum] = {0.0};
int last_order_VWAP_300[StockNum] = {0};
int last_order_buy_VWAP_300[StockNum] = {0};
int last_order_sell_VWAP_300[StockNum] = {0};
int last_order_cbuffer_price[StockNum] = {0};
int last_sum_order_vol_300[StockNum] = {0};
int last_sum_order_buy_vol_300[StockNum] = {0};
int last_sum_order_sell_vol_300[StockNum] = {0};
double last_trade_order_vol_ratio_300[StockNum] = {0.0};
double last_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double last_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double last_order_spread_300[StockNum] = {0.0};
double last_trade_order_vol_ratio_300_avg[StockNum] = {0.0};
double last_trade_order_buy_vol_ratio_300_avg[StockNum] = {0.0};
double last_trade_order_sell_vol_ratio_300_avg[StockNum] = {0.0};
double last_order_spread_300_avg[StockNum] = {0.0};
double last_cancel_ratio_300[StockNum] = {0.0};
double last_cancel_buy_ratio_300[StockNum] = {0.0};
double last_cancel_sell_ratio_300[StockNum] = {0.0};
double last_cancel_ratio_300_avg[StockNum] = {0.0};
double last_cancel_buy_ratio_300_avg[StockNum] = {0.0};
double last_cancel_sell_ratio_300_avg[StockNum] = {0.0};
long long Sum_anxious_volB_300[StockNum] = {0};
long long Sum_anxious_volS_300[StockNum] = {0};
long long Sum_willing_volB_300[StockNum] = {0};
long long Sum_willing_volS_300[StockNum] = {0};
long long Sum_iceberg_volB_300[StockNum] = {0};
long long Sum_iceberg_volS_300[StockNum] = {0};

long long Sum_further_precent1_volB_300[StockNum] = {0};
long long Sum_further_precent1_volS_300[StockNum] = {0};

double last_trade_price[StockNum] = {0.0};
double last_trade_dprice[StockNum] = {0.0};
double last_trade_TWAP_300[StockNum] = {0.0};
double last_trade_dprice_TWAP_300[StockNum] = {0.0};
double last_trade_abs_dprice_TWAP_300[StockNum] = {0.0};

int last_order_buy_qty[StockNum] = {0};
int last_order_sell_qty[StockNum] = {0};

int sum_earned_rectangle_half_a_percent_order_buy_vol_300[StockNum] = {0};
int sum_earned_rectangle_half_a_percent_order_sell_vol_300[StockNum] = {0};
int sum_followed_rectangle_half_a_percent_order_buy_vol_300[StockNum] = {0};
int sum_followed_rectangle_half_a_percent_order_sell_vol_300[StockNum] = {0};
int sum_queried_rectangle_half_a_percent_order_buy_vol_300[StockNum] = {0};
int sum_queried_rectangle_half_a_percent_order_sell_vol_300[StockNum] = {0};

double last_net_ratio_order_300[StockNum] = {0.0};

int last_order_seqnum[StockNum] = {0};
int last_buy_order_seqnum[StockNum] = {0};
int last_sell_order_seqnum[StockNum] = {0};

int sum_stra_num_300[StockNum] = {0};
int sum_buy_stra_num_300[StockNum] = {0};
int sum_sell_stra_num_300[StockNum] = {0};
int sum_stra_qty_300[StockNum] = {0};
int sum_buy_stra_qty_300[StockNum] = {0};
int sum_sell_stra_qty_300[StockNum] = {0};
long long sum_stra_amount_300[StockNum] = {0};
long long sum_stra_buy_amount_300[StockNum] = {0};
long long sum_stra_sell_amount_300[StockNum] = {0};

double sum_stra_num_ratio_300[StockNum] = {0.0};
double sum_buy_stra_num_ratio_300[StockNum] = {0.0};
double sum_sell_stra_num_ratio_300[StockNum] = {0.0};
double sum_net_stra_num_ratio_300[StockNum] = {0.0};
double sum_stra_qty_ratio_300[StockNum] = {0.0};
double sum_buy_stra_qty_ratio_300[StockNum] = {0.0};
double sum_sell_stra_qty_ratio_300[StockNum] = {0.0};
double sum_net_stra_qty_ratio_300[StockNum] = {0.0};
double last_stra_num_ratio_300[StockNum] = {0.0};
double last_buy_stra_num_ratio_300[StockNum] = {0.0};
double last_sell_stra_num_ratio_300[StockNum] = {0.0};
double last_net_stra_num_ratio_300[StockNum] = {0.0};
double last_stra_qty_ratio_300[StockNum] = {0.0};
double last_buy_stra_qty_ratio_300[StockNum] = {0.0};
double last_sell_stra_qty_ratio_300[StockNum] = {0.0};
double last_net_stra_qty_ratio_300[StockNum] = {0.0};

double last_stra_num_ratio_300_avg[StockNum] = {0.0};
double last_buy_stra_num_ratio_300_avg[StockNum] = {0.0};
double last_sell_stra_num_ratio_300_avg[StockNum] = {0.0};
double last_stra_qty_ratio_300_avg[StockNum] = {0.0};
double last_buy_stra_qty_ratio_300_avg[StockNum] = {0.0};
double last_sell_stra_qty_ratio_300_avg[StockNum] = {0.0};

double S1_stra_num_ratio_300[StockNum] = {0.0};
double S2_stra_num_ratio_300[StockNum] = {0.0};
double S3_stra_num_ratio_300[StockNum] = {0.0};
double S1_buy_stra_num_ratio_300[StockNum] = {0.0};
double S2_buy_stra_num_ratio_300[StockNum] = {0.0};
double S3_buy_stra_num_ratio_300[StockNum] = {0.0};
double S1_sell_stra_num_ratio_300[StockNum] = {0.0};
double S2_sell_stra_num_ratio_300[StockNum] = {0.0};
double S3_sell_stra_num_ratio_300[StockNum] = {0.0};

double S1_stra_qty_ratio_300[StockNum] = {0.0};
double S2_stra_qty_ratio_300[StockNum] = {0.0};
double S3_stra_qty_ratio_300[StockNum] = {0.0};
double S1_buy_stra_qty_ratio_300[StockNum] = {0.0};
double S2_buy_stra_qty_ratio_300[StockNum] = {0.0};
double S3_buy_stra_qty_ratio_300[StockNum] = {0.0};
double S1_sell_stra_qty_ratio_300[StockNum] = {0.0};
double S2_sell_stra_qty_ratio_300[StockNum] = {0.0};
double S3_sell_stra_qty_ratio_300[StockNum] = {0.0};
double S1_net_stra_qty_ratio_300[StockNum] = {0.0};
double S2_net_stra_qty_ratio_300[StockNum] = {0.0};
double S3_net_stra_qty_ratio_300[StockNum] = {0.0};

double S2_trade_price_trade_order_vol_ratio_300[StockNum] = {0.0};
double S2_trade_dprice_trade_order_vol_ratio_300[StockNum] = {0.0};
double S2_trade_abs_dprice_trade_order_vol_ratio_300[StockNum] = {0.0};
double S2_trade_price_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double S2_trade_dprice_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double S2_trade_abs_dprice_trade_order_buy_vol_ratio_300[StockNum] = {0.0};
double S2_trade_price_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double S2_trade_dprice_trade_order_sell_vol_ratio_300[StockNum] = {0.0};
double S2_trade_abs_dprice_trade_order_sell_vol_ratio_300[StockNum] = {0.0};

double S_price_trade_order_vol_ratio_cov_300[StockNum] = {0};
double S_dprice_trade_order_vol_ratio_cov_300[StockNum] = {0};
double S_abs_dprice_trade_order_vol_ratio_cov_300[StockNum] = {0};
double S_price_trade_order_buy_vol_ratio_cov_300[StockNum] = {0};
double S_dprice_trade_order_buy_vol_ratio_cov_300[StockNum] = {0};
double S_abs_dprice_trade_order_buy_vol_ratio_cov_300[StockNum] = {0};
double S_price_trade_order_sell_vol_ratio_cov_300[StockNum] = {0};
double S_dprice_trade_order_sell_vol_ratio_cov_300[StockNum] = {0};
double S_abs_dprice_trade_order_sell_vol_ratio_cov_300[StockNum] = {0};

int sum_cancel_order_vol_real_300[StockNum] = {0};
int sum_cancel_order_buy_vol_real_300[StockNum] = {0};
int sum_cancel_order_sell_vol_real_300[StockNum] = {0};
int sum_cancel_order_vol_unreal_300[StockNum] = {0};
int sum_cancel_order_buy_vol_unreal_300[StockNum] = {0};
int sum_cancel_order_sell_vol_unreal_300[StockNum] = {0};
int sum_cancel_order_vol_unconscious_300[StockNum] = {0};
int sum_cancel_order_buy_vol_unconscious_300[StockNum] = {0};
int sum_cancel_order_sell_vol_unconscious_300[StockNum] = {0};

double Sum_angle_state_trade_order_buy_sell_vol_ratio_300[StockNum] = {0.0};
double Sum_angle_state_cancel_buy_sell_ratio_300[StockNum] = {0.0};
double last_angle_state_trade_order_buy_sell_vol_ratio[StockNum] = {0.0};
double last_angle_state_cancel_buy_sell_ratio[StockNum] = {0.0};

double market_net_ratio_300_equal_weighted = 0.0;
double market_order_spread_300_equal_weighted = 0.0;
double market_trade_order_vol_ratio_300_equal_weighted = 0.0;
double market_trade_order_buy_vol_ratio_300_equal_weighted = 0.0;
double market_trade_order_sell_vol_ratio_300_equal_weighted = 0.0;
double market_cancel_ratio_300_equal_weighted = 0.0;
double market_cancel_buy_ratio_300_equal_weighted = 0.0;
double market_cancel_sell_ratio_300_equal_weighted = 0.0;

double industry_net_ratio_300_0 = 0.0;
double industry_net_ratio_300_1 = 0.0;
double industry_net_ratio_300_2 = 0.0;
double industry_net_ratio_300_3 = 0.0;
double industry_net_ratio_300_4 = 0.0;
double industry_net_ratio_300_5 = 0.0;
double industry_net_ratio_300_6 = 0.0;
double industry_net_ratio_300_7 = 0.0;
double industry_net_ratio_300_8 = 0.0;
double industry_net_ratio_300_9 = 0.0;
double industry_net_ratio_300_10 = 0.0;
double industry_net_ratio_300_11 = 0.0;
double industry_net_ratio_300_12 = 0.0;
double industry_net_ratio_300_13 = 0.0;
double industry_net_ratio_300_14 = 0.0;
double industry_net_ratio_300_15 = 0.0;
double industry_net_ratio_300_16 = 0.0;
double industry_net_ratio_300_17 = 0.0;
double industry_net_ratio_300_18 = 0.0;
double industry_net_ratio_300_19 = 0.0;
double industry_net_ratio_300_20 = 0.0;
double industry_net_ratio_300_21 = 0.0;
double industry_net_ratio_300_22 = 0.0;
double industry_net_ratio_300_23 = 0.0;
double industry_net_ratio_300_24 = 0.0;
double industry_net_ratio_300_25 = 0.0;
double industry_net_ratio_300_26 = 0.0;
double industry_net_ratio_300_27 = 0.0;
double industry_net_ratio_300_28 = 0.0;
double industry_net_ratio_300_29 = 0.0;
double industry_net_ratio_300_30 = 0.0;

double industry_move_300_0 = 0.0;
double industry_move_300_1 = 0.0;
double industry_move_300_2 = 0.0;
double industry_move_300_3 = 0.0;
double industry_move_300_4 = 0.0;
double industry_move_300_5 = 0.0;
double industry_move_300_6 = 0.0;
double industry_move_300_7 = 0.0;
double industry_move_300_8 = 0.0;
double industry_move_300_9 = 0.0;
double industry_move_300_10 = 0.0;
double industry_move_300_11 = 0.0;
double industry_move_300_12 = 0.0;
double industry_move_300_13 = 0.0;
double industry_move_300_14 = 0.0;
double industry_move_300_15 = 0.0;
double industry_move_300_16 = 0.0;
double industry_move_300_17 = 0.0;
double industry_move_300_18 = 0.0;
double industry_move_300_19 = 0.0;
double industry_move_300_20 = 0.0;
double industry_move_300_21 = 0.0;
double industry_move_300_22 = 0.0;
double industry_move_300_23 = 0.0;
double industry_move_300_24 = 0.0;
double industry_move_300_25 = 0.0;
double industry_move_300_26 = 0.0;
double industry_move_300_27 = 0.0;
double industry_move_300_28 = 0.0;
double industry_move_300_29 = 0.0;
double industry_move_300_30 = 0.0;

double industry_abs_move_300_0 = 0.0;
double industry_abs_move_300_1 = 0.0;
double industry_abs_move_300_2 = 0.0;
double industry_abs_move_300_3 = 0.0;
double industry_abs_move_300_4 = 0.0;
double industry_abs_move_300_5 = 0.0;
double industry_abs_move_300_6 = 0.0;
double industry_abs_move_300_7 = 0.0;
double industry_abs_move_300_8 = 0.0;
double industry_abs_move_300_9 = 0.0;
double industry_abs_move_300_10 = 0.0;
double industry_abs_move_300_11 = 0.0;
double industry_abs_move_300_12 = 0.0;
double industry_abs_move_300_13 = 0.0;
double industry_abs_move_300_14 = 0.0;
double industry_abs_move_300_15 = 0.0;
double industry_abs_move_300_16 = 0.0;
double industry_abs_move_300_17 = 0.0;
double industry_abs_move_300_18 = 0.0;
double industry_abs_move_300_19 = 0.0;
double industry_abs_move_300_20 = 0.0;
double industry_abs_move_300_21 = 0.0;
double industry_abs_move_300_22 = 0.0;
double industry_abs_move_300_23 = 0.0;
double industry_abs_move_300_24 = 0.0;
double industry_abs_move_300_25 = 0.0;
double industry_abs_move_300_26 = 0.0;
double industry_abs_move_300_27 = 0.0;
double industry_abs_move_300_28 = 0.0;
double industry_abs_move_300_29 = 0.0;
double industry_abs_move_300_30 = 0.0;

double industry_D_300_0 = 0.0;
double industry_D_300_1 = 0.0;
double industry_D_300_2 = 0.0;
double industry_D_300_3 = 0.0;
double industry_D_300_4 = 0.0;
double industry_D_300_5 = 0.0;
double industry_D_300_6 = 0.0;
double industry_D_300_7 = 0.0;
double industry_D_300_8 = 0.0;
double industry_D_300_9 = 0.0;
double industry_D_300_10 = 0.0;
double industry_D_300_11 = 0.0;
double industry_D_300_12 = 0.0;
double industry_D_300_13 = 0.0;
double industry_D_300_14 = 0.0;
double industry_D_300_15 = 0.0;
double industry_D_300_16 = 0.0;
double industry_D_300_17 = 0.0;
double industry_D_300_18 = 0.0;
double industry_D_300_19 = 0.0;
double industry_D_300_20 = 0.0;
double industry_D_300_21 = 0.0;
double industry_D_300_22 = 0.0;
double industry_D_300_23 = 0.0;
double industry_D_300_24 = 0.0;
double industry_D_300_25 = 0.0;
double industry_D_300_26 = 0.0;
double industry_D_300_27 = 0.0;
double industry_D_300_28 = 0.0;
double industry_D_300_29 = 0.0;
double industry_D_300_30 = 0.0;

double industry_EF_300_0 = 0.0;
double industry_EF_300_1 = 0.0;
double industry_EF_300_2 = 0.0;
double industry_EF_300_3 = 0.0;
double industry_EF_300_4 = 0.0;
double industry_EF_300_5 = 0.0;
double industry_EF_300_6 = 0.0;
double industry_EF_300_7 = 0.0;
double industry_EF_300_8 = 0.0;
double industry_EF_300_9 = 0.0;
double industry_EF_300_10 = 0.0;
double industry_EF_300_11 = 0.0;
double industry_EF_300_12 = 0.0;
double industry_EF_300_13 = 0.0;
double industry_EF_300_14 = 0.0;
double industry_EF_300_15 = 0.0;
double industry_EF_300_16 = 0.0;
double industry_EF_300_17 = 0.0;
double industry_EF_300_18 = 0.0;
double industry_EF_300_19 = 0.0;
double industry_EF_300_20 = 0.0;
double industry_EF_300_21 = 0.0;
double industry_EF_300_22 = 0.0;
double industry_EF_300_23 = 0.0;
double industry_EF_300_24 = 0.0;
double industry_EF_300_25 = 0.0;
double industry_EF_300_26 = 0.0;
double industry_EF_300_27 = 0.0;
double industry_EF_300_28 = 0.0;
double industry_EF_300_29 = 0.0;
double industry_EF_300_30 = 0.0;

int industry_num_0 = 0.0;
int industry_num_1 = 0.0;
int industry_num_2 = 0.0;
int industry_num_3 = 0.0;
int industry_num_4 = 0.0;
int industry_num_5 = 0.0;
int industry_num_6 = 0.0;
int industry_num_7 = 0.0;
int industry_num_8 = 0.0;
int industry_num_9 = 0.0;
int industry_num_10 = 0.0;
int industry_num_11 = 0.0;
int industry_num_12 = 0.0;
int industry_num_13 = 0.0;
int industry_num_14 = 0.0;
int industry_num_15 = 0.0;
int industry_num_16 = 0.0;
int industry_num_17 = 0.0;
int industry_num_18 = 0.0;
int industry_num_19 = 0.0;
int industry_num_20 = 0.0;
int industry_num_21 = 0.0;
int industry_num_22 = 0.0;
int industry_num_23 = 0.0;
int industry_num_24 = 0.0;
int industry_num_25 = 0.0;
int industry_num_26 = 0.0;
int industry_num_27 = 0.0;
int industry_num_28 = 0.0;
int industry_num_29 = 0.0;
int industry_num_30 = 0.0;

double industry_net_ratio_order_300_0 = 0.0;
double industry_net_ratio_order_300_1 = 0.0;
double industry_net_ratio_order_300_2 = 0.0;
double industry_net_ratio_order_300_3 = 0.0;
double industry_net_ratio_order_300_4 = 0.0;
double industry_net_ratio_order_300_5 = 0.0;
double industry_net_ratio_order_300_6 = 0.0;
double industry_net_ratio_order_300_7 = 0.0;
double industry_net_ratio_order_300_8 = 0.0;
double industry_net_ratio_order_300_9 = 0.0;
double industry_net_ratio_order_300_10 = 0.0;
double industry_net_ratio_order_300_11 = 0.0;
double industry_net_ratio_order_300_12 = 0.0;
double industry_net_ratio_order_300_13 = 0.0;
double industry_net_ratio_order_300_14 = 0.0;
double industry_net_ratio_order_300_15 = 0.0;
double industry_net_ratio_order_300_16 = 0.0;
double industry_net_ratio_order_300_17 = 0.0;
double industry_net_ratio_order_300_18 = 0.0;
double industry_net_ratio_order_300_19 = 0.0;
double industry_net_ratio_order_300_20 = 0.0;
double industry_net_ratio_order_300_21 = 0.0;
double industry_net_ratio_order_300_22 = 0.0;
double industry_net_ratio_order_300_23 = 0.0;
double industry_net_ratio_order_300_24 = 0.0;
double industry_net_ratio_order_300_25 = 0.0;
double industry_net_ratio_order_300_26 = 0.0;
double industry_net_ratio_order_300_27 = 0.0;
double industry_net_ratio_order_300_28 = 0.0;
double industry_net_ratio_order_300_29 = 0.0;
double industry_net_ratio_order_300_30 = 0.0;

double industry_order_spread_300_0 = 0.0;
double industry_order_spread_300_1 = 0.0;
double industry_order_spread_300_2 = 0.0;
double industry_order_spread_300_3 = 0.0;
double industry_order_spread_300_4 = 0.0;
double industry_order_spread_300_5 = 0.0;
double industry_order_spread_300_6 = 0.0;
double industry_order_spread_300_7 = 0.0;
double industry_order_spread_300_8 = 0.0;
double industry_order_spread_300_9 = 0.0;
double industry_order_spread_300_10 = 0.0;
double industry_order_spread_300_11 = 0.0;
double industry_order_spread_300_12 = 0.0;
double industry_order_spread_300_13 = 0.0;
double industry_order_spread_300_14 = 0.0;
double industry_order_spread_300_15 = 0.0;
double industry_order_spread_300_16 = 0.0;
double industry_order_spread_300_17 = 0.0;
double industry_order_spread_300_18 = 0.0;
double industry_order_spread_300_19 = 0.0;
double industry_order_spread_300_20 = 0.0;
double industry_order_spread_300_21 = 0.0;
double industry_order_spread_300_22 = 0.0;
double industry_order_spread_300_23 = 0.0;
double industry_order_spread_300_24 = 0.0;
double industry_order_spread_300_25 = 0.0;
double industry_order_spread_300_26 = 0.0;
double industry_order_spread_300_27 = 0.0;
double industry_order_spread_300_28 = 0.0;
double industry_order_spread_300_29 = 0.0;
double industry_order_spread_300_30 = 0.0;

double industry_trade_order_vol_ratio_300_0 = 0.0;
double industry_trade_order_vol_ratio_300_1 = 0.0;
double industry_trade_order_vol_ratio_300_2 = 0.0;
double industry_trade_order_vol_ratio_300_3 = 0.0;
double industry_trade_order_vol_ratio_300_4 = 0.0;
double industry_trade_order_vol_ratio_300_5 = 0.0;
double industry_trade_order_vol_ratio_300_6 = 0.0;
double industry_trade_order_vol_ratio_300_7 = 0.0;
double industry_trade_order_vol_ratio_300_8 = 0.0;
double industry_trade_order_vol_ratio_300_9 = 0.0;
double industry_trade_order_vol_ratio_300_10 = 0.0;
double industry_trade_order_vol_ratio_300_11 = 0.0;
double industry_trade_order_vol_ratio_300_12 = 0.0;
double industry_trade_order_vol_ratio_300_13 = 0.0;
double industry_trade_order_vol_ratio_300_14 = 0.0;
double industry_trade_order_vol_ratio_300_15 = 0.0;
double industry_trade_order_vol_ratio_300_16 = 0.0;
double industry_trade_order_vol_ratio_300_17 = 0.0;
double industry_trade_order_vol_ratio_300_18 = 0.0;
double industry_trade_order_vol_ratio_300_19 = 0.0;
double industry_trade_order_vol_ratio_300_20 = 0.0;
double industry_trade_order_vol_ratio_300_21 = 0.0;
double industry_trade_order_vol_ratio_300_22 = 0.0;
double industry_trade_order_vol_ratio_300_23 = 0.0;
double industry_trade_order_vol_ratio_300_24 = 0.0;
double industry_trade_order_vol_ratio_300_25 = 0.0;
double industry_trade_order_vol_ratio_300_26 = 0.0;
double industry_trade_order_vol_ratio_300_27 = 0.0;
double industry_trade_order_vol_ratio_300_28 = 0.0;
double industry_trade_order_vol_ratio_300_29 = 0.0;
double industry_trade_order_vol_ratio_300_30 = 0.0;

double industry_cancel_ratio_300_0 = 0.0;
double industry_cancel_ratio_300_1 = 0.0;
double industry_cancel_ratio_300_2 = 0.0;
double industry_cancel_ratio_300_3 = 0.0;
double industry_cancel_ratio_300_4 = 0.0;
double industry_cancel_ratio_300_5 = 0.0;
double industry_cancel_ratio_300_6 = 0.0;
double industry_cancel_ratio_300_7 = 0.0;
double industry_cancel_ratio_300_8 = 0.0;
double industry_cancel_ratio_300_9 = 0.0;
double industry_cancel_ratio_300_10 = 0.0;
double industry_cancel_ratio_300_11 = 0.0;
double industry_cancel_ratio_300_12 = 0.0;
double industry_cancel_ratio_300_13 = 0.0;
double industry_cancel_ratio_300_14 = 0.0;
double industry_cancel_ratio_300_15 = 0.0;
double industry_cancel_ratio_300_16 = 0.0;
double industry_cancel_ratio_300_17 = 0.0;
double industry_cancel_ratio_300_18 = 0.0;
double industry_cancel_ratio_300_19 = 0.0;
double industry_cancel_ratio_300_20 = 0.0;
double industry_cancel_ratio_300_21 = 0.0;
double industry_cancel_ratio_300_22 = 0.0;
double industry_cancel_ratio_300_23 = 0.0;
double industry_cancel_ratio_300_24 = 0.0;
double industry_cancel_ratio_300_25 = 0.0;
double industry_cancel_ratio_300_26 = 0.0;
double industry_cancel_ratio_300_27 = 0.0;
double industry_cancel_ratio_300_28 = 0.0;
double industry_cancel_ratio_300_29 = 0.0;
double industry_cancel_ratio_300_30 = 0.0;

int industry_num_order_0 = 0.0;
int industry_num_order_1 = 0.0;
int industry_num_order_2 = 0.0;
int industry_num_order_3 = 0.0;
int industry_num_order_4 = 0.0;
int industry_num_order_5 = 0.0;
int industry_num_order_6 = 0.0;
int industry_num_order_7 = 0.0;
int industry_num_order_8 = 0.0;
int industry_num_order_9 = 0.0;
int industry_num_order_10 = 0.0;
int industry_num_order_11 = 0.0;
int industry_num_order_12 = 0.0;
int industry_num_order_13 = 0.0;
int industry_num_order_14 = 0.0;
int industry_num_order_15 = 0.0;
int industry_num_order_16 = 0.0;
int industry_num_order_17 = 0.0;
int industry_num_order_18 = 0.0;
int industry_num_order_19 = 0.0;
int industry_num_order_20 = 0.0;
int industry_num_order_21 = 0.0;
int industry_num_order_22 = 0.0;
int industry_num_order_23 = 0.0;
int industry_num_order_24 = 0.0;
int industry_num_order_25 = 0.0;
int industry_num_order_26 = 0.0;
int industry_num_order_27 = 0.0;
int industry_num_order_28 = 0.0;
int industry_num_order_29 = 0.0;
int industry_num_order_30 = 0.0;

};


