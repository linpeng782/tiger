//
// Created by song on 2022/1/18.
//


# pragma once

#include <stgTypes.h>
#include <string>
#include <math.h>
#include <sstream>
#include  <iostream>
#include <string>
#include "MiscUtils.h"
#include "SpdLogger.h"
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

inline int cmpAscByKey(const std::pair<double, double> &x, const std::pair<double, double> &y) {
    return x.first < y.first;
}


inline int cmpDescByKey(const std::pair<double, double> &x, const std::pair<double, double> &y) {
    return x.first > y.first;
}


/**
 * 去除source字符串的首尾指定字符
 * @param source 字符串
 * @param trimStr 指定字符
 * @return
 */
inline std::string Trim(std::string source, std::string trimStr) {
    size_t n = source.find_last_not_of(trimStr);
    if( n != std::string::npos) {
        source.erase(n + 1, source.size() - n);
    }
    n = source.find_first_not_of(trimStr);
    if(n != std::string::npos) {
        source.erase(0, n);
    }
    return source;
}



/**
 * 去除source字符串的首部指定字符
 * @param source
 * @param trimStr
 * @return
 */
inline std::string TrimStart(std::string source, std::string trimStr) {
    size_t n = source.find_first_not_of(trimStr);
    if(n != std::string::npos) {
        source.erase(0, n);
    }
    return source;
}

/**
 * 去除source字符串的尾部指定字符
 * @param source
 * @param trimStr
 * @return
 */
inline std::string TrimEnd(std::string source, std::string trimStr) {
    size_t n = source.find_last_not_of(trimStr);
    if( n != std::string::npos) {
        source.erase(n + 1, source.size() - n);
    }
    return source;
}

inline PriceVolum GetNextValue(int symbol,int64_t timestamp,std::vector<PriceVolum> & lastMP){

    const auto  item = std::find_if(lastMP.begin(),lastMP.end(),[&](const PriceVolum & p){
            return (timestamp <= p.datetime);
        });

        if(item != lastMP.end()){
            return *item;
        }else{
            PriceVolum aa = {};
            return aa;
        }
}


/**
 * 按照指定格式切割字符串
*/



/**
 * 将trades字符串切分成字符串数组
 * @param trade
 * @return
 */
inline std::vector<std::string> splitTrade(std::string trade, int columns) {

    std::vector<std::string> fields;
    fields.reserve(columns);

    std::stringstream X(trade);
    std::string tmp;
    int index = 0;
    while (getline(X, tmp, ',')) {
        fields.push_back(tmp);
        index++;
    }
    if(index < columns)
    {
        fields.push_back("");
    }

    return fields;
}


inline std::vector<std::string> splitStr(std::string trade,std::string delim) {

    std::vector<std::string> fields;
    
    std::stringstream X(trade);
    std::string tmp;

    //while (getline(X, tmp, delim)) {
      //  fields.push_back(tmp);
   // }

    return fields;
}

inline std::string& replace_all(std::string& src, const std::string& old_value, const std::string& new_value) {
	// 每次重新定位起始位置，防止上轮替换后的字符串形成新的old_value
	for (std::string::size_type pos(0); pos != std::string::npos; pos += new_value.length()) {
		if ((pos = src.find(old_value, pos)) != std::string::npos) {
			src.replace(pos, old_value.length(), new_value);
		}
		else break;
	}
	return src;
}

inline time_t convertTimeStr2TimeStamp(std::string timeStr){
    struct tm timeinfo;
    strptime(timeStr.c_str(), "%Y-%m-%d %H:%M:%S",  &timeinfo);
    time_t timeStamp = mktime(&timeinfo);
    printf("timeStamp=%ld\n",timeStamp);
    return timeStamp;
}

inline bool get_all_files(const std::string& dir_in, std::vector<std::string>& files) {
    if (dir_in.empty()) {
        return false;
    }
    struct stat s;
    stat(dir_in.c_str(), &s);
    if (!S_ISDIR(s.st_mode)) {
        return false;
    }
    DIR* open_dir = opendir(dir_in.c_str());
    if (NULL == open_dir) {
        std::exit(EXIT_FAILURE);
    }
    dirent* p = nullptr;
    while( (p = readdir(open_dir)) != nullptr) {
        struct stat st;
        if (p->d_name[0] != '.') {
            //因为是使用devC++ 获取windows下的文件，所以使用了 "\" ,linux下要换成"/"
            std::string name = dir_in + std::string("/") + std::string(p->d_name);
            stat(name.c_str(), &st);
            if (S_ISDIR(st.st_mode)) {
                get_all_files(name, files);
            }
            else if (S_ISREG(st.st_mode)) {
                files.push_back(name);
            }
        }
    }
    closedir(open_dir);
    return true;
}

/**
 * 将symbol 和 source 进行合并
 * @param symbol
 * @param source
 * @return
 */
inline std::string mergeSymbolSource(std::string symbol, Source source) {
    if(source == BINANCE_FUTURE) {
        return symbol + "_f";
    }
    if(source == BINANCE_SPOT) {
        return symbol + "_s";
    }
    return symbol;
}


/**
 * 拆分获取symbol和source
 * @param mSymbol mSymbol
 * @param symbol symbol
 * @param source source
 */
inline void splitMSymbol(std::string mSymbol, std::string &symbol, Source &source) {
    int l = mSymbol.length();
    symbol = mSymbol.substr(0, l-2);
    std::string _end = mSymbol.substr(l-2, l);
    if(_end == "_f") {
        source = BINANCE_FUTURE;
    } else if(_end == "_s") {
        source = BINANCE_SPOT;
    } else {
        //
    }
}


#define Precision_Atol (1e-7) //数值精度
/**
 *
 * @param a
 * @param b
 * @param atol
 * @return 0(a=b) 1(a>b) -1(a<b)
 */
inline int compare(double a, double b, const double atol = Precision_Atol)
{
    if (fabs(a - b) < atol)
    {
        return 0;
    }
    else if (a > b)
    {
        return 1;
    }
    else
    {
        return -1;
    }
}


///**
// * 精度函数
// * @param f 浮点数
// * @param n 精度
// * @return
// */
//inline double round(double f, int n)
//{
//    double p = pow(10, n);
//    return (int)(f * p + 0.5) / p;
//}

/**
 * 精度函数
 * @param f 浮点数
 * @param n 精度
 * @return
 */
inline double round(double f, int n)
{
    double p = pow(10, n);
    if(f >0) {
        return (int)(f * p + 0.5) / p;
    }
    return (int)(f * p - 0.5) / p;

}

//初始化成交延时
const int tradeLatencies = 1000;

//初始化OrderBook延时
const int orderBookLatencies = 2000;

//初始化OnRtnOrder的时间
const int orderUpdateLatencies = 3000;

//初始化insertOrder的时间
const int orderInsertLatencies = 4000;

// cancelOrder的时间
const int orderCancelLatencies = 5000;

// errorInfo 延迟
const int errorInfoLatencies = 5000;

