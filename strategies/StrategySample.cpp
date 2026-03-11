
#include "strategySample.h"
#include "common.h"
#include <fstream>
#include <json.hpp>

using nmjson = nlohmann::json;

StrategySample::StrategySample(std::string configStr)  {

    std::ifstream ifs(configStr);

    nmjson jsonCfg;

    ifs >> jsonCfg;

    tradeDate = jsonCfg["dayFactorData"];    // 交易日期 dayFactorPath 
    std::string factorPath = jsonCfg["dayFactorPath"];
    factorPath = factorPath  + tradeDate  + "/day_factor_" + tradeDate + ".csv";

    std::string stockDate = jsonCfg["stockListDate"];
    std::string stockPath = jsonCfg["stockListPath"];
    stockPath += "stock_list_" + stockDate + ".csv";

    std::string timeListPath = jsonCfg["timeListPath"];

    std::string datetradepath = jsonCfg["tradeDatePath"];

    std::string dataPath = jsonCfg["dataPath"];

    std::string Is_ExecFuture = jsonCfg["IsExecFuturePart"];//

    table_path = jsonCfg["tables_path"];

    std::vector<std::string> temppath;

    if(!get_all_files(table_path,temppath)){
        std::cout<<"read json config file failed, table_path"<< table_path<<endl;;
    }

    for(auto item : temppath){
        string::size_type  position = item.find("norm_table");

        if(position != std::string::npos){
           
            get_norm_tables(item);
            
        }

        // std::string::size_type pos1 = item.find("xxxx");

        // if(pos1 != std::string::npos){
        
        //     get_xxx();
        // }
    }

    startOfTheDay();

    readStockList(stockPath);

    readFactorPath(factorPath);

    readTimeList(timeListPath);

    readTradeDate(datetradepath);
    //std::cout<<"999999999999999999"<<std::endl;

    getTradePath(dataPath);

}

void StrategySample::get_norm_tables(std::string table_path){
    

    std::ifstream _csvInput(table_path);
    std::string row;
    int number = -1;
    while (getline(_csvInput,row))
    {
        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 2);
        if(number == -1){
            number++;
            continue;
        }else{
            int temp = std::stof(fields[0]) * 100;
            norm_tables.emplace(temp,std::stof(fields[1]));
            number++;
        }
        //cout<<"xxxxxxxxxxx fields[0] "<<fields[0]<<" fields[1] "<<fields[1]<<" number "<<number<<endl;
    }
}



void StrategySample::getTradePath(std::string path){

    for(auto & item : datetrade){
        std::string pathstr = path + item;
        std::vector<std::string> temppath;
        
        if(!get_all_files(pathstr,temppath)){   //filepaths
            
            std::cout<<"read json config file failed, dataPath: "<<pathstr<<std::endl;
        }
        tradePathMp.insert(std::make_pair(item,temppath));
    }

    for(auto & item : tradePathMp){
        for(auto & inner : item.second){
            if(inner.find("_trade_") != inner.npos){
                tempV.push_back(inner);
            }
        }
    }

    for(auto & item : tempV){
        std::cout<<"exec container file  path: "<<item<<std::endl;
    }
}


bool StrategySample::get_all_files(const std::string& dir_in, std::vector<std::string>& files) {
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
void StrategySample::readTradeDate(std::string tradeDate){

    std::ifstream _csvInput(tradeDate);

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
                datetrade.push_back(fields[0]);
             }
             
         }
     }
}

void StrategySample::readStockList(std::string stockpath){

    std::ifstream _csvInput(stockpath);
    std::cout<<"read stock list file: "<<stockpath<<std::endl;
    std::string row;
    int number = -1;
    
    while (getline(_csvInput, row)) {

        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 1);

        if(number == -1){
            number++;
            continue;
        }else{
            
            StockIdMap.insert(std::make_pair(std::stoi(fields[0]),number));
            number++;
            
        }

    }

}


void StrategySample::readTimeList(std::string timelistpath){

    std::ifstream _csvInput(timelistpath);
    std::string row;
    int number = -1;
    
    while (getline(_csvInput, row)) {
        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 1);
        if(number == -1){
            number++;
            continue;
        }else{
            timelistMp.insert(std::make_pair(std::stoi(fields[0]),number));
            timereverseMp.insert(std::make_pair(number,std::stoi(fields[0])));
            number++;
        }

    }
    

}

StrategySample::~StrategySample(){}

