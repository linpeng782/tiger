//stgTypes.h: 策略接口基础类型，兼容binance现货和期货
#ifndef _STG_TYPES_H_
#define _STG_TYPES_H_
#pragma once

//#include <ApiCommon.h>

#include <stdint.h>
#include <vector>
#include <map>
#include <string>

using TEventType = char[24];
using TSymbol = char[16];
using TAsset = char[16];
using TClientOrderID = char[32];
using TMsgBuf = char[128];

const int STG_MAX_DEPTH = 1000;

enum Source
{
    BINANCE_SPOT = 0,
    BINANCE_FUTURE
};

enum Side
{
    SELL = 0,
    BUY
};

enum TPosSide
{
    POS_SIDE_BOTH = 0,
    POS_SIDE_LONG,
    POS_SIDE_SHORT
};

enum OffsetFlag
{
    CLOSE = 0,
    OPEN,
    BOTH
};

enum OrderType
{
    OT_UNKNOWN = 0,
    OT_LIMIT,
    OT_MARKET
};

enum TimeInForce
{
    TIF_UNKNOWN = 0,
    TIF_GTC,     //Good Till Cancel
    TIF_IOC,     //Immediate or Cancel
    TIF_FOK,     //Fill or Kill
};

enum TExecutionType
{
    ET_UNKNOWN = 0,
    ET_NEW,
    ET_CANCELED,
    ET_REPLACED,
    ET_REJECTED,
    ET_CALCULATED,
    ET_TRADE,
    ET_EXPIRED
};

enum TOrderStatus
{
    OS_UNKNOWN = 0,
    OS_NEW,
    OS_PARTIALLY_FILLED,
    OS_FILLED,
    OS_PENDING_CANCEL,
    OS_CANCELED,
    OS_REJECTED,
    OS_EXPIRED
};

enum ReqType
{
    REQ_UNKNOWN = 0,
    FUTURE_REQ_NEW_ORDER,
    FUTURE_REQ_CANCEL_ORDER,
    FUTURE_REQ_CANCEL_ALL_ALIVE_ORDER,
    SPOT_REQ_NEW_ORDER = 100,
    SPOT_REQ_CANCEL_ORDER,
    SPOT_REQ_CANCEL_ALL_ALIVE_ORDER,
};

struct AggTrade
{
    Source source;
    int64_t eventTime;
    TSymbol symbol;
    int64_t aggTradeID;
    double  price;
    double  quantity;
    int64_t	firstTradeID;
    int64_t	lastTradeID;
    int64_t tradeTime;
    bool isBuyerMarketMaker;

};

struct Order
{
    int          ApplSeqNum;
    int          symbol;
    double       price;
    int64_t      orderQty;
    int          side;
    int64_t      datetime;  
    int          ordType;
    int          entrust_type;
};


struct Trade
{
    int           symbol;
    double        price;
    int           volume;
    int           type;
    std::string   sale_id;
    double        sell_p;
    std::string   buy_id;
    double        buy_p;
    int64_t       datetime;
};

struct BookTicker
{
    Source source;
    int64_t orderBookUpdateID;
    int64_t eventTime;
    int64_t transactionTime;
    TSymbol symbol;
    double bestBidPrice;
    double bestBidQty;
    double bestAskPrice;
    double bestAskQty;

};

struct PriceQty
{
    int Price;
    int64_t Quantity;
};

struct Tick
{
    int64_t datetime;
    int    price;
    int64_t   total_volume; // = msgOutputTime in spot 对应tardis的 timestamp
    int64_t   value;
    std::vector<PriceQty> asks;
    std::vector<PriceQty> bids;
    std::string BS;
    int symbol;
};

struct DayFactor{
    std::string   trade_date;
    int    symbol;
    float  volume_last;
    float  amount_last;
    float  avg_vol_20days;
    float  avg_amount_20days;
    float  avg_realclose_5days;
    float  avg_realclose_20days;
    float  avg_realclose_60days;
    float  tclose_last;
    float  real_close_last;
    float  high_last;
    float  low_last;
    float  matiply_ratio;
    float  backward_adjratio;
    int    vol_90_percent;
    int    vol_25_percent;
    int    vol_90_percent_avg_20days;
    int    vol_25_percent_avg_20days;
    float  beta_up_avg_60days;
    float  beta_down_avg_60days;
    float  beta_amount_avg_60days;

