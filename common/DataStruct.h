#ifndef _DATASTRUCT_H_
#define  _DATASTRUCT_H_

#include <cstring>

typedef struct StockMDLev2MarketData
	{
			
		///证券代码
		char	SecurityID[31];

		///行情交易所代码
		char	ExchangeID;

		///时间戳
		int	DataTimeStamp;

		///昨收盘
		double	PreClosePrice;

		///今开盘
		double	OpenPrice;

		///成交笔数
		long long int	NumTrades;

		///成交总量
		long long int	TotalVolumeTrade;

		///成交总金额
		double	TotalValueTrade;

		///委托买入总量
		long long int	TotalBidVolume;

		///加权平均委托买价格
		double	AvgBidPrice;

		///委托卖出总量
		long long int	TotalAskVolume;

		///加权平均委托卖价格
		double	AvgAskPrice;

		///最高价
		double	HighestPrice;

		///最低价
		double	LowestPrice;

		///现价
		double	LastPrice;

		///申买价一
		double	BidPrice1;

		///申买量一
		long long int	BidVolume1;

		///申卖价一
		double	AskPrice1;

		///申卖量一
		long long int	AskVolume1;

		///申卖价二
		double	AskPrice2;

		///申卖量二
		long long int	AskVolume2;

		///申卖价三
		double	AskPrice3;

		///申卖量三
		long long int	AskVolume3;

		///申买价二
		double	BidPrice2;

		///申买量二
		long long int	BidVolume2;

		///申买价三
		double	BidPrice3;

		///申买量三
		long long int	BidVolume3;

		///申卖价四
		double	AskPrice4;

		///申卖量四
		long long int	AskVolume4;

		///申卖价五
		double	AskPrice5;

		///申卖量五
		long long int	AskVolume5;

		///申买价四
		double	BidPrice4;

		///申买量四
		long long int	BidVolume4;

		///申买价五
		double	BidPrice5;

		///申买量五
		long long int	BidVolume5;

		///申卖价六
		double	AskPrice6;

		///申卖量六
		long long int	AskVolume6;

		///申卖价七
		double	AskPrice7;

		///申卖量七
		long long int	AskVolume7;

		///申买价六
		double	BidPrice6;

		///申买量六
		long long int	BidVolume6;

		///申买价七
		double	BidPrice7;

		///申买量七
		long long int	BidVolume7;

		///申卖价八
		double	AskPrice8;

		///申卖量八
		long long int	AskVolume8;

		///申卖价九
		double	AskPrice9;

		///申卖量九
		long long int	AskVolume9;

		///申买价八
		double	BidPrice8;

		///申买量八
		long long int	BidVolume8;

		///申买价九
		double	BidPrice9;

		///申买量九
		long long int	BidVolume9;

		///申买价十
		double	BidPrice10;

		///申买量十
		long long int	BidVolume10;

		///申卖价十
		double	AskPrice10;

		///申卖量十
		long long int	AskVolume10;

		///附加信息1
		int	Info1;

		///附加信息2
		int	Info2;

		///附加信息3
		int	Info3;

		///涨停板价(只有深圳行情有效)
		double	UpperLimitPrice;

		///跌停板价(只有深圳行情有效)
		double	LowerLimitPrice;

		///今收盘价(只有上海行情有效)
		double	ClosePrice;

		///行情产品实时状态
		char	MDSecurityStat;

		///买入总笔数(只有上海行情有效)
		int	TotalBidNumber;

		///卖出总笔数(只有上海行情有效)
		int	TotalOfferNumber;

		///买入委托成交量最大等待时间(只有上海行情有效)
		int	BidTradeMaxDuration;

		///卖出委托成交量最大等待时间(只有上海行情有效)
		int	OfferTradeMaxDuration;

		///基金实时参考净值
		double	IOPV;

		///卖一价上总委托笔数
		int	Ask1NumOrders;

		///买一价上总委托笔数
		int	Bid1NumOrders;

		///卖二价上总委托笔数
		int	Ask2NumOrders;

		///买二价上总委托笔数
		int	Bid2NumOrders;

		///卖三价上总委托笔数
		int	Ask3NumOrders;

		///买三价上总委托笔数
		int	Bid3NumOrders;

		///卖四价上总委托笔数
		int	Ask4NumOrders;

		///买四价上总委托笔数
		int	Bid4NumOrders;

		///卖五价上总委托笔数
		int	Ask5NumOrders;

		///买五价上总委托笔数
		int	Bid5NumOrders;

		///卖六价上总委托笔数
		int	Ask6NumOrders;

		///买六价上总委托笔数
		int	Bid6NumOrders;

		///卖七价上总委托笔数
		int	Ask7NumOrders;

		///买七价上总委托笔数
		int	Bid7NumOrders;

		///卖八价上总委托笔数
		int	Ask8NumOrders;

		///买八价上总委托笔数
		int	Bid8NumOrders;

		///卖九价上总委托笔数
		int	Ask9NumOrders;

		///买九价上总委托笔数
		int	Bid9NumOrders;

		///卖十价上总委托笔数
		int	Ask10NumOrders;

		///买十价上总委托笔数
		int	Bid10NumOrders;

        StockMDLev2MarketData& operator = (const StockMDLev2MarketData & data){
            strcpy(this->SecurityID,data.SecurityID);
            this->ExchangeID = data.ExchangeID;
            this->DataTimeStamp = data.DataTimeStamp;
            this->PreClosePrice = data.PreClosePrice;
            this->OpenPrice = data.OpenPrice;
            this->NumTrades = data.NumTrades;
            this->TotalVolumeTrade = data.TotalVolumeTrade;
            this->TotalValueTrade = data.TotalValueTrade;
            this->TotalBidVolume = data.TotalBidVolume;
            this->AvgBidPrice = data.AvgBidPrice;
            this->TotalAskVolume = data.TotalAskVolume;
            this->AvgAskPrice = data.AvgAskPrice;
            this->HighestPrice = data.HighestPrice;
            this->LowestPrice = data.LowestPrice;
            this->LastPrice = data.LastPrice;
            this->BidPrice1 = data.BidPrice1;
            this->BidVolume1 = data.BidVolume1;
            this->AskPrice1 = data.AskPrice1;
            this->AskVolume1 = data.AskVolume1;
            this->AskPrice2 = data.AskPrice2;
            this->AskVolume2 = data.AskVolume2;
            this->AskPrice3 = data.AskPrice3;
            this->AskVolume3 = data.AskVolume3;
            this->BidPrice2 = data.BidPrice2;
            this->BidVolume2 = data.BidVolume2;
            this->BidPrice3 = data.BidPrice3;
            this->BidVolume3 = data.BidVolume3;
            this->AskPrice4 = data.AskPrice4;
            this->AskVolume4 = data.AskVolume4;
            this->AskPrice5 = data.AskPrice5;
            this->AskVolume5 = data.AskVolume5;
            this->BidPrice4 = data.BidPrice4;
            this->BidVolume4 = data.BidVolume4;
            this->BidPrice5 = data.BidPrice5;
            this->BidVolume5 = data.BidVolume5;
            this->AskPrice6 = data.AskPrice6;
            this->AskVolume6 = data.AskVolume6;
            this->AskPrice7 = data.AskPrice7;
            this->AskVolume7 = data.AskVolume7;
            this->BidPrice6 = data.BidPrice6;
            this->BidVolume6 = data.BidVolume6;
            this->BidPrice7 = data.BidPrice7;
            this->BidVolume7 = data.BidVolume7;
            this->AskPrice8 = data.AskPrice8;
            this->AskVolume8 = data.AskVolume8;
            this->AskPrice9 = data.AskPrice9;
            this->AskVolume9 = data.AskVolume9;
            this->BidPrice8 = data.BidPrice8;
            this->BidVolume8 = data.BidVolume8;
            this->BidPrice9 = data.BidPrice9;
            this->BidVolume9 = data.BidVolume9;
            this->BidPrice10 = data.BidPrice10;
            this->BidVolume10 = data.BidVolume10;
            this->AskPrice10 = data.AskPrice10;
            this->AskVolume10 = data.AskVolume10;
            this->Info1 = data.Info1;
            this->Info2 = data.Info2;
            this->Info3 = data.Info3;
            this->UpperLimitPrice = data.UpperLimitPrice;
            this->LowerLimitPrice = data.LowerLimitPrice;
            this->ClosePrice = data.ClosePrice;
            this->MDSecurityStat = data.MDSecurityStat;
            this->TotalBidNumber = data.TotalBidNumber;
            this->TotalOfferNumber = data.TotalOfferNumber;
            this->BidTradeMaxDuration = data.BidTradeMaxDuration;
            this->OfferTradeMaxDuration = data.OfferTradeMaxDuration;
            this->IOPV = data.IOPV;
            this->Ask1NumOrders = data.Ask1NumOrders;
            this->Bid1NumOrders = data.Bid1NumOrders;
            this->Ask2NumOrders = data.Ask2NumOrders;
            this->Bid2NumOrders = data.Bid2NumOrders;
            this->Ask3NumOrders = data.Ask3NumOrders;
            this->Bid3NumOrders = data.Bid3NumOrders;
            this->Ask4NumOrders = data.Ask4NumOrders;
            this->Bid4NumOrders = data.Bid4NumOrders;
            this->Ask5NumOrders = data.Ask5NumOrders;
            this->Bid5NumOrders = data.Bid5NumOrders;
            this->Ask6NumOrders = data.Ask6NumOrders;
            this->Bid6NumOrders = data.Bid6NumOrders;
            this->Ask7NumOrders = data.Ask7NumOrders;
            this->Bid7NumOrders = data.Bid7NumOrders;
            this->Ask8NumOrders = data.Ask8NumOrders;
            this->Bid8NumOrders = data.Bid8NumOrders;
            this->Ask9NumOrders = data.Ask9NumOrders;
            this->Bid9NumOrders = data.Bid9NumOrders;
            this->Ask10NumOrders = data.Ask10NumOrders;
            this->Bid10NumOrders = data.Bid10NumOrders;

            return *this;

        }

	} MyQuote ;


#endif