void StrategySample::pre_start(ISysContext* pSysContext)
{
   
    assert(pSysContext);
    // 保存指针 用于下单撤单等操作
    m_pSysContext = pSysContext;
    
}


void StrategySample::readFactorPath(std::string factorpath){

    std::ifstream _csvInput(factorpath);
    std::cout<<"read factor file: "<<factorpath<<std::endl;
    std::string row;
    int number = -1;
    
    while (getline(_csvInput, row)) {

        std::vector<std::string> fields = splitTrade(TrimEnd(row, "\r\n"), 122);

        if(number == -1){
            number++;
            continue;
        }else{

            DayFactor  dayFactor = {};
            if(fields[0] == ""){
                continue;
            }

            dayFactor.trade_date = fields[0];

            if(fields[1] == ""){
                continue;
            }
            dayFactor.symbol = std::stoi(fields[1]);

            if(fields[2] == ""){
                dayFactor.volume_last = 0.0;
            }else{
                dayFactor.volume_last = std::stof(fields[2]);
            }

            if(fields[3] == ""){
                dayFactor.amount_last = 0.0;
            }else{
                dayFactor.amount_last = std::stof(fields[3]);
            }

            if(fields[4] == ""){
                dayFactor.avg_vol_20days = 0.0;
            }else{
                dayFactor.avg_vol_20days = std::stof(fields[4]);
            }
            
            
            if(fields[5] == ""){
                dayFactor.avg_amount_20days = 0.0;
            }else{
                dayFactor.avg_amount_20days = std::stof(fields[5]);
            }

            if(fields[6] == ""){
                dayFactor.avg_realclose_5days = 0.0;
            }else{
                dayFactor.avg_realclose_5days = std::stof(fields[6]);
            }

            if(fields[7] == ""){
                dayFactor.avg_realclose_20days = 0.0;
            }else{
                dayFactor.avg_realclose_20days = std::stof(fields[7]);
            }
            
            if(fields[8] == ""){
                dayFactor.avg_realclose_60days = 0.0;
            }else{
                dayFactor.avg_realclose_60days = std::stof(fields[8]);
            }

            if(fields[9] == ""){
                dayFactor.tclose_last = 0.0;
            }else{
                dayFactor.tclose_last = std::stof(fields[9]);
            }

            if(fields[10] == ""){
                dayFactor.real_close_last = 0.0;
            }else{
                dayFactor.real_close_last = std::stof(fields[10]);
            }

            if(fields[11] == ""){
                dayFactor.high_last = 0.0;
            }else{
                dayFactor.high_last = std::stof(fields[11]);
            }

            if(fields[12] == ""){
                dayFactor.low_last = 0.0;
            }else{
                dayFactor.low_last = std::stof(fields[12]);
            }
            
            if(fields[13] == ""){
                dayFactor.matiply_ratio = 0.0;
            }else{
                dayFactor.matiply_ratio = std::stof(fields[13]);
            }

            if(fields[14] == ""){
                dayFactor.backward_adjratio = 0.0;
            }else{
                dayFactor.backward_adjratio = std::stof(fields[14]);
            }

            if(fields[15] == ""){
                dayFactor.vol_90_percent = 0.0;
            }else{
                dayFactor.vol_90_percent = std::stof(fields[15]);
            }

            if(fields[16] == ""){
                dayFactor.vol_25_percent = 0.0;
            }else{
                dayFactor.vol_25_percent = std::stof(fields[16]);
            }

            if(fields[17] == ""){
                dayFactor.vol_90_percent_avg_20days = 0.0;
            }else{
                dayFactor.vol_90_percent_avg_20days = std::stof(fields[17]);
            }

            if(fields[18] == ""){
                dayFactor.vol_25_percent_avg_20days = 0.0;
            }else{
                dayFactor.vol_25_percent_avg_20days = std::stof(fields[18]);
            }

            if(fields[19] == ""){
                dayFactor.beta_up_avg_60days = 0.0;
            }else{
                dayFactor.beta_up_avg_60days = std::stold(fields[19]);
            }

            if(fields[20] == ""){
                dayFactor.beta_down_avg_60days = 0.0;
            }else{
                dayFactor.beta_down_avg_60days = std::stold(fields[20]);
            }

            if(fields[21] == ""){
                dayFactor.beta_amount_avg_60days = 0.0;
            }else{
                dayFactor.beta_amount_avg_60days = std::stold(fields[21]);
            }

            if(fields[22] == ""){
                dayFactor.p_pre_skew = 0.0;
            }else{
                dayFactor.p_pre_skew = std::stold(fields[22]);
            }

            if(fields[23] == ""){
                dayFactor.vol_pre_skew = 0.0;
            }else{
                dayFactor.vol_pre_skew = std::stold(fields[23]);
            }

            if(fields[24] == ""){
                dayFactor.dp_pre_skew = 0.0;
            }else{
                dayFactor.dp_pre_skew = std::stold(fields[24]);
            }

            if(fields[25] == ""){
                dayFactor.abs_dp_pre_skew = 0.0;
            }else{
                dayFactor.abs_dp_pre_skew = std::stold(fields[25]);
            }

            if(fields[26] == ""){
                dayFactor.min_range_pre_skew = 0.0;
            }else{
                dayFactor.min_range_pre_skew = std::stold(fields[26]);
            }

            if(fields[27] == ""){
                dayFactor.net_ratio_pre_skew = 0.0;
            }else{
                dayFactor.net_ratio_pre_skew = std::stold(fields[27]);
            }

            if(fields[28] == ""){
                dayFactor.imbalance_ratio_pre_skew = 0.0;
            }else{
                dayFactor.imbalance_ratio_pre_skew = std::stold(fields[28]);
            }

            if(fields[29] == ""){
                dayFactor.p_pre_std = 0.0;
            }else{
                dayFactor.p_pre_std = std::stold(fields[29]);
            }

            if(fields[30] == ""){
                dayFactor.vol_pre_std = 0.0;
            }else{
                dayFactor.vol_pre_std = std::stold(fields[30]);
            }

            if(fields[31] == ""){
                dayFactor.dp_pre_std = 0.0;
            }else{
                dayFactor.dp_pre_std = std::stold(fields[31]);
            }

            if(fields[32] == ""){
                dayFactor.abs_dp_pre_std = 0.0;
            }else{
                dayFactor.abs_dp_pre_std = std::stold(fields[32]);
            }

            if(fields[33] == ""){
                dayFactor.min_range_pre_std = 0.0;
            }else{
                dayFactor.min_range_pre_std = std::stold(fields[33]);
            }

            if(fields[34] == ""){
                dayFactor.net_ratio_pre_std = 0.0;
            }else{
                dayFactor.net_ratio_pre_std = std::stold(fields[34]);
            }

            if(fields[35] == ""){
                dayFactor.imbalance_ratio_pre_std = 0.0;
            }else{
                dayFactor.imbalance_ratio_pre_std = std::stold(fields[35]);
            }

            if(fields[36] == ""){
                dayFactor.p_pre_skew_up = 0.0;
            }else{
                dayFactor.p_pre_skew_up = std::stold(fields[36]);
            }

            if(fields[37] == ""){
                dayFactor.vol_pre_skew_up = 0.0;
            }else{
                dayFactor.vol_pre_skew_up = std::stold(fields[37]);
            }

            if(fields[38] == ""){
                dayFactor.dp_pre_skew_up = 0.0;
            }else{
                dayFactor.dp_pre_skew_up = std::stold(fields[38]);
            }

            if(fields[39] == ""){
                dayFactor.abs_dp_pre_skew_up = 0.0;
            }else{
                dayFactor.abs_dp_pre_skew_up = std::stold(fields[39]);
            }

            if(fields[40] == ""){
                dayFactor.min_range_pre_skew_up = 0.0;
            }else{
                dayFactor.min_range_pre_skew_up = std::stold(fields[40]);
            }

            if(fields[41] == ""){
                dayFactor.net_ratio_pre_skew_up = 0.0;
            }else{
                dayFactor.net_ratio_pre_skew_up = std::stold(fields[41]);
            }

            if(fields[42] == ""){
                dayFactor.p_pre_std_up = 0.0;
            }else{
                dayFactor.p_pre_std_up = std::stold(fields[42]);
            }

            if(fields[43] == ""){
                dayFactor.vol_pre_std_up = 0.0;
            }else{
                dayFactor.vol_pre_std_up = std::stold(fields[43]);
            }

            if(fields[44] == ""){
                dayFactor.dp_pre_std_up = 0.0;
            }else{
                dayFactor.dp_pre_std_up = std::stold(fields[44]);
            }

            if(fields[45] == ""){
                dayFactor.abs_dp_pre_std_up = 0.0;
            }else{
                dayFactor.abs_dp_pre_std_up = std::stold(fields[45]);
            }

            if(fields[46] == ""){
                dayFactor.min_range_pre_std_up = 0.0;
            }else{
                dayFactor.min_range_pre_std_up = std::stold(fields[46]);
            }

            if(fields[47] == ""){
                dayFactor.net_ratio_pre_std_up = 0.0;
            }else{
                dayFactor.net_ratio_pre_std_up = std::stold(fields[47]);
            }

            if(fields[48] == ""){
                dayFactor.p_pre_skew_down = 0.0;
            }else{
                dayFactor.p_pre_skew_down = std::stold(fields[48]);
            }

            if(fields[49] == ""){
                dayFactor.vol_pre_skew_down = 0.0;
            }else{
                dayFactor.vol_pre_skew_down = std::stold(fields[49]);
            }

            if(fields[50] == ""){
                dayFactor.dp_pre_skew_down = 0.0;
            }else{
                dayFactor.dp_pre_skew_down = std::stold(fields[50]);
            }

            if(fields[51] == ""){
                dayFactor.abs_dp_pre_skew_down = 0.0;
            }else{
                dayFactor.abs_dp_pre_skew_down = std::stold(fields[51]);
            }

            if(fields[52] == ""){
                dayFactor.min_range_pre_skew_down = 0.0;
            }else{
                dayFactor.min_range_pre_skew_down = std::stold(fields[52]);
            }

            if(fields[53] == ""){
                dayFactor.net_ratio_pre_skew_down = 0.0;
            }else{
                dayFactor.net_ratio_pre_skew_down = std::stold(fields[53]);
            }

            if(fields[54] == ""){
                dayFactor.p_pre_std_down = 0.0;
            }else{
                dayFactor.p_pre_std_down = std::stold(fields[54]);
            }

            if(fields[55] == ""){
                dayFactor.vol_pre_std_down = 0.0;
            }else{
                dayFactor.vol_pre_std_down = std::stold(fields[55]);
            }

            if(fields[56] == ""){
                dayFactor.dp_pre_std_down = 0.0;
            }else{
                dayFactor.dp_pre_std_down = std::stold(fields[56]);
            }

            if(fields[57] == ""){
                dayFactor.abs_dp_pre_std_down = 0.0;
            }else{
                dayFactor.abs_dp_pre_std_down = std::stold(fields[57]);
            }

            if(fields[58] == ""){
                dayFactor.min_range_pre_std_down = 0.0;
            }else{
                dayFactor.min_range_pre_std_down = std::stold(fields[58]);
            }

            if(fields[59] == ""){
                dayFactor.net_ratio_pre_std_down = 0.0;
            }else{
                dayFactor.net_ratio_pre_std_down = std::stold(fields[59]);
            }

            if(fields[60] == ""){
                dayFactor.pre_EF = 0.0;
            }else{
                dayFactor.pre_EF = std::stold(fields[60]);
            }

            if(fields[61] == ""){
                dayFactor.pre_netratio = 0.0;
            }else{
                dayFactor.pre_netratio = std::stold(fields[61]);
            }

            if(fields[62] == ""){
                dayFactor.pre_HHI = 0.0;
            }else{
                dayFactor.pre_HHI = std::stold(fields[62]);
            }

            if(fields[63] == ""){
                dayFactor.pre_HHI_up = 0.0;
            }else{
                dayFactor.pre_HHI_up = std::stold(fields[63]);
            }

            if(fields[64] == ""){
                dayFactor.pre_HHI_down = 0.0;
            }else{
                dayFactor.pre_HHI_down = std::stold(fields[64]);
            }

            if(fields[65] == ""){
                dayFactor.pre_HHI_vol = 0.0;
            }else{
                dayFactor.pre_HHI_vol = std::stold(fields[65]);
            }

            if(fields[66] == ""){
                dayFactor.Holiday_Last_Holiday_Distance = 0.0;
            }else{
                dayFactor.Holiday_Last_Holiday_Distance = std::stold(fields[66]);
            }

            if(fields[67] == ""){
                dayFactor.Holiday_Next_Holiday_Distance = 0.0;
            }else{
                dayFactor.Holiday_Next_Holiday_Distance = std::stold(fields[67]);
            }

            if(fields[68] == ""){
                dayFactor.Holiday_Withdraw_Distance = 0.0;
            }else{
                dayFactor.Holiday_Withdraw_Distance = std::stold(fields[68]);
            }

            if(fields[69] == ""){
                dayFactor.Holiday_Next_Holiday_Length = 0.0;
            }else{
                dayFactor.Holiday_Next_Holiday_Length = std::stold(fields[69]);
            }

            if(fields[70] == ""){
                dayFactor.Performance_Sensitive = 0.0;
            }else{
                dayFactor.Performance_Sensitive = std::stold(fields[70]);
            }

            if(fields[71] == ""){
                dayFactor.amount_ratio_5min_0 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_0 = std::stold(fields[71]);
            }

            if(fields[72] == ""){
                dayFactor.amount_ratio_5min_1 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_1 = std::stold(fields[72]);
            }

            if(fields[73] == ""){
                dayFactor.amount_ratio_5min_2 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_2 = std::stold(fields[73]);
            }

            if(fields[74] == ""){
                dayFactor.amount_ratio_5min_3 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_3 = std::stold(fields[74]);
            }

            if(fields[75] == ""){
                dayFactor.amount_ratio_5min_4 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_4 = std::stold(fields[75]);
            }

            if(fields[76] == ""){
                dayFactor.amount_ratio_5min_5 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_5 = std::stold(fields[76]);
            }

            if(fields[77] == ""){
                dayFactor.amount_ratio_5min_6 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_6 = std::stold(fields[77]);
            }

            if(fields[78] == ""){
                dayFactor.amount_ratio_5min_7 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_7 = std::stold(fields[78]);
            }

            if(fields[79] == ""){
                dayFactor.amount_ratio_5min_8 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_8 = std::stold(fields[79]);
            }

            if(fields[80] == ""){
                dayFactor.amount_ratio_5min_9 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_9 = std::stold(fields[80]);
            }

            if(fields[81] == ""){
                dayFactor.amount_ratio_5min_10 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_10 = std::stold(fields[81]);
            }

            if(fields[82] == ""){
                dayFactor.amount_ratio_5min_11 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_11 = std::stold(fields[82]);
            }

            if(fields[83] == ""){
                dayFactor.amount_ratio_5min_12 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_12 = std::stold(fields[83]);
            }

            if(fields[84] == ""){
                dayFactor.amount_ratio_5min_13 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_13 = std::stold(fields[84]);
            }

            if(fields[85] == ""){
                dayFactor.amount_ratio_5min_14 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_14 = std::stold(fields[85]);
            }

            if(fields[86] == ""){
                dayFactor.amount_ratio_5min_15 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_15 = std::stold(fields[86]);
            }

            if(fields[87] == ""){
                dayFactor.amount_ratio_5min_16 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_16 = std::stold(fields[87]);
            }

            if(fields[88] == ""){
                dayFactor.amount_ratio_5min_17 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_17 = std::stold(fields[88]);
            }

            if(fields[89] == ""){
                dayFactor.amount_ratio_5min_18 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_18 = std::stold(fields[89]);
            }

            if(fields[90] == ""){
                dayFactor.amount_ratio_5min_19 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_19 = std::stold(fields[90]);
            }

            if(fields[91] == ""){
                dayFactor.amount_ratio_5min_20 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_20 = std::stold(fields[91]);
            }

            if(fields[92] == ""){
                dayFactor.amount_ratio_5min_21 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_21 = std::stold(fields[92]);
            }

            if(fields[93] == ""){
                dayFactor.amount_ratio_5min_22 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_22 = std::stold(fields[93]);
            }

            if(fields[94] == ""){
                dayFactor.amount_ratio_5min_23 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_23 = std::stold(fields[94]);
            }

            if(fields[95] == ""){
                dayFactor.amount_ratio_5min_24 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_24 = std::stold(fields[95]);
            }

            if(fields[96] == ""){
                dayFactor.amount_ratio_5min_25 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_25 = std::stold(fields[96]);
            }

            if(fields[97] == ""){
                dayFactor.amount_ratio_5min_26 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_26 = std::stold(fields[97]);
            }

            if(fields[98] == ""){
                dayFactor.amount_ratio_5min_27 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_27 = std::stold(fields[98]);
            }

            if(fields[99] == ""){
                dayFactor.amount_ratio_5min_28 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_28 = std::stold(fields[99]);
            }

            if(fields[100] == ""){
                dayFactor.amount_ratio_5min_29 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_29 = std::stold(fields[100]);
            }

            if(fields[101] == ""){
                dayFactor.amount_ratio_5min_30 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_30 = std::stold(fields[101]);
            }

            if(fields[102] == ""){
                dayFactor.amount_ratio_5min_31 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_31 = std::stold(fields[102]);
            }

            if(fields[103] == ""){
                dayFactor.amount_ratio_5min_32 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_32 = std::stold(fields[103]);
            }

            if(fields[104] == ""){
                dayFactor.amount_ratio_5min_33 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_33 = std::stold(fields[104]);
            }

            if(fields[105] == ""){
                dayFactor.amount_ratio_5min_34 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_34 = std::stold(fields[105]);
            }

            if(fields[106] == ""){
                dayFactor.amount_ratio_5min_35 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_35 = std::stold(fields[106]);
            }

            if(fields[107] == ""){
                dayFactor.amount_ratio_5min_36 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_36 = std::stold(fields[107]);
            }

            if(fields[108] == ""){
                dayFactor.amount_ratio_5min_37 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_37 = std::stold(fields[108]);
            }

            if(fields[109] == ""){
                dayFactor.amount_ratio_5min_38 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_38 = std::stold(fields[109]);
            }

            if(fields[110] == ""){
                dayFactor.amount_ratio_5min_39 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_39 = std::stold(fields[110]);
            }

            if(fields[111] == ""){
                dayFactor.amount_ratio_5min_40 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_40 = std::stold(fields[111]);
            }

            if(fields[112] == ""){
                dayFactor.amount_ratio_5min_41 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_41 = std::stold(fields[112]);
            }

            if(fields[113] == ""){
                dayFactor.amount_ratio_5min_42 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_42 = std::stold(fields[113]);
            }

            if(fields[114] == ""){
                dayFactor.amount_ratio_5min_43 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_43 = std::stold(fields[114]);
            }

            if(fields[115] == ""){
                dayFactor.amount_ratio_5min_44 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_44 = std::stold(fields[115]);
            }

            if(fields[116] == ""){
                dayFactor.amount_ratio_5min_45 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_45 = std::stold(fields[116]);
            }

            if(fields[117] == ""){
                dayFactor.amount_ratio_5min_46 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_46 = std::stold(fields[117]);
            }

            if(fields[118] == ""){
                dayFactor.amount_ratio_5min_47 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_47 = std::stold(fields[118]);
            }

            if(fields[119] == ""){
                dayFactor.amount_ratio_5min_48 = 0.0;
            }else{
                dayFactor.amount_ratio_5min_48 = std::stold(fields[119]);
            }

            if(fields[120] == ""){
                dayFactor.industry_code = 0.0;
            }else{
                dayFactor.industry_code = std::stold(fields[120]);
            }

            if(fields[121] == ""){
                dayFactor.avg_distance = 0.0;
            }else{
                dayFactor.avg_distance = std::stold(fields[121]);
            }

            dayFactorMp.insert(std::make_pair(std::stoi(fields[1]),dayFactor));
        }

    }
    
     
}




