# tiger
simulation platform for binance, C++ based


## run demo 
./engine ./libdemo5.so ./config.json

## data demo
* future
  * TRADES_GALAUSDT_FUTURE_20220220.csv
  * BOOK_GALAUSDT_FUTURE_20220220.csv
* spot
  * TRADES_GALAUSDT_SPOT_20220220.csv
  * BOOK_GALAUSDT_SPOT_20220220.csv

## config.json
* tradeDate 交易日期
* dataPath  数据所在路径
* resultPath 结果存储路径
* instrumentPath instrument.csv路径
* symbol 交易合约
* tradeContent 交易的内容
  * spot 现货交易内容
  * future 期货交易内容