    float p_pre_skew;
    float vol_pre_skew;
    float dp_pre_skew;
    float abs_dp_pre_skew;
    float min_range_pre_skew;
    float net_ratio_pre_skew;
    float imbalance_ratio_pre_skew;
    float p_pre_std;
    float vol_pre_std;
    float dp_pre_std;
    float abs_dp_pre_std;
    float min_range_pre_std;
    float net_ratio_pre_std;
    float imbalance_ratio_pre_std;
    float p_pre_skew_up;
    float vol_pre_skew_up;
    float dp_pre_skew_up;
    float abs_dp_pre_skew_up;
    float min_range_pre_skew_up;
    float net_ratio_pre_skew_up;
    float p_pre_std_up;
    float vol_pre_std_up;
    float dp_pre_std_up;
    float abs_dp_pre_std_up;
    float min_range_pre_std_up;
    float net_ratio_pre_std_up;
    float p_pre_skew_down;
    float vol_pre_skew_down;
    float dp_pre_skew_down;
    float abs_dp_pre_skew_down;
    float min_range_pre_skew_down;
    float net_ratio_pre_skew_down;
    float p_pre_std_down;
    float vol_pre_std_down;
    float dp_pre_std_down;
    float abs_dp_pre_std_down;
    float min_range_pre_std_down;
    float net_ratio_pre_std_down;
    float pre_EF;
    float pre_netratio;
    float pre_HHI;
    float pre_HHI_up;
    float pre_HHI_down;
    float pre_HHI_vol;

    int Holiday_Last_Holiday_Distance;
    int Holiday_Next_Holiday_Distance;
    int Holiday_Withdraw_Distance;
    int Holiday_Next_Holiday_Length;
    float Performance_Sensitive;

    float amount_ratio_5min_0;
    float amount_ratio_5min_1;
    float amount_ratio_5min_2;
    float amount_ratio_5min_3;
    float amount_ratio_5min_4;
    float amount_ratio_5min_5;
    float amount_ratio_5min_6;
    float amount_ratio_5min_7;
    float amount_ratio_5min_8;
    float amount_ratio_5min_9;
    float amount_ratio_5min_10;
    float amount_ratio_5min_11;
    float amount_ratio_5min_12;
    float amount_ratio_5min_13;
    float amount_ratio_5min_14;
    float amount_ratio_5min_15;
    float amount_ratio_5min_16;
    float amount_ratio_5min_17;
    float amount_ratio_5min_18;
    float amount_ratio_5min_19;
    float amount_ratio_5min_20;
    float amount_ratio_5min_21;
    float amount_ratio_5min_22;
    float amount_ratio_5min_23;
    float amount_ratio_5min_24;
    float amount_ratio_5min_25;
    float amount_ratio_5min_26;
    float amount_ratio_5min_27;
    float amount_ratio_5min_28;
    float amount_ratio_5min_29;
    float amount_ratio_5min_30;
    float amount_ratio_5min_31;
    float amount_ratio_5min_32;
    float amount_ratio_5min_33;
    float amount_ratio_5min_34;
    float amount_ratio_5min_35;
    float amount_ratio_5min_36;
    float amount_ratio_5min_37;
    float amount_ratio_5min_38;
    float amount_ratio_5min_39;
    float amount_ratio_5min_40;
    float amount_ratio_5min_41;
    float amount_ratio_5min_42;
    float amount_ratio_5min_43;
    float amount_ratio_5min_44;
    float amount_ratio_5min_45;
    float amount_ratio_5min_46;
    float amount_ratio_5min_47;
    float amount_ratio_5min_48;
    
    int industry_code;
    double avg_distance;
};

struct MarketDataField {
    uint32_t datatype;
    Order order;  // fund 复用
    Trade trade;  // fund 复用
    Tick tick;    // fund 复用
    std::string datetime;
    bool     Is_NextDay;
};

struct PriceVolum{
    int64_t      symbol;
    std::string  symboltime;
    double       price;
    int64_t      volume;
    int64_t      datetime;
};

struct Instrument
{
    Source source;
    TSymbol symbol;
    TAsset base_asset;
    float tick_size; //价格的最小变动
    float step_size; //数量的最小变动
    float min_notional;

};

struct OrderUpdate
{
    Source source;
    int64_t eventTime;
    int64_t transactionTime;
    TSymbol symbol;
    TClientOrderID clientOrderId;
    Side side;
    OrderType orderType;
    OrderType originalOrderType;
    TimeInForce timeInForce;
    double originalQuantity;
    double originalPrice;
    double averagePrice;
    TExecutionType executionType;
    TOrderStatus orderStatus;
    int64_t orderId;
    double orderLastFilledQuantity;
    double orderFilledAccumulatedQuantity;
    double lastFilledPrice;
    TAsset commissionAsset;
    double commission;
    int64_t orderTradeTime;
    int64_t tradeId;
    double bidsNotional;
    double asksNotional;
    bool isMakerSide;
    bool isReduceOnly;
    TPosSide positionSide;
    bool isCloseAll;
    double activationPrice;
    double callbackRate;

    //isFromRspNew :
    bool isFromRspNew;  //true表示RspNewOrder转换来
    int	errorCode;      //非零表示出错，且仅errorCode和errorMsg有效
    TMsgBuf	errorMsg;   //错误信息

};


//仅期货
struct Position
{
    TSymbol symbol;
    double future_exposure; // 期货持仓
};

//期货/现货
struct BalanceItem
{
    Source source;
    TAsset asset;

    double free;
    double locked;
    double total;
};

#endif //end _STG_TYPES_H_