void StrategySample::startOfTheDay()
{
    // Do something before a day
    // New The Cbuffs
    
    std::cout << "startOfTheDay" << std::endl;
    
    ZBTickDataCbuff = new hfs_cbuffer<ZBTickData> * [StockNum];
	BidAskSnapDataCbuff = new hfs_cbuffer<BidAskSnapData> * [StockNum];
    ZBOrderDataCbuff = new hfs_cbuffer<ZBOrderData> * [StockNum];

    ZVTickDataCbuff = new hfs_cbuffer<ZVTickData> * [StockNum];
    ZPTickDataCbuff = new hfs_cbuffer<ZPTickData> * [StockNum];

	for (unsigned int i = 0; i < StockNum; i++) 
    {
		ZBTickDataCbuff[i] = new hfs_cbuffer<ZBTickData>(1801); 
        BidAskSnapDataCbuff[i] = new hfs_cbuffer<BidAskSnapData>(1801);
        ZBOrderDataCbuff[i] = new hfs_cbuffer<ZBOrderData>(1801); 

        ZVTickDataCbuff[i] = new hfs_cbuffer<ZVTickData>(1801);  
        ZPTickDataCbuff[i] = new hfs_cbuffer<ZPTickData>(1801);  
	};  
   std::cout << "AllData Loaded" << std::endl;
}


int StrategySample:: LoadDailyList(std::string file_path)
{
	std::stringstream buffer;
    std::ifstream inFile2(file_path, ios::in);
    buffer << inFile2.rdbuf();
    std::string AllStr = buffer.str();
	std::stringstream sss2(AllStr);
    std::string inlineStr;
    int i = 0;
    while (getline(sss2, inlineStr, '\n'))
	{
        int DateInt = atoi(inlineStr.substr(0,8).c_str());
        DateIdMap[DateInt] = i;
        i += 1;
    }
    return i;
}

void StrategySample::endOfTheDay(){

}



