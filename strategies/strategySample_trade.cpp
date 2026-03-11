#include "strategySample.h"
#include <fstream>
#include <chrono>
#include <iostream>
#include <thread>
#include <typeinfo>
#include <algorithm>
#include <cmath>

void StrategySample::handle_data(const MarketDataField& data){

    if(!data.Is_NextDay){

        if(data.datatype == 1)
        {
            handle_data_order(data.order);
        }else if(data.datatype == 2){
            handle_data_trade_one(data.trade);
            handle_data_trade_two(data.trade);
            handle_data_trade_three(data.trade);
        }else if(data.datatype == 3){
            handle_data_tick(data.tick);
        }   

    }
    else
    {
        //trade
        ofi.close();
        ofi2.close();
        ofi3.close();
        ofi4.close();
        ofi5.close();
        ofi6.close();
        ofi7.close();
        ofi8.close();
        ofi9.close();
        ofi10.close();
        ofi11.close();
        ofi12.close();
        ofi13.close();
        ofi14.close();
        ofi15.close();
        ofi16.close();
        ofi17.close();
        ofi18.close();
        ofi19.close();
        ofi20.close();
        ofi21.close();
        ofi22.close();
        ofi23.close();
        ofi24.close();
        ofi25.close();
        ofi26.close();
        //tick
        ofi27.close();
        ofi28.close();
        ofi29.close();
        ofi30.close();
        ofi31.close();
        ofi32.close();
        ofi33.close();
        //order
        ofi34.close();
        ofi35.close();
        ofi36.close();
        ofi37.close();
        ofi38.close();
        ofi39.close();
        ofi40.close();
        ofi41.close();
        //OBJ
        ofi42.close();


        filepath = "/data/HFT_factor/trade/trade1/";
        filepath = filepath + data.datetime + ".csv";
        ofi.open(filepath,std::ios::app);
        if(!ofi){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"to_pre_close"<<","<<"to_last_5days_close"<<","<<"to_last_20days_close"<<","<<"to_last_60days_close"<<","<<"to_pre_VWAP"<<","<<"to_pre_high"<<","<<"to_pre_low"<<","<<"high_to_pre_close"<<","<<"low_to_pre_close"<<","<<"to_pre_QRR"<<","<<"avg_QRR_factor"<<","<<"avg_net_QRR_factor"<<","<<"move_300_factor"<<","<<"move_900_factor"<<","<<"avg_QRR_300_factor"<<","<<"avg_net_QRR_300_factor"<<","<<"move_allday"<<","<<"net_ratio_A_300"<<","<<"net_ratio_B_300"<<","<<"r_second"<<","<<"r_QRR_second"<<","<<"r_buy_QRR_second"<<","<<"r_sell_QRR_second"<<","<<"r_net_QRR_second"<<","<<"percent_90_buy_vol_ratio_300"<<std::endl;
        }

        filepath2 = "/data/HFT_factor/trade/trade2/";
        filepath2 = filepath2 + data.datetime + ".csv";
        ofi2.open(filepath2,std::ios::app);
        if(!ofi2){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi2<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"percent_90_sell_vol_ratio_300"<<","<<"percent_90_vol_ratio_300"<<","<<"percent_90_net_ratio_300"<<","<<"percent_25_buy_vol_ratio_300"<<","<<"percent_25_sell_vol_ratio_300"<<","<<"percent_25_vol_ratio_300"<<","<<"percent_25_net_ratio_300"<<","<<"Y_to_20days_percent_90_ratio"<<","<<"percent_90_to_20_ratio_20days"<<","<<"buy_ratio_exceed1_300"<<","<<"sell_ratio_exceed1_300"<<","<<"buy_ratio_exceed2_300"<<","<<"sell_ratio_exceed2_300"<<","<<"buy_ratio_exceed3_300"<<","<<"sell_ratio_exceed3_300"<<","<<"net_ratio_exceed1_300"<<","<<"net_ratio_exceed2_300"<<","<<"net_ratio_exceed3_300"<<","<<"up_odds_300"<<","<<"down_odds_300"<<","<<"up_odds_allday"<<","<<"down_odds_allday"<<","<<"Efficiency_price_300"<<","<<"Efficiency_num_300"<<","<<"Efficiency_vol_300"<<std::endl;
        }

        filepath3 = "/data/HFT_factor/trade/trade3/";
        filepath3 = filepath3 + data.datetime + ".csv";
        ofi3.open(filepath3,std::ios::app);
        if(!ofi3){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi3<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"Efficiency_price_allday"<<","<<"Efficiency_vol_allday"<<","<<"Flipping_depth_price_300"<<","<<"Flipping_depth_vol_300"<<","<<"Flipping_depth_num_300"<<","<<"Efficiency_price_netQRR_weighted_300"<<","<<"Efficiency_vol_direction_weighted_300"<<","<<"Efficiency_price_netQRR_weighted_allday"<<","<<"Efficiency_vol_direction_weighted_allday"<<","<<"Inefficiency_vol_ratio_300"<<","<<"Inefficiency_vol_ratio_allday"<<","<<"Inefficiency_buy_vol_ratio_300"<<","<<"Inefficiency_buy_vol_ratio_allday"<<","<<"Inefficiency_sell_vol_ratio_300"<<","<<"Inefficiency_sell_vol_ratio_allday"<<","<<"activation_300"<<","<<"activation_today"<<","<<"VWAP_earn_ratio_buy_300"<<","<<"TWAP_earn_ratio_buy_300"<<","<<"VWAP_earn_ratio_sell_300"<<","<<"TWAP_earn_ratio_sell_300"<<","<<"VWAP_earn_ratio_300"<<","<<"TWAP_earn_ratio_300"<<","<<"sum_vol_w_dp_ratio_300"<<","<<"VWAP_TWAP_minus_300"<<std::endl;
        }

        filepath4 = "/data/HFT_factor/trade/trade4/";
        filepath4 = filepath4 + data.datetime + ".csv";
        ofi4.open(filepath4,std::ios::app);
        if(!ofi4){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi4<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"max_min_CR_price_300"<<","<<"max_min_CR_price_slope_300"<<","<<"max_min_CR_price_300_900"<<","<<"max_min_CR_price_slope_300_900"<<","<<"max_min_CR_price"<<","<<"max_min_CR_price_slope"<<","<<"max_QRR_300"<<","<<"max_buy_QRR_300"<<","<<"max_sell_QRR_300"<<","<<"max_net_QRR_300"<<","<<"min_net_QRR_300"<<","<<"Emax_300_900"<<","<<"Emin_300_900"<<","<<"Emax_time_weighted_300_900"<<","<<"Emin_time_weighted_300_900"<<","<<"max_min_angle_300_900"<<","<<"max_min_angle_time_weighted_300_900"<<","<<"max_mid_angle_300_900"<<","<<"mid_min_angle_300_900"<<","<<"max_min_angle_300_allday"<<","<<"max_mid_angle_300_allday"<<","<<"mid_min_angle_300_allday"<<","<<"max_min_angle_time_weighted_300_allday"<<","<<"HHI_all_300"<<","<<"HHI_buy_300"<<std::endl;
        }

        filepath5 = "/data/HFT_factor/trade/trade5/";
        filepath5 = filepath5 + data.datetime + ".csv";
        ofi5.open(filepath5,std::ios::app);
        if(!ofi5){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi5<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"HHI_sell_300"<<","<<"HHI_dprice_300"<<","<<"HHI_dprice_up_300"<<","<<"HHI_dprice_down_300"<<","<<"price_trend_line_300"<<","<<"dprice_trend_line_300"<<","<<"vol_trend_line_300"<<","<<"net_vol_trend_line_300"<<","<<"buy_vol_trend_line_300"<<","<<"sell_vol_trend_line_300"<<","<<"F_M_QRR_300"<<","<<"abs_F_M_QRR_300"<<","<<"std_QRR_300"<<","<<"skew_QRR_300"<<","<<"F_M_buy_QRR_300"<<","<<"abs_F_M_buy_QRR_300"<<","<<"std_buy_QRR_300"<<","<<"skew_buy_QRR_300"<<","<<"F_M_sell_QRR_300"<<","<<"abs_F_M_sell_QRR_300"<<","<<"std_sell_QRR_300"<<","<<"skew_sell_QRR_300"<<","<<"F_M_price_TWAP_300"<<","<<"abs_F_M_price_TWAP_300"<<","<<"F_M_price_VWAP_300"<<std::endl;
        }

        filepath6 = "/data/HFT_factor/trade/trade6/";
        filepath6 = filepath6 + data.datetime + ".csv";
        ofi6.open(filepath6,std::ios::app);
        if(!ofi6){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi6<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"abs_F_M_price_VWAP_300"<<","<<"std_price_VWAP_300"<<","<<"std_price_TWAP_300"<<","<<"VWAP_skew_300"<<","<<"TWAP_skew_300"<<","<<"VWAP_kurtosis_300"<<","<<"TWAP_kurtosis_300"<<","<<"F_M_dprice_TWAP_300"<<","<<"F_M_abs_dprice_TWAP_300"<<","<<"abs_F_M_dprice_TWAP_300"<<","<<"abs_F_M_abs_dprice_TWAP_300"<<","<<"std_dprice_TWAP_300"<<","<<"std_abs_dprice_TWAP_300"<<","<<"skew_dprice_TWAP_300"<<","<<"skew_abs_dprice_TWAP_300"<<","<<"kurtosis_dprice_TWAP_300"<<","<<"kurtosis_abs_dprice_TWAP_300"<<","<<"F_M_dprice_VWAP_300"<<","<<"F_M_abs_dprice_VWAP_300"<<","<<"abs_F_M_dprice_VWAP_300"<<","<<"abs_F_M_abs_dprice_VWAP_300"<<","<<"std_dprice_VWAP_300"<<","<<"std_abs_dprice_VWAP_300"<<","<<"skew_dprice_VWAP_300"<<","<<"skew_abs_dprice_VWAP_300"<<std::endl;
        }

        filepath7 = "/data/HFT_factor/trade/trade7/";
        filepath7 = filepath7 + data.datetime + ".csv";
        ofi7.open(filepath7,std::ios::app);
        if(!ofi7){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi7<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"kurtosis_dprice_VWAP_300"<<","<<"kurtosis_abs_dprice_VWAP_300"<<","<<"F_M_dprice_up_TWAP_300"<<","<<"F_M_dprice_down_TWAP_300"<<","<<"abs_F_M_dprice_up_TWAP_300"<<","<<"abs_F_M_dprice_down_TWAP_300"<<","<<"std_dprice_up_TWAP_300"<<","<<"std_dprice_down_TWAP_300"<<","<<"skew_dprice_up_TWAP_300"<<","<<"skew_dprice_down_TWAP_300"<<","<<"kurtosis_dprice_up_TWAP_300"<<","<<"kurtosis_dprice_down_TWAP_300"<<","<<"F_M_dprice_up_VWAP_300"<<","<<"F_M_dprice_down_VWAP_300"<<","<<"abs_F_M_dprice_up_VWAP_300"<<","<<"abs_F_M_dprice_down_VWAP_300"<<","<<"std_dprice_up_VWAP_300"<<","<<"std_dprice_down_VWAP_300"<<","<<"skew_dprice_up_VWAP_300"<<","<<"skew_dprice_down_VWAP_300"<<","<<"kurtosis_dprice_up_VWAP_300"<<","<<"kurtosis_dprice_down_VWAP_300"<<","<<"VWAP_change_300"<<","<<"buy_move_QRR_ratio_300"<<","<<"sell_move_QRR_ratio_300"<<std::endl;
        }

        filepath8 = "/data/HFT_factor/trade/trade8/";
        filepath8 = filepath8 + data.datetime + ".csv";
        ofi8.open(filepath8,std::ios::app);
        if(!ofi8){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi8<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"move_sumQRR_ratio_300"<<","<<"move_sum_net_QRR_ratio_300"<<","<<"abs_move_sumQRR_ratio_300"<<","<<"move_stdQRR_ratio_300"<<","<<"std_price_QRR_ratio_300"<<","<<"sum_abs_dprice_sumQRR_ratio_300"<<","<<"Efficiency_price_sumQRR_ratio_300"<<","<<"Efficiency_vol_sumQRR_ratio_300"<<","<<"VWAP_change_QRR_ratio_300"<<","<<"abs_VWAP_change_QRR_ratio_300"<<","<<"VWAP_change_net_QRR_ratio_300"<<","<<"r_price_QRR_300"<<","<<"r_price_buy_QRR_300"<<","<<"r_price_sell_QRR_300"<<","<<"r_dprice_QRR_300"<<","<<"r_abs_dprice_QRR_300"<<","<<"r_dprice_buy_QRR_300"<<","<<"r_dprice_sell_QRR_300"<<","<<"r_abs_dprice_buy_QRR_300"<<","<<"r_abs_dprice_sell_QRR_300"<<","<<"D_price_second"<<","<<"D_price_300"<<","<<"D_price_up_300"<<","<<"D_price_down_300"<<","<<"D_price_allday"<<std::endl;
        }

        filepath9 = "/data/HFT_factor/trade/trade9/";
        filepath9 = filepath9 + data.datetime + ".csv";
        ofi9.open(filepath9,std::ios::app);
        if(!ofi9){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi9<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"D_price_up_allday"<<","<<"D_price_down_allday"<<","<<"D_QRR_second"<<","<<"D_buy_QRR_second"<<","<<"D_sell_QRR_second"<<","<<"D_net_QRR_second"<<","<<"D_QRR_300"<<","<<"D_buy_QRR_300"<<","<<"D_sell_QRR_300"<<","<<"D_net_QRR_300"<<","<<"D_QRR_allday"<<","<<"D_buy_QRR_allday"<<","<<"D_sell_QRR_allday"<<","<<"D_net_QRR_allday"<<","<<"period_between_now_max_300"<<","<<"period_between_now_min_300"<<","<<"period_between_now_max_allday"<<","<<"period_between_now_min_allday"<<","<<"cycle_time_300"<<","<<"cycle_time_allday"<<","<<"market_move_300_equal_weighted_factor"<<","<<"market_move_900_equal_weighted_factor"<<","<<"market_to_pre_close_equal_weighted_factor"<<","<<"market_avg_QRR_300_equal_weighted_factor"<<","<<"market_avg_QRR_equal_weighted_factor"<<std::endl;
        }

        filepath10 = "/data/HFT_factor/trade/trade10/";
        filepath10 = filepath10 + data.datetime + ".csv";
        ofi10.open(filepath10,std::ios::app);
        if(!ofi10){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi10<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"market_avg_net_QRR_300_equal_weighted_factor"<<","<<"market_avg_net_QRR_equal_weighted_factor"<<","<<"market_up_ratio_300"<<","<<"market_up_ratio_900"<<","<<"market_up_ratio"<<","<<"market_vol_in_ratio_300"<<","<<"market_vol_in_ratio"<<","<<"market_EFvol_equal_weighted_factor_300"<<","<<"market_EF_equal_weighted_factor_300"<<","<<"market_abs_EF_equal_weighted_factor_300"<<","<<"to_market_vol_ratio_300"<<","<<"to_market_buy_vol_ratio_300"<<","<<"to_market_sell_vol_ratio_300"<<","<<"to_market_amount_ratio_300"<<","<<"to_market_buy_amount_ratio_300"<<","<<"to_market_sell_amount_ratio_300"<<","<<"market_net_ratio_300"<<","<<"market_VWAP_change_300_equal_weighted_factor"<<","<<"to_market_net_amount_ratio_300"<<","<<"dprice_abs_trend_line_300"<<","<<"prominence_to_market_300"<<","<<"sum_residual_300_factor"<<","<<"move_300_without_market"<<","<<"market_EF_300"<<","<<"heavy_ratio_300"<<std::endl;
        }

        filepath11 = "/data/HFT_factor/trade/trade11/";
        filepath11 = filepath11 + data.datetime + ".csv";
        ofi11.open(filepath11,std::ios::app);
        if(!ofi11){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi11<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"heavy_net_ratio_300"<<","<<"beta_up_avg_60days"<<","<<"beta_down_avg_60days"<<","<<"beta_amount_avg_60days"<<","<<"beta_up_300"<<","<<"beta_down_300"<<","<<"market_std_TWAP_300_equal_weighted_factor"<<","<<"std_TWAP_300_without_market"<<","<<"Concavity_price_300"<<","<<"Concavity_QRR_300"<<","<<"Concavity_buy_QRR_300"<<","<<"Concavity_sell_QRR_300"<<","<<"wait_seconds"<<","<<"wait_seconds_avg_300"<<","<<"buy_wait_seconds_avg_300"<<","<<"sell_wait_seconds_avg_300"<<","<<"wait_seconds_vol_adjust_300"<<","<<"buy_wait_seconds_vol_adjust_300"<<","<<"sell_wait_seconds_vol_adjust_300"<<","<<"wait_cost_300"<<","<<"buy_wait_cost_300"<<","<<"sell_wait_cost_300"<<","<<"wait_QRR_passed_300"<<","<<"buy_wait_QRR_passed_300"<<","<<"sell_wait_QRR_passed_300"<<std::endl;
        }

        filepath12 = "/data/HFT_factor/trade/trade12/";
        filepath12 = filepath12 + data.datetime + ".csv";
        ofi12.open(filepath12,std::ios::app);
        if(!ofi12){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi12<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"avg_entropy1_300"<<","<<"F_M_entropy1_300"<<","<<"abs_F_M_entropy1_300"<<","<<"std_entropy1_300"<<","<<"skew_entropy1_300"<<","<<"avg_entropy2_300"<<","<<"F_M_entropy2_300"<<","<<"abs_F_M_entropy2_300"<<","<<"std_entropy2_300"<<","<<"skew_entropy2_300"<<","<<"Lya_TWAP_VWAP_minus_300"<<","<<"Lya_net_ratio_300"<<","<<"DDTW_price_vol_minus_300"<<","<<"DDTW_price_net_vol_minus_300"<<","<<"DDTW_price_EFVOL_minus_300"<<","<<"DDTW_price_EF_minus_300"<<","<<"DDTW_vol_net_vol_minus_300"<<","<<"DDTW_vol_EF_minus_300"<<","<<"DDTW_vol_EFVOL_minus_300"<<","<<"DDTW_net_vol_EF_minus_300"<<","<<"DDTW_net_vol_EFVOL_minus_300"<<","<<"DDTW_EF_EFVOL_minus_300"<<","<<"move_300_vol_bar_factor"<<","<<"move_900_vol_bar_factor"<<","<<"EF_vol_bar_300"<<std::endl;
        }

        filepath13 = "/data/HFT_factor/trade/trade13/";
        filepath13= filepath13 + data.datetime + ".csv";
        ofi13.open(filepath13,std::ios::app);
        if(!ofi13){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi13<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"net_time_ratio_300"<<","<<"TWAP_minus_time_vol_bar_300"<<","<<"difference_of_prices_300"<<","<<"DDTW_prices_minus_300"<<","<<"HHI_time_300"<<","<<"HHI_timeB_300"<<","<<"HHI_timeS_300"<<","<<"HHI_E_timeB_300"<<","<<"HHI_E_timeS_300"<<","<<"buy_time_E_real_ratio"<<","<<"sell_time_E_real_ratio"<<","<<"TWAP_earned_buy_time_ratio_vol_bar_300"<<","<<"TWAP_earned_sell_time_ratio_vol_bar_300"<<","<<"TWAP_earned_time_ratio_vol_bar_300"<<","<<"avg_time_vol_bar_300"<<","<<"avg_timeB_vol_bar_300"<<","<<"avg_timeS_vol_bar_300"<<","<<"avg_time_vol_bar_allday"<<","<<"avg_timeB_vol_bar_allday"<<","<<"avg_timeS_vol_bar_allday"<<","<<"EFVOL_vol_bar_300"<<","<<"EF_vol_bar_allday"<<","<<"HHI_volB_vol_bar_300"<<","<<"HHI_volS_vol_bar_300"<<","<<"HHI_dprice_vol_bar_300"<<std::endl;
        }

        filepath14 = "/data/HFT_factor/trade/trade14/";
        filepath14 = filepath14 + data.datetime + ".csv";
        ofi14.open(filepath14,std::ios::app);
        if(!ofi14){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi14<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"HHI_dprice_up_vol_bar_300"<<","<<"HHI_dprice_down_vol_bar_300"<<","<<"Inefficiency_vol_ratio_vol_bar_300"<<","<<"Inefficiency_volB_ratio_vol_bar_300"<<","<<"Inefficiency_volS_ratio_vol_bar_300"<<","<<"Inefficiency_time_ratio_vol_bar_300"<<","<<"Inefficiency_timeB_ratio_vol_bar_300"<<","<<"Inefficiency_timeS_ratio_vol_bar_300"<<","<<"Inefficiency_time_ratio_vol_bar_allday"<<","<<"Inefficiency_timeB_ratio_vol_bar_allday"<<","<<"Inefficiency_timeS_ratio_vol_bar_allday"<<","<<"activation_vol_bar_300"<<","<<"activation_vol_bar_allday"<<","<<"move_time_weighted_vol_bar_300"<<","<<"move_time_weighted_vol_bar_allday"<<","<<"activation_time_weighted_vol_bar_300"<<","<<"activation_time_weighted_vol_bar_allday"<<","<<"max_EF_300"<<","<<"min_EF_300"<<","<<"max_abs_EF_300"<<","<<"max_EFVOL_300"<<","<<"min_EFVOL_300"<<","<<"max_abs_EFVOL_300"<<","<<"period_between_now_max_EF_300"<<","<<"period_between_now_min_EF_300"<<std::endl;
        }

        filepath15 = "/data/HFT_factor/trade/trade15/";
        filepath15 = filepath15 + data.datetime + ".csv";
        ofi15.open(filepath15,std::ios::app);
        if(!ofi15){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi15<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"period_between_now_max_abs_EF_300"<<","<<"period_between_now_max_EFVOL_300"<<","<<"period_between_now_min_EFVOL_300"<<","<<"period_between_now_max_abs_EFVOL_300"<<","<<"cycle_time_EF_300"<<","<<"cycle_time_EFVOL_300"<<","<<"net_ratio_without_industry_300"<<","<<"move_without_industry_300"<<","<<"std_industry_300"<<","<<"EF_industry_300"<<","<<"total_EF_industry_300"<<","<<"beta_industry_up_300"<<","<<"beta_industry_down_300"<<std::endl;
        }

        filepath16 = "/data/HFT_factor/trade/trade16/";
        filepath16 = filepath16 + data.datetime + ".csv";
        ofi16.open(filepath16,std::ios::app);
        if(!ofi16){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi16<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"E_norm_net_ratio_300"<<","<<"VPIN_ratio_300"<<","<<"VWPIN_ratio_300"<<","<<"rectangle_above_half_a_percent_time_ratio_300"<<","<<"rectangle_below_half_a_percent_time_ratio_300"<<","<<"rectangle_half_a_percent_earned_buy_ratio_300"<<","<<"rectangle_half_a_percent_earned_sell_ratio_300"<<","<<"rectangle_half_a_percent_earned_ratio_300"<<","<<"rectangle_half_a_percent_followed_buy_ratio_300"<<","<<"rectangle_half_a_percent_followed_sell_ratio_300"<<","<<"rectangle_half_a_percent_followed_ratio_300"<<","<<"rectangle_half_a_percent_queried_buy_ratio_300"<<","<<"rectangle_half_a_percent_queried_sell_ratio_300"<<","<<"rectangle_half_a_percent_queried_ratio_300"<<","<<"location_price_300"<<","<<"location_vol_300"<<","<<"location_buy_vol_300"<<","<<"location_sell_vol_300"<<","<<"location_net_vol_300"<<","<<"move_Espread_minus_300"<<","<<"fish_300"<<","<<"sum_fish_factor_300"<<","<<"fish_vol_300"<<","<<"sum_fish_vol_factor_300"<<","<<"fish_buy_vol_300"<<std::endl;
        }

        filepath17 = "/data/HFT_factor/trade/trade17/";
        filepath17 = filepath17 + data.datetime + ".csv";
        ofi17.open(filepath17,std::ios::app);
        if(!ofi17){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi17<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"sum_fish_buy_vol_factor_300"<<","<<"fish_sell_vol_300"<<","<<"sum_fish_sell_vol_factor_300"<<","<<"fish_net_vol_300"<<","<<"sum_fish_net_vol_factor_300"<<","<<"EF_trend_line_300"<<","<<"EFVOL_trend_line_300"<<","<<"std_price_trend_line_300"<<","<<"std_QRR_trend_line_300"<<","<<"HHI_all_trend_line_300"<<","<<"HHI_buy_trend_line_300"<<","<<"HHI_sell_trend_line_300"<<","<<"HHI_dprice_trend_line_300"<<","<<"HHI_dprice_up_trend_line_300"<<","<<"HHI_dprice_down_trend_line_300"<<","<<"F_M_HHI_all_300"<<","<<"abs_F_M_HHI_all_300"<<","<<"std_HHI_all_300"<<","<<"skew_HHI_all_300"<<","<<"F_M_HHI_buy_300"<<","<<"abs_F_M_HHI_buy_300"<<","<<"std_HHI_buy_300"<<","<<"skew_HHI_buy_300"<<","<<"F_M_HHI_sell_300"<<","<<"abs_F_M_HHI_sell_300"<<std::endl;
        }

        filepath18 = "/data/HFT_factor/trade/trade18/";
        filepath18 = filepath18 + data.datetime + ".csv";
        ofi18.open(filepath18,std::ios::app);
        if(!ofi18){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi18<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"std_HHI_sell_300"<<","<<"skew_HHI_sell_300"<<","<<"F_M_HHI_dprice_300"<<","<<"abs_F_M_HHI_dprice_300"<<","<<"std_HHI_dprice_300"<<","<<"skew_HHI_dprice_300"<<","<<"F_M_HHI_dprice_up_300"<<","<<"abs_F_M_HHI_dprice_up_300"<<","<<"std_HHI_dprice_up_300"<<","<<"skew_HHI_dprice_up_300"<<","<<"F_M_HHI_dprice_down_300"<<","<<"abs_F_M_HHI_dprice_down_300"<<","<<"std_HHI_dprice_down_300"<<","<<"skew_HHI_dprice_down_300"<<","<<"F_M_net_ratio_300"<<","<<"abs_F_M_net_ratio_300"<<","<<"std_net_ratio_300"<<","<<"skew_net_ratio_300"<<","<<"F_M_EF_300"<<","<<"abs_F_M_EF_300"<<","<<"std_EF_300"<<","<<"skew_EF_300"<<","<<"F_M_buy_move_QRR_ratio_300"<<","<<"abs_F_M_buy_move_QRR_ratio_300"<<","<<"std_buy_move_QRR_ratio_300"<<std::endl;
        }

        filepath19 = "/data/HFT_factor/trade/trade19/";
        filepath19 = filepath19 + data.datetime + ".csv";
        ofi19.open(filepath19,std::ios::app);
        if(!ofi19){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi19<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"skew_buy_move_QRR_ratio_300"<<","<<"F_M_sell_move_QRR_ratio_300"<<","<<"abs_F_M_sell_move_QRR_ratio_300"<<","<<"std_sell_move_QRR_ratio_300"<<","<<"skew_sell_move_QRR_ratio_300"<<","<<"F_M_move_QRR_ratio_300"<<","<<"abs_F_M_move_QRR_ratio_300"<<","<<"std_move_QRR_ratio_300"<<","<<"skew_move_QRR_ratio_300"<<","<<"F_M_move_net_QRR_ratio_300"<<","<<"abs_F_M_move_net_QRR_ratio_300"<<","<<"std_move_net_QRR_ratio_300"<<","<<"skew_move_net_QRR_ratio_300"<<","<<"F_M_inefficiency_vol_300"<<","<<"abs_F_M_inefficiency_vol_300"<<","<<"std_inefficiency_vol_300"<<","<<"skew_inefficiency_vol_300"<<","<<"F_M_inefficiency_buy_vol_300"<<","<<"abs_F_M_inefficiency_buy_vol_300"<<","<<"std_inefficiency_buy_vol_300"<<","<<"skew_inefficiency_buy_vol_300"<<","<<"F_M_inefficiency_sell_vol_300"<<","<<"abs_F_M_inefficiency_sell_vol_300"<<","<<"std_inefficiency_sell_vol_300"<<","<<"skew_inefficiency_sell_vol_300"<<std::endl;
        }

        filepath20 = "/data/HFT_factor/trade/trade20/";
        filepath20 = filepath20 + data.datetime + ".csv";
        ofi20.open(filepath20,std::ios::app);
        if(!ofi20){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi20<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"r_price_QRR_60_300"<<","<<"r_QRR_price_60_300"<<","<<"r_price_self_60_300"<<","<<"r_QRR_self_60_300"<<","<<"r_buy_QRR_self_60_300"<<","<<"r_sell_QRR_self_60_300"<<","<<"r_buy_sell_60_300"<<","<<"r_sell_buy_60_300"<<","<<"r_buy_total_60_300"<<","<<"r_sell_total_60_300"<<","<<"r_price_EF_300"<<","<<"r_price_EFVOL_300"<<","<<"r_price_buy_QRR_60_300"<<","<<"r_price_sell_QRR_60_300"<<","<<"r_buy_QRR_price_60_300"<<","<<"r_sell_QRR_price_60_300"<<","<<"Dim_price_300"<<","<<"Dim_price_up_300"<<","<<"Dim_price_down_300"<<","<<"Dim_QRR_300"<<","<<"Dim_buy_QRR_300"<<","<<"Dim_sell_QRR_300"<<","<<"Dim_net_QRR_300"<<","<<"Lya_std_price_300"<<","<<"Lya_std_dprice_300"<<std::endl;
        }

        filepath21 = "/data/HFT_factor/trade/trade21/";
        filepath21 = filepath21 + data.datetime + ".csv";
        ofi21.open(filepath21,std::ios::app);
        if(!ofi21){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi21<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"difference_of_net_ratios_300"<<","<<"DDTW_net_ratios_minus_300"<<","<<"difference_of_EFs_300"<<","<<"DDTW_EFs_minus_300"<<","<<"F_M_price_vol_bar_300"<<","<<"abs_F_M_price_vol_bar_300"<<","<<"std_price_vol_bar_300"<<","<<"skew_price_vol_bar_300"<<","<<"F_M_dprice_vol_bar_300"<<","<<"abs_F_M_dprice_vol_bar_300"<<","<<"std_dprice_vol_bar_300"<<","<<"skew_dprice_vol_bar_300"<<","<<"F_M_abs_dprice_vol_bar_300"<<","<<"abs_F_M_abs_dprice_vol_bar_300"<<","<<"std_abs_dprice_vol_bar_300"<<","<<"skew_abs_dprice_vol_bar_300"<<","<<"F_M_time_vol_bar_300"<<","<<"abs_F_M_time_vol_bar_300"<<","<<"std_time_vol_bar_300"<<","<<"skew_time_vol_bar_300"<<","<<"F_M_timeB_vol_bar_300"<<","<<"abs_F_M_timeB_vol_bar_300"<<","<<"std_timeB_vol_bar_300"<<","<<"skew_timeB_vol_bar_300"<<","<<"F_M_timeS_vol_bar_300"<<std::endl;
        }

        filepath22 = "/data/HFT_factor/trade/trade22/";
        filepath22 = filepath22 + data.datetime + ".csv";
        ofi22.open(filepath22,std::ios::app);
        if(!ofi22){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi22<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"abs_F_M_timeS_vol_bar_300"<<","<<"std_timeS_vol_bar_300"<<","<<"skew_timeS_vol_bar_300"<<","<<"time_ratio"<<","<<"difference_of_EFVOLs_300"<<","<<"DDTW_EFVOLs_minus_300"<<","<<"D_price_vol_bar_300"<<","<<"D_price_up_vol_bar_300"<<","<<"D_price_down_vol_bar_300"<<","<<"D_price_vol_bar_allday"<<","<<"D_price_up_vol_bar_allday"<<","<<"D_price_down_vol_bar_allday"<<","<<"D_time_vol_bar_300"<<","<<"D_timeB_vol_bar_300"<<","<<"D_timeS_vol_bar_300"<<","<<"D_time_vol_bar_allday"<<","<<"D_timeB_vol_bar_allday"<<","<<"D_timeS_vol_bar_allday"<<","<<"time_to_noon"<<","<<"time_to_point"<<","<<"code_sign"<<","<<"avg_real_QRR_300"<<","<<"avg_real_QRR_allday"<<","<<"F_M_real_QRR_300"<<","<<"abs_F_M_real_QRR_300"<<std::endl;    
        }

        filepath23 = "/data/HFT_factor/trade/trade23/";
        filepath23 = filepath23 + data.datetime + ".csv";
        ofi23.open(filepath23,std::ios::app);
        if(!ofi23){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi23<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"std_real_QRR_300"<<","<<"skew_real_QRR_300"<<","<<"avg_real_net_QRR_300"<<","<<"avg_real_net_QRR_allday"<<","<<"F_M_real_buy_QRR_300"<<","<<"abs_F_M_real_buy_QRR_300"<<","<<"std_real_buy_QRR_300"<<","<<"skew_real_buy_QRR_300"<<","<<"F_M_real_sell_QRR_300"<<","<<"abs_F_M_real_sell_QRR_300"<<","<<"std_real_sell_QRR_300"<<","<<"skew_real_sell_QRR_300"<<","<<"difference_of_real_QRR_300"<<","<<"difference_of_real_net_QRR_300"<<","<<"D_real_QRR_300"<<","<<"D_real_QRR_allday"<<","<<"D_real_buy_QRR_300"<<","<<"D_real_buy_QRR_allday"<<","<<"D_real_sell_QRR_300"<<","<<"D_real_sell_QRR_allday"<<","<<"D_real_net_QRR_300"<<","<<"D_real_net_QRR_allday"<<","<<"Dim_real_QRR_300"<<","<<"Dim_real_buy_QRR_300"<<","<<"Dim_real_sell_QRR_300"<<std::endl;
        }

        filepath24 = "/data/HFT_factor/trade/trade24/";
        filepath24 = filepath24 + data.datetime + ".csv";
        ofi24.open(filepath24,std::ios::app);
        if(!ofi24){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi24<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"Dim_real_net_QRR_300"<<","<<"angle_state_EF_EFVOL_300"<<","<<"angle_state_buy_sell_move_ratio_300"<<","<<"angle_state_buy_sell_HHI_300"<<","<<"angle_state_up_down_HHI_300"<<","<<"angle_state_buy_sell_inefficiency_300"<<","<<"angle_state_move_300_900_300"<<","<<"angle_state_buy_sell_QRR_300"<<","<<"EFVOL_price_bar_300"<<","<<"EF_price_bar_300"<<","<<"net_time_ratio_price_bar_300"<<","<<"avg_QRR_price_bar_300"<<","<<"F_M_QRR_price_bar_300"<<","<<"abs_F_M_QRR_price_bar_300"<<","<<"std_QRR_price_bar_300"<<","<<"skew_QRR_price_bar_300"<<","<<"F_M_QRRB_price_bar_300"<<","<<"abs_F_M_QRRB_price_bar_300"<<","<<"std_QRRB_price_bar_300"<<","<<"skew_QRRB_price_bar_300"<<","<<"F_M_QRRS_price_bar_300"<<","<<"abs_F_M_QRRS_price_bar_300"<<","<<"std_QRRS_price_bar_300"<<","<<"skew_QRRS_price_bar_300"<<","<<"avg_time_price_bar_300"<<std::endl;
        }

        filepath25 = "/data/HFT_factor/trade/trade25/";
        filepath25 = filepath25 + data.datetime + ".csv";
        ofi25.open(filepath25,std::ios::app);
        if(!ofi25){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi25<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"F_M_time_price_bar_300"<<","<<"abs_F_M_time_price_bar_300"<<","<<"std_time_price_bar_300"<<","<<"skew_time_price_bar_300"<<","<<"F_M_timeB_price_bar_300"<<","<<"abs_F_M_timeB_price_bar_300"<<","<<"std_timeB_price_bar_300"<<","<<"skew_timeB_price_bar_300"<<","<<"F_M_timeS_price_bar_300"<<","<<"abs_F_M_timeS_price_bar_300"<<","<<"std_timeS_price_bar_300"<<","<<"skew_timeS_price_bar_300"<<","<<"HHI_vol_price_bar_300"<<","<<"HHI_volB_price_bar_300"<<","<<"HHI_volS_price_bar_300"<<","<<"HHI_time_price_bar_300"<<","<<"HHI_timeB_price_bar_300"<<","<<"HHI_timeS_price_bar_300"<<","<<"entropy_vol_300_factor"<<","<<"entropy_volB_300_factor"<<","<<"entropy_volS_300_factor"<<","<<"entropy_dprice_300_factor"<<","<<"entropy_dprice_UP_300_factor"<<","<<"entropy_dprice_DOWN_300_factor"<<","<<"entropy_dprice_vol_300_factor"<<std::endl;
        }

        filepath26 = "/data/HFT_factor/trade/trade26/";
        filepath26 = filepath26 + data.datetime + ".csv";
        ofi26.open(filepath26,std::ios::app);
        if(!ofi26){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi26<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"entropy_dprice_UP_volB_300_factor"<<","<<"entropy_dprice_DOWN_volS_300_factor"<<","<<"entropy_time_300_vol_bar_factor"<<","<<"entropy_timeB_300_vol_bar_factor"<<","<<"entropy_timeS_300_vol_bar_factor"<<","<<"entropy_time_300_price_bar_factor"<<","<<"entropy_timeB_300_price_bar_factor"<<","<<"entropy_timeS_300_price_bar_factor"<<","<<"entropy_time_300_vol_price_bar_factor"<<","<<"entropy_timeB_300_vol_price_bar_factor"<<","<<"entropy_timeS_300_vol_price_bar_factor"<<","<<"fisher_score_QRR_300"<<","<<"fisher_score_move_300"<<","<<"fisher_score_EF_300"<<","<<"fisher_score_EFVOL_300"<<","<<"fisher_score_Inefficiency_vol_ratio_300"<<","<<"fisher_score_Inefficiency_volB_ratio_300"<<","<<"fisher_score_Inefficiency_volS_ratio_300"<<std::endl;
        }

        filepath27 = "/data/HFT_factor/tick/tick1/";
        filepath27 = filepath27 + data.datetime + ".csv";
        ofi27.open(filepath27,std::ios::app);
        if(!ofi27){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi27<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"spread"<<","<<"HHI_bid_vol"<<","<<"HHI_ask_vol"<<","<<"std_bid_price"<<","<<"std_ask_price"<<","<<"skew_bid_price"<<","<<"skew_ask_price"<<","<<"real_mid_minus"<<","<<"span_odds_multiple"<<","<<"span_odds_disivise"<<","<<"ask_bid_ratio_percent1"<<","<<"real_spread"<<","<<"percent1_resist_buy_vol_ratio"<<","<<"percent1_support_sell_vol_ratio"<<","<<"spread_avg_300"<<","<<"HHI_bid_vol_avg_300"<<","<<"HHI_ask_vol_avg_300"<<","<<"std_bid_price_avg_300"<<","<<"std_ask_price_avg_300"<<","<<"skew_bid_price_avg_300"<<","<<"skew_ask_price_avg_300"<<","<<"real_mid_minus_avg_300"<<","<<"span_odds_multiple_avg_300"<<","<<"span_odds_disivise_avg_300"<<","<<"ask_bid_ratio_percent1_avg_300"<<std::endl;
        }

        filepath28 = "/data/HFT_factor/tick/tick2/";
        filepath28 = filepath28 + data.datetime + ".csv";
        ofi28.open(filepath28,std::ios::app);
        if(!ofi28){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi28<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"real_spread_avg_300"<<","<<"percent1_resist_buy_vol_ratio_avg_300"<<","<<"percent1_support_sell_vol_ratio_avg_300"<<","<<"spread_weighted_avg_300"<<","<<"HHI_bid_vol_weighted_avg_300"<<","<<"HHI_ask_vol_weighted_avg_300"<<","<<"std_bid_price_weighted_avg_300"<<","<<"std_ask_price_weighted_avg_300"<<","<<"skew_bid_price_weighted_avg_300"<<","<<"skew_ask_price_weighted_avg_300"<<","<<"real_mid_minus_weighted_avg_300"<<","<<"span_odds_multiple_weighted_avg_300"<<","<<"span_odds_disivise_weighted_avg_300"<<","<<"ask_bid_ratio_percent1_weighted_avg_300"<<","<<"real_spread_weighted_avg_300"<<","<<"percent1_resist_buy_vol_ratio_weighted_avg_300"<<","<<"percent1_support_sell_vol_ratio_weighted_avg_300"<<","<<"F_M_HHI_bid_vol_300"<<","<<"abs_F_M_HHI_bid_vol_300"<<","<<"std_HHI_bid_vol_300"<<","<<"skew_HHI_bid_vol_300"<<","<<"F_M_HHI_ask_vol_300"<<","<<"abs_F_M_HHI_ask_vol_300"<<","<<"std_HHI_ask_vol_300"<<","<<"skew_HHI_ask_vol_300"<<std::endl;
        }

        filepath29 = "/data/HFT_factor/tick/tick3/";
        filepath29 = filepath29 + data.datetime + ".csv";
        ofi29.open(filepath29,std::ios::app);
        if(!ofi29){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi29<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"F_M_real_mid_minus_300"<<","<<"abs_F_M_real_mid_minus_300"<<","<<"std_real_mid_minus_300"<<","<<"skew_real_mid_minus_300"<<","<<"F_M_span_odds_multiple_300"<<","<<"abs_F_M_span_odds_multiple_300"<<","<<"std_span_odds_multiple_300"<<","<<"skew_span_odds_multiple_300"<<","<<"F_M_span_odds_disivise_300"<<","<<"abs_F_M_span_odds_disivise_300"<<","<<"std_span_odds_disivise_300"<<","<<"skew_span_odds_disivise_300"<<","<<"F_M_ask_bid_ratio_percent1_300"<<","<<"abs_F_M_ask_bid_ratio_percent1_300"<<","<<"std_ask_bid_ratio_percent1_300"<<","<<"skew_ask_bid_ratio_percent1_300"<<","<<"F_M_real_spread_300"<<","<<"abs_F_M_real_spread_300"<<","<<"std_real_spread_300"<<","<<"skew_real_spread_300"<<","<<"F_M_spread_300"<<","<<"abs_F_M_spread_300"<<","<<"std_spread_300"<<","<<"skew_spread_300"<<","<<"ask_pressure_price_ratio"<<std::endl;
        }

        filepath30 = "/data/HFT_factor/tick/tick4/";
        filepath30 = filepath30 + data.datetime + ".csv";
        ofi30.open(filepath30,std::ios::app);
        if(!ofi30){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi30<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"ask_price_avg_std_ratio"<<","<<"bid_price_avg_std_ratio"<<","<<"ask_pressure_price_ratio_avg_300"<<","<<"ask_price_avg_std_ratio_avg_300"<<","<<"bid_price_avg_std_ratio_avg_300"<<","<<"ask_slope_percent1"<<","<<"bid_slope_percent1"<<","<<"ask_slope_percent1_avg_300"<<","<<"bid_slope_percent1_avg_300"<<","<<"ask_max_to_total_vol_ratio"<<","<<"bid_max_to_total_vol_ratio"<<","<<"ask_bid_max_vol_ratio"<<","<<"ask_max_to_total_vol_ratio_avg_300"<<","<<"bid_max_to_total_vol_ratio_avg_300"<<","<<"ask_bid_max_vol_ratio_avg_300"<<","<<"std_ask_dprice"<<","<<"std_bid_dprice"<<","<<"skew_ask_dprice"<<","<<"skew_bid_dprice"<<","<<"std_ask_dprice_avg_300"<<","<<"std_bid_dprice_avg_300"<<","<<"skew_ask_dprice_avg_300"<<","<<"skew_bid_dprice_avg_300"<<","<<"F_M_std_bid_price_300"<<","<<"abs_F_M_std_bid_price_300"<<std::endl;
        }

        filepath31 = "/data/HFT_factor/tick/tick5/";
        filepath31 = filepath31 + data.datetime + ".csv";
        ofi31.open(filepath31,std::ios::app);
        if(!ofi31){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi31<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"std_std_bid_price_300"<<","<<"skew_std_bid_price_300"<<","<<"F_M_std_ask_price_300"<<","<<"abs_F_M_std_ask_price_300"<<","<<"std_std_ask_price_300"<<","<<"skew_std_ask_price_300"<<","<<"F_M_skew_bid_price_300"<<","<<"abs_F_M_skew_bid_price_300"<<","<<"std_skew_bid_price_300"<<","<<"skew_skew_bid_price_300"<<","<<"F_M_skew_ask_price_300"<<","<<"abs_F_M_skew_ask_price_300"<<","<<"std_skew_ask_price_300"<<","<<"skew_skew_ask_price_300"<<","<<"F_M_std_bid_dprice_300"<<","<<"abs_F_M_std_bid_dprice_300"<<","<<"std_std_bid_dprice_300"<<","<<"skew_std_bid_dprice_300"<<","<<"F_M_std_ask_dprice_300"<<","<<"abs_F_M_std_ask_dprice_300"<<","<<"std_std_ask_dprice_300"<<","<<"skew_std_ask_dprice_300"<<","<<"F_M_skew_bid_dprice_300"<<","<<"abs_F_M_skew_bid_dprice_300"<<","<<"std_skew_bid_dprice_300"<<std::endl;
        }

        filepath32 = "/data/HFT_factor/tick/tick6/";
        filepath32 = filepath32 + data.datetime + ".csv";
        ofi32.open(filepath32,std::ios::app);
        if(!ofi32){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi32<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"skew_skew_bid_dprice_300"<<","<<"F_M_skew_ask_dprice_300"<<","<<"abs_F_M_skew_ask_dprice_300"<<","<<"std_skew_ask_dprice_300"<<","<<"skew_skew_ask_dprice_300"<<","<<"F_M_ask_bid_max_vol_ratio_300"<<","<<"abs_F_M_ask_bid_max_vol_ratio_300"<<","<<"std_ask_bid_max_vol_ratio_300"<<","<<"skew_ask_bid_max_vol_ratio_300"<<","<<"std_spread_avg_300"<<","<<"F_M_std_spread_300"<<","<<"abs_F_M_std_spread_300"<<","<<"std_std_spread_300"<<","<<"skew_std_spread_300"<<","<<"F_M_ask_pressure_price_ratio_300"<<","<<"abs_F_M_ask_pressure_price_ratio_300"<<","<<"std_ask_pressure_price_ratio_300"<<","<<"skew_ask_pressure_price_ratio_300"<<","<<"r_tick_price_std_spread_300"<<","<<"r_tick_price_real_spread_300"<<","<<"r_tick_dprice_ask_pressure_price_ratio_300"<<","<<"r_tick_dprice_real_spread_300"<<","<<"r_tick_price_ask_bid_ratio_precent1_300"<<","<<"r_tick_price_std_bid_price_300"<<","<<"r_tick_price_std_ask_price_300"<<std::endl;
        } 

        filepath33 = "/data/HFT_factor/tick/tick7/";
        filepath33 = filepath33 + data.datetime + ".csv";
        ofi33.open(filepath33,std::ios::app);
        if(!ofi33){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi33<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"r_tick_dprice_ask_bid_ratio_precent1_300"<<","<<"r_tick_dprice_std_bid_price_300"<<","<<"r_tick_dprice_std_ask_price_300"<<","<<"r_tick_abs_dprice_ask_bid_ratio_precent1_300"<<","<<"r_tick_abs_dprice_std_bid_price_300"<<","<<"r_tick_abs_dprice_std_ask_price_300"<<","<<"r_tick_abs_dprice_skew_bid_price_300"<<","<<"r_tick_abs_dprice_skew_ask_price_300"<<","<<"r_tick_abs_dprice_std_bid_dprice_300"<<","<<"r_tick_abs_dprice_std_ask_dprice_300"<<","<<"r_tick_abs_dprice_ask_bid_max_vol_ratio_300"<<","<<"r_tick_abs_dprice_std_spread_300"<<std::endl;
        } 

        filepath34 = "/data/HFT_factor/order/order1/";
        filepath34 = filepath34 + data.datetime + ".csv";
        ofi34.open(filepath34,std::ios::app);
        if(!ofi34){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi34<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"trade_order_vol_ratio_300"<<","<<"trade_order_buy_vol_ratio_300"<<","<<"trade_order_sell_vol_ratio_300"<<","<<"net_ratio_order_300"<<","<<"order_trade_VWAP_ratio_300"<<","<<"order_trade_buy_VWAP_ratio_300"<<","<<"order_trade_sell_VWAP_ratio_300"<<","<<"order_VWAP_change_300"<<","<<"order_VWAP_buy_change_300"<<","<<"order_VWAP_sell_change_300"<<","<<"order_spread_300"<<","<<"trade_order_vol_ratio_300_avg"<<","<<"trade_order_buy_vol_ratio_300_avg"<<","<<"trade_order_sell_vol_ratio_300_avg"<<","<<"order_spread_300_avg"<<","<<"cancel_ratio_300"<<","<<"cancel_buy_ratio_300"<<","<<"cancel_sell_ratio_300"<<","<<"invisible_net_ratio_300"<<","<<"cancel_ratio_300_avg"<<","<<"cancel_buy_ratio_300_avg"<<","<<"cancel_sell_ratio_300_avg"<<","<<"anxious_buy_ratio_300"<<","<<"anxious_sell_ratio_300"<<","<<"anxious_ratio_300"<<std::endl;
        }

        filepath35 = "/data/HFT_factor/order/order2/";
        filepath35 = filepath35 + data.datetime + ".csv";
        ofi35.open(filepath35,std::ios::app);
        if(!ofi35){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi35<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"anxious_net_ratio_300"<<","<<"willing_buy_ratio_300"<<","<<"willing_sell_ratio_300"<<","<<"willing_ratio_300"<<","<<"willing_net_ratio_300"<<","<<"iceberg_net_ratio_300"<<","<<"abs_F_M_order_VWAP_300"<<","<<"abs_F_M_order_buy_VWAP_300"<<","<<"abs_F_M_order_sell_VWAP_300"<<","<<"F_M_order_VWAP_300"<<","<<"F_M_order_buy_VWAP_300"<<","<<"F_M_order_sell_VWAP_300"<<","<<"std_order_VWAP_300"<<","<<"std_order_buy_VWAP_300"<<","<<"std_order_sell_VWAP_300"<<","<<"skew_order_VWAP_300"<<","<<"skew_order_buy_VWAP_300"<<","<<"skew_order_sell_VWAP_300"<<","<<"abs_F_M_order_QRR_300"<<","<<"abs_F_M_order_buy_QRR_300"<<","<<"abs_F_M_order_sell_QRR_300"<<","<<"F_M_order_QRR_300"<<","<<"F_M_order_buy_QRR_300"<<","<<"F_M_order_sell_QRR_300"<<","<<"std_order_QRR_300"<<std::endl;
        }

        filepath36 = "/data/HFT_factor/order/order3/";
        filepath36 = filepath36 + data.datetime + ".csv";
        ofi36.open(filepath36,std::ios::app);
        if(!ofi36){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi36<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"std_order_buy_QRR_300"<<","<<"std_order_sell_QRR_300"<<","<<"skew_order_QRR_300"<<","<<"skew_order_buy_QRR_300"<<","<<"skew_order_sell_QRR_300"<<","<<"abs_F_M_trade_order_vol_ratio_300"<<","<<"abs_F_M_trade_order_buy_vol_ratio_300"<<","<<"abs_F_M_trade_order_sell_vol_ratio_300"<<","<<"abs_F_M_order_spread_300"<<","<<"F_M_trade_order_vol_ratio_300"<<","<<"F_M_trade_order_buy_vol_ratio_300"<<","<<"F_M_trade_order_sell_vol_ratio_300"<<","<<"F_M_order_spread_300"<<","<<"std_trade_order_vol_ratio_300"<<","<<"std_trade_order_buy_vol_ratio_300"<<","<<"std_trade_order_sell_vol_ratio_300"<<","<<"std_order_spread_300"<<","<<"skew_trade_order_vol_ratio_300"<<","<<"skew_trade_order_buy_vol_ratio_300"<<","<<"skew_trade_order_sell_vol_ratio_300"<<","<<"skew_order_spread_300"<<","<<"abs_F_M_cancel_ratio_300"<<","<<"abs_F_M_cancel_buy_ratio_300"<<","<<"abs_F_M_cancel_sell_ratio_300"<<","<<"F_M_cancel_ratio_300"<<std::endl;
        }

        filepath37 = "/data/HFT_factor/order/order4/";
        filepath37 = filepath37 + data.datetime + ".csv";
        ofi37.open(filepath37,std::ios::app);
        if(!ofi37){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi37<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"F_M_cancel_buy_ratio_300"<<","<<"F_M_cancel_sell_ratio_300"<<","<<"std_cancel_ratio_300"<<","<<"std_cancel_buy_ratio_300"<<","<<"std_cancel_sell_ratio_300"<<","<<"skew_cancel_ratio_300"<<","<<"skew_cancel_buy_ratio_300"<<","<<"skew_cancel_sell_ratio_300"<<","<<"rectangle_half_a_percent_earned_order_buy_ratio_300"<<","<<"rectangle_half_a_percent_earned_order_sell_ratio_300"<<","<<"rectangle_half_a_percent_earned_order_ratio_300"<<","<<"rectangle_half_a_percent_earned_trade_order_buy_ratio_300"<<","<<"rectangle_half_a_percent_earned_trade_order_sell_ratio_300"<<","<<"rectangle_half_a_percent_earned_trade_order_ratio_300"<<","<<"rectangle_half_a_percent_followed_order_buy_ratio_300"<<","<<"rectangle_half_a_percent_followed_order_sell_ratio_300"<<","<<"rectangle_half_a_percent_followed_order_ratio_300"<<","<<"rectangle_half_a_percent_followed_trade_order_buy_ratio_300"<<","<<"rectangle_half_a_percent_followed_trade_order_sell_ratio_300"<<","<<"rectangle_half_a_percent_followed_trade_order_ratio_300"<<","<<"rectangle_half_a_percent_queried_order_buy_ratio_300"<<","<<"rectangle_half_a_percent_queried_order_sell_ratio_300"<<","<<"rectangle_half_a_percent_queried_order_ratio_300"<<","<<"rectangle_half_a_percent_queried_trade_order_buy_ratio_300"<<","<<"rectangle_half_a_percent_queried_trade_order_sell_ratio_300"<<std::endl;
        }

        filepath38 = "/data/HFT_factor/order/order5/";
        filepath38 = filepath38 + data.datetime + ".csv";
        ofi38.open(filepath38,std::ios::app);
        if(!ofi38){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi38<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"rectangle_half_a_percent_queried_trade_order_ratio_300"<<","<<"to_market_order_num_ratio_300"<<","<<"to_market_order_buy_num_ratio_300"<<","<<"to_market_order_sell_num_ratio_300"<<","<<"market_net_num_ratio_300"<<","<<"market_net_ratio_300_equal_weighted_factor"<<","<<"market_order_spread_300_equal_weighted_factor"<<","<<"market_trade_order_vol_ratio_300_equal_weighted_factor"<<","<<"market_trade_order_buy_vol_ratio_300_equal_weighted_factor"<<","<<"market_trade_order_sell_vol_ratio_300_equal_weighted_factor"<<","<<"market_cancel_ratio_300_equal_weighted_factor"<<","<<"market_cancel_buy_ratio_300_equal_weighted_factor"<<","<<"market_cancel_sell_ratio_300_equal_weighted_factor"<<","<<"stra_num_ratio_300"<<","<<"buy_stra_num_ratio_300"<<","<<"sell_stra_num_ratio_300"<<","<<"net_stra_num_ratio_300"<<","<<"stra_qty_ratio_300"<<","<<"buy_stra_qty_ratio_300"<<","<<"sell_stra_qty_ratio_300"<<","<<"net_stra_qty_ratio_300"<<","<<"stra_order_VWAP_ratio_300"<<","<<"stra_order_buy_VWAP_ratio_300"<<","<<"stra_order_sell_VWAP_ratio_300"<<","<<"stra_num_ratio_300_avg"<<std::endl;
        }

        filepath39 = "/data/HFT_factor/order/order6/";
        filepath39 = filepath39 + data.datetime + ".csv";
        ofi39.open(filepath39,std::ios::app);
        if(!ofi39){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi39<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"buy_stra_num_ratio_300_avg"<<","<<"sell_stra_num_ratio_300_avg"<<","<<"net_stra_num_ratio_300_avg"<<","<<"stra_qty_ratio_300_avg"<<","<<"buy_stra_qty_ratio_300_avg"<<","<<"sell_stra_qty_ratio_300_avg"<<","<<"net_stra_qty_ratio_300_avg"<<","<<"abs_F_M_stra_num_ratio_300"<<","<<"abs_F_M_buy_stra_num_ratio_300"<<","<<"abs_F_M_sell_stra_num_ratio_300"<<","<<"F_M_stra_num_ratio_300"<<","<<"F_M_buy_stra_num_ratio_300"<<","<<"F_M_sell_stra_num_ratio_300"<<","<<"std_stra_num_ratio_300"<<","<<"std_buy_stra_num_ratio_300"<<","<<"std_sell_stra_num_ratio_300"<<","<<"skew_stra_num_ratio_300"<<","<<"skew_buy_stra_num_ratio_300"<<","<<"skew_sell_stra_num_ratio_300"<<","<<"abs_F_M_stra_qty_ratio_300"<<","<<"abs_F_M_buy_stra_qty_ratio_300"<<","<<"abs_F_M_sell_stra_qty_ratio_300"<<","<<"F_M_stra_qty_ratio_300"<<","<<"F_M_buy_stra_qty_ratio_300"<<","<<"F_M_sell_stra_qty_ratio_300"<<std::endl;
        } 

        filepath40 = "/data/HFT_factor/order/order7/";
        filepath40 = filepath40 + data.datetime + ".csv";
        ofi40.open(filepath40,std::ios::app);
        if(!ofi40){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi40<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"std_stra_qty_ratio_300"<<","<<"std_buy_stra_qty_ratio_300"<<","<<"std_sell_stra_qty_ratio_300"<<","<<"skew_stra_qty_ratio_300"<<","<<"skew_buy_stra_qty_ratio_300"<<","<<"skew_sell_stra_qty_ratio_300"<<","<<"cancel_real_ratio_300"<<","<<"cancel_buy_real_ratio_300"<<","<<"cancel_sell_real_ratio_300"<<","<<"invisible_net_real_ratio_300"<<","<<"cancel_unreal_ratio_300"<<","<<"cancel_buy_unreal_ratio_300"<<","<<"cancel_sell_unreal_ratio_300"<<","<<"invisible_net_unreal_ratio_300"<<","<<"invisible_net_unconscious_ratio_300"<<","<<"r_price_trade_order_vol_ratio_300"<<","<<"r_dprice_trade_order_vol_ratio_300"<<","<<"r_abs_dprice_trade_order_vol_ratio_300"<<","<<"r_price_trade_order_buy_vol_ratio_300"<<","<<"r_dprice_trade_order_buy_vol_ratio_300"<<","<<"r_abs_dprice_trade_order_buy_vol_ratio_300"<<","<<"r_price_trade_order_sell_vol_ratio_300"<<","<<"r_dprice_trade_order_sell_vol_ratio_300"<<","<<"r_abs_dprice_trade_order_sell_vol_ratio_300"<<","<<"Support10_fresh_ratio_300"<<std::endl;
        }

        filepath41 = "/data/HFT_factor/order/order8/";
        filepath41 = filepath41 + data.datetime + ".csv";
        ofi41.open(filepath41,std::ios::app);
        if(!ofi41){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi41<<"code"<<","<<"trade_date"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"Resist10_fresh_ratio_300"<<","<<"Percent1SupportVol_fresh_ratio_300"<<","<<"Percent1ResistVol_fresh_ratio_300"<<","<<"buy_order_precent1_ratio_300"<<","<<"sell_order_precent1_ratio_300"<<","<<"order_precent1_ratio_300"<<","<<"net_ratio_precent1_300"<<","<<"net_ratio_order_without_industry_300"<<","<<"order_spread_without_industry_300"<<","<<"trade_order_vol_ratio_without_industry_300"<<","<<"cancel_ratio_without_industry_300"<<","<<"angle_state_cancel_buy_sell_ratio_300"<<","<<"angle_state_trade_order_buy_sell_vol_ratio_300"<<std::endl;
        }

        //OBJ
        filepath42 = "/data/OBJ/";
        filepath42 = filepath42 + data.datetime + ".csv";
        ofi42.open(filepath42,std::ios::app);
        if(!ofi42){
            std::cout<<"write file error!!"<<std::endl;
        }else{
            ofi42<<"code"<<","<<"TimeStamp"<<","<<"mTime"<<","<<"OBJ_5min"<<","<<"OBJ_15min"<<","<<"OBJ_30min"<<","<<"OBJ_60min"<<","<<"OBJ_5min_timestamp"<<","<<"OBJ_15min_timestamp"<<","<<"OBJ_30min_timestamp"<<","<<"OBJ_60min_timestamp"<<","<<"OBJ_5min_mtime"<<","<<"OBJ_15min_mtime"<<","<<"OBJ_30min_mtime"<<","<<"OBJ_60min_mtime"<<std::endl;
        }
    }           
}
    


void StrategySample::handle_data_tick(const Tick& tick){

 
    BJTime = tick.datetime / 1000;
    int trade_date = std::stoi(tradeDate);    
    mTime = tick.datetime % 1000;
    int code = tick.symbol; 
    
    if(StockIdMap.count(code) == 0)
    {
        return;
    }
    
    if(BJTime < 93000)
        return;
    
    if(BJTime > 113000 && BJTime < 130000)
        return;
    
    if(BJTime >= 150000)
        return;
    
    nPrice = tick.price;
    
    if(nPrice <= 10000)
        return;
    
    if(tick.asks[0].Price <= 0 && tick.bids[0].Price <= 0)
    {
        return;
    }
    
    StockId = StockIdMap[code];
            
    TimeStamp = ComputeIntTimeDiff(93000, BJTime);

    if(BidAskSnapDataCbuff[StockId]->size() > 0)
    {
        BidAskSnapData& TempBidAskSnapData = BidAskSnapDataCbuff[StockId]->get(0);
        if (TimeStamp == TempBidAskSnapData.TimeStamp){
            return;
        }
        else if(TimeStamp - TempBidAskSnapData.TimeStamp >3)
        {
            BidAskSnapData TempBidAskSnapData1 = BidAskSnapDataCbuff[StockId]->get(0);
            int num_tick = int(round((TimeStamp - TempBidAskSnapData.TimeStamp) * 1.0 / 3));
            for(int i=0; i < (num_tick - 1) ; i++){
                TempBidAskSnapData1.TimeStamp += 3;
                TempBidAskSnapData1.tick_dprice = 0;
                TempBidAskSnapData1.tick_dprice_avg_300 = 0;
                TempBidAskSnapData1.tick_abs_dprice_avg_300 = 0;
                BidAskSnapDataCbuff[StockId]->add(TempBidAskSnapData1); 
            }
        }
    }

    BidAskSnapData CurBidAskSnapData;
    CurBidAskSnapData.TimeStamp = TimeStamp;
    CurBidAskSnapData.LastPrice = tick.price;

    for(int i=0; i < 10; i++)
    {
        CurBidAskSnapData.AskPrices[i] = tick.asks[i].Price;
        CurBidAskSnapData.AskVol[i] = tick.asks[i].Quantity;
        CurBidAskSnapData.BidPrices[i] = tick.bids[i].Price;
        CurBidAskSnapData.BidVol[i] = tick.bids[i].Quantity;
    }
    
    CurBidAskSnapData.CumVol = tick.total_volume;
    if(! BidAskSnapDataCbuff[StockId]->size()){
        if(TimeStamp / 3  !=0 ){
            int num = TimeStamp / 3;
            for(int i=0; i<num; i++){
                BidAskSnapData TempBidAskSnapData2 = CurBidAskSnapData;
                TempBidAskSnapData2.TimeStamp = TimeStamp % 3 + i * 3;
                TempBidAskSnapData2.CumVol = 0;
                TempBidAskSnapData2.tick_dprice = 0;
                TempBidAskSnapData2.tick_dprice_avg_300 = 0;
                TempBidAskSnapData2.tick_abs_dprice_avg_300 = 0;
                BidAskSnapDataCbuff[StockId]->add(TempBidAskSnapData2);
            }
        }
    }
    BidAskSnapDataCbuff[StockId]->add(CurBidAskSnapData);
    int interval_num = max( int(round((int(TimeStamp) - time_ter_last_tick[StockId]) * 1.0 / 3)) , 1 );

 
}


void StrategySample::handle_data_trade_one(const Trade& trade){


    BJTime = trade.datetime / 1000;
    mTime = trade.datetime % 1000;
    int trade_date = std::stoi(tradeDate);
    int code = trade.symbol; 
    int len_stock_list = StockIdMap.size();
    int wait_nums = abs(atoi(trade.buy_id.c_str()) - atoi(trade.sale_id.c_str()));

    if(StockIdMap.count(code) == 0)
    {
        return;
    }
    
    if(BJTime < 93000)
        return;
    
    if(BJTime > 113000 && BJTime < 130000)
        return;
    
    if(BJTime >= 150000)
        return;
    
    nPrice = trade.price;
    if(nPrice <= 10000)
        return;
    
    nVolume = trade.volume;
    if(nVolume == 0)
        return;
            
    StockId = StockIdMap[code];
        
    TimeStamp = ComputeIntTimeDiff(93000, BJTime);
            
    CyclingArraySize = ZBTickDataCbuff[StockId]->size();
    
    ZBTickData CurZbtickData;
    long long CurAmount = ((long long)nPrice) * nVolume ;
    
    if(CyclingArraySize == 0)
    {           
        CurZbtickData.price = nPrice;
        CurZbtickData.ZB_price = nPrice;
        CurZbtickData.timeStamp = TimeStamp;
        CurZbtickData.volume = nVolume;
        CurZbtickData.mTime = mTime;
        CurZbtickData.VolChange = nVolume;

        if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
        {
            CurZbtickData.percent_25_volume = nVolume;
        }
        else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
        {
            CurZbtickData.percent_90_volume = nVolume;
        }

        if(trade.type == 0)
        {
            CurZbtickData.PriceVolBuy = CurAmount;
            CurZbtickData.volumeB = nVolume;
            CurZbtickData.numB = 1;
            CurZbtickData.VolChangeB = nVolume;
            CurZbtickData.VolChangeN = nVolume; 
            CurZbtickData.wait_numS = wait_nums;
            CurZbtickData.wait_numS_vol_weighted = wait_nums * nVolume;

            if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
            {
                CurZbtickData.percent_25_volumeB = nVolume;
            }
            else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
            {
                CurZbtickData.percent_90_volumeB = nVolume;
            }
        }
        else
        {
            CurZbtickData.PriceVolSell = CurAmount;
            CurZbtickData.volumeS = nVolume;
            CurZbtickData.numS = 1;
            CurZbtickData.VolChangeS = nVolume;
            CurZbtickData.VolChangeN = - nVolume; 
            CurZbtickData.wait_numB = wait_nums;
            CurZbtickData.wait_numB_vol_weighted = wait_nums * nVolume;

            if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
            {
                CurZbtickData.percent_25_volumeS = nVolume;
            }
            else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
            {
                CurZbtickData.percent_90_volumeS = nVolume;
            }
        }
        if(TimeStamp > 0)
        {
            for (int i=0; i < TimeStamp; i++)
            {
                ZBTickData TempZBTickData;
                TempZBTickData.timeStamp = i;
                TempZBTickData.price = nPrice;
                TempZBTickData.ZB_price = nPrice;
                CurZbtickData.mTime = mTime;
                ZBTickDataCbuff[StockId]->add(TempZBTickData);
            }    
        }
        ZBTickDataCbuff[StockId]->add(CurZbtickData);
    }
    else
    {
        ZBTickData& PreZBTickData = ZBTickDataCbuff[StockId]->get(0);
        if(PreZBTickData.timeStamp == TimeStamp)
        {
            PrePriceChange = PreZBTickData.PriceChange;
            PreZBTickData.mTime = mTime;
            if(trade.type == 0)
            {
                PreZBTickData.volumeB += nVolume;
                PreZBTickData.PriceVolBuy += CurAmount;
                PreZBTickData.numB += 1;
                PreZBTickData.wait_numS += wait_nums;
                PreZBTickData.wait_numS_vol_weighted += wait_nums * nVolume;
                if(abs(int(nPrice) - last_ZB_price[StockId]) * 1.0 >= nPrice * 0.0015)
                {
                    PreZBTickData.volumeB_A += nVolume;
                }else{
                    PreZBTickData.volumeB_B += nVolume;
                }
                if(last_VWAP_300[StockId] != 0)
                {
                    if(nPrice < last_VWAP_300[StockId])
                    {
                        PreZBTickData.earn_VWAP_buy_vol_300 += nVolume;
                    }
                }
                if(last_TWAP_300[StockId] != 0)
                {
                    if(nPrice < last_TWAP_300[StockId])
                    {
                        PreZBTickData.earn_TWAP_buy_vol_300 += nVolume;
                    }
                }
                if(ask_price_1_pre[StockId] != 0 && nPrice > ask_price_1_pre[StockId])
                {
                    PreZBTickData.volume_exceed_buy_1 += nVolume;
                }
                if(ask_price_2_pre[StockId] != 0 && nPrice > ask_price_2_pre[StockId])
                {
                    PreZBTickData.volume_exceed_buy_2 += nVolume;
                }  
                if(ask_price_3_pre[StockId] != 0 && nPrice > ask_price_3_pre[StockId])
                {
                    PreZBTickData.volume_exceed_buy_3 += nVolume;
                }  

                if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
                {
                    PreZBTickData.percent_25_volumeB += nVolume;
                }
                else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
                {
                    PreZBTickData.percent_90_volumeB += nVolume;
                }                  
            }
            else
            {
                PreZBTickData.volumeS += nVolume;
                PreZBTickData.PriceVolSell += CurAmount;
                PreZBTickData.numS += 1;
                PreZBTickData.wait_numB += wait_nums;
                PreZBTickData.wait_numB_vol_weighted += wait_nums * nVolume;
                if(abs(int(nPrice) - last_ZB_price[StockId]) * 1.0 >= nPrice * 0.0015)
                {
                    PreZBTickData.volumeS_A += nVolume;
                }else{
                    PreZBTickData.volumeS_B += nVolume;
                }
                if(last_VWAP_300[StockId] != 0)
                {
                    if(nPrice > last_VWAP_300[StockId])
                    {
                        PreZBTickData.earn_VWAP_sell_vol_300 += nVolume;
                    }
                }
                if(last_TWAP_300[StockId] != 0)
                {
                    if(nPrice > last_TWAP_300[StockId])
                    {
                        PreZBTickData.earn_TWAP_sell_vol_300 += nVolume;
                    }
                }
                if(bid_price_1_pre[StockId] != 0 && nPrice < bid_price_1_pre[StockId])
                {
                    PreZBTickData.volume_exceed_sell_1 += nVolume;
                }
                if(bid_price_2_pre[StockId] != 0 && nPrice < bid_price_2_pre[StockId])
                {
                    PreZBTickData.volume_exceed_sell_2 += nVolume;
                } 
                if(bid_price_3_pre[StockId] != 0 && nPrice < bid_price_3_pre[StockId])
                {
                    PreZBTickData.volume_exceed_sell_3 += nVolume;
                }

                if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
                {
                    PreZBTickData.percent_25_volumeS += nVolume;
                }
                else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
                {
                    PreZBTickData.percent_90_volumeS += nVolume;
                }                  
            }
            PreZBTickData.volume += nVolume;

            if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
            {
                PreZBTickData.percent_25_volume += nVolume;
            }
            else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
            {
                PreZBTickData.percent_90_volume += nVolume;
            }                  

            PreZBTickData.price = (PreZBTickData.PriceVolBuy + PreZBTickData.PriceVolSell) * 1.0 /\
                                            (PreZBTickData.volumeB + PreZBTickData.volumeS);
            
            PreZBTickData.ZB_price = nPrice;
            CurZbtickData.VWAP_300 = PreZBTickData.price;
            CurZbtickData.TWAP_300 = PreZBTickData.price;

            if(CyclingArraySize > 1)
            {
                PreZBTickData.PriceChange = int(PreZBTickData.price) - int(ZBTickDataCbuff[StockId]->get(-1).price);
                PreZBTickData.VolChange = int(PreZBTickData.volume) - int(ZBTickDataCbuff[StockId]->get(-1).volume);
                PreZBTickData.VolChangeB = int(PreZBTickData.volumeB) - int(ZBTickDataCbuff[StockId]->get(-1).volumeB);
                PreZBTickData.VolChangeS = int(PreZBTickData.volumeS) - int(ZBTickDataCbuff[StockId]->get(-1).volumeS);
                PreZBTickData.VolChangeN = int(PreZBTickData.volumeB) - int(PreZBTickData.volumeS) - int(ZBTickDataCbuff[StockId]->get(-1).volumeB) + int(ZBTickDataCbuff[StockId]->get(-1).volumeS);
            }
        }
        else
        {
            TimeInterVal = TimeStamp - PreZBTickData.timeStamp;
            for(int i = 0; i < TimeInterVal - 1; i++)
            {
                TempZBTickData.price = PreZBTickData.price;
                TempZBTickData.ZB_price = PreZBTickData.ZB_price;
                TempZBTickData.PriceChange_UP = PreZBTickData.PriceChange_UP;
                TempZBTickData.PriceChange_DOWN = PreZBTickData.PriceChange_DOWN;

                TempZBTickData.D_price = PreZBTickData.D_price;
                TempZBTickData.D_QRR = 0;
                TempZBTickData.D_QRR_buy = 0;
                TempZBTickData.D_QRR_sell = 0;
                TempZBTickData.D_QRR_net = 0;

                TempZBTickData.entropy1 = 1.0;
                TempZBTickData.entropy2 = 2.0;
                TempZBTickData.avg_entropy1_300 = PreZBTickData.avg_entropy1_300;
                TempZBTickData.avg_entropy2_300 = PreZBTickData.avg_entropy2_300;

                TempZBTickData.TWAP_VWAP_minus_diff = 1.0;
                TempZBTickData.std_price_diff = 1.0;
                TempZBTickData.std_dprice_diff = 1.0;
                TempZBTickData.net_ratio_diff = 1.0;

                TempZBTickData.EF_300 = PreZBTickData.EF_300;
                TempZBTickData.EFVOL_300 = PreZBTickData.EFVOL_300;
                TempZBTickData.EFNUM_300 = PreZBTickData.EFNUM_300;
                TempZBTickData.VWAP_300 = PreZBTickData.VWAP_300;
                TempZBTickData.TWAP_300 = PreZBTickData.TWAP_300;

                TempZBTickData.dprice_TWAP_300 = PreZBTickData.dprice_TWAP_300;
                TempZBTickData.abs_dprice_TWAP_300 = PreZBTickData.abs_dprice_TWAP_300;
                TempZBTickData.dprice_VWAP_300 = PreZBTickData.dprice_VWAP_300;
                TempZBTickData.abs_dprice_VWAP_300 = PreZBTickData.abs_dprice_VWAP_300;

                TempZBTickData.dprice_up_VWAP_300 = PreZBTickData.dprice_up_VWAP_300;
                TempZBTickData.dprice_down_VWAP_300 = PreZBTickData.dprice_down_VWAP_300;
                TempZBTickData.dprice_up_TWAP_300 = PreZBTickData.dprice_up_TWAP_300;
                TempZBTickData.dprice_down_TWAP_300 = PreZBTickData.dprice_down_TWAP_300;

                TempZBTickData.max_price_300 = PreZBTickData.max_price_300;
                TempZBTickData.min_price_300 = PreZBTickData.min_price_300;
                TempZBTickData.max_vol_300 = 0;
                TempZBTickData.min_vol_300 = 0;
                TempZBTickData.max_buy_vol_300 = 0;
                TempZBTickData.min_buy_vol_300 = 0; 
                TempZBTickData.max_sell_vol_300 = 0;
                TempZBTickData.min_sell_vol_300 = 0;
                TempZBTickData.max_net_vol_300 = 0;
                TempZBTickData.min_net_vol_300 = 0;             
                TempZBTickData.earn_VWAP_buy_vol_300 = 0;
                TempZBTickData.earn_VWAP_sell_vol_300 = 0;
                TempZBTickData.earn_TWAP_buy_vol_300 = 0;
                TempZBTickData.earn_TWAP_sell_vol_300 = 0;
                TempZBTickData.sum_vol_300 = 0;
                TempZBTickData.sum_net_vol_300 = 0;
                TempZBTickData.std_price_VWAP_300 = PreZBTickData.std_price_VWAP_300;
                TempZBTickData.std_dprice_TWAP_300 = PreZBTickData.std_dprice_TWAP_300;
                TempZBTickData.std_QRR_300 = PreZBTickData.std_QRR_300;
                TempZBTickData.HHI_all_300 = PreZBTickData.HHI_all_300;
                TempZBTickData.HHI_buy_300 = PreZBTickData.HHI_buy_300;
                TempZBTickData.HHI_sell_300 = PreZBTickData.HHI_sell_300;

                TempZBTickData.HHI_dprice_300 = PreZBTickData.HHI_dprice_300;
                TempZBTickData.HHI_dprice_up_300 = PreZBTickData.HHI_dprice_up_300;
                TempZBTickData.HHI_dprice_down_300 = PreZBTickData.HHI_dprice_down_300;

                TempZBTickData.sum_net_ratio_300 = PreZBTickData.sum_net_ratio_300;
                TempZBTickData.sum_EF_300 = PreZBTickData.sum_EF_300;
                TempZBTickData.buy_move_QRR_ratio_300 = PreZBTickData.buy_move_QRR_ratio_300;
                TempZBTickData.sell_move_QRR_ratio_300 = PreZBTickData.sell_move_QRR_ratio_300;
                TempZBTickData.move_QRR_ratio_300 = PreZBTickData.move_QRR_ratio_300;
                TempZBTickData.move_net_QRR_ratio_300 = PreZBTickData.move_net_QRR_ratio_300;
                TempZBTickData.sum_buy_move_QRR_ratio_300 = PreZBTickData.sum_buy_move_QRR_ratio_300;
                TempZBTickData.sum_sell_move_QRR_ratio_300 = PreZBTickData.sum_sell_move_QRR_ratio_300;
                TempZBTickData.sum_move_QRR_ratio_300 = PreZBTickData.sum_move_QRR_ratio_300;
                TempZBTickData.sum_move_net_QRR_ratio_300 = PreZBTickData.sum_move_net_QRR_ratio_300;

                TempZBTickData.sum_HHI_all_300 = PreZBTickData.sum_HHI_all_300;
                TempZBTickData.sum_HHI_buy_300 = PreZBTickData.sum_HHI_buy_300;
                TempZBTickData.sum_HHI_sell_300 = PreZBTickData.sum_HHI_sell_300;
                TempZBTickData.sum_HHI_dprice_300 = PreZBTickData.sum_HHI_dprice_300;
                TempZBTickData.sum_HHI_dprice_up_300 = PreZBTickData.sum_HHI_dprice_up_300;
                TempZBTickData.sum_HHI_dprice_down_300 = PreZBTickData.sum_HHI_dprice_down_300;

                TempZBTickData.inefficiency_vol_ratio_300 = PreZBTickData.inefficiency_vol_ratio_300;
                TempZBTickData.inefficiency_buy_vol_ratio_300 = PreZBTickData.inefficiency_buy_vol_ratio_300;
                TempZBTickData.inefficiency_sell_vol_ratio_300 = PreZBTickData.inefficiency_sell_vol_ratio_300;
                TempZBTickData.sum_inefficiency_vol_ratio_300 = PreZBTickData.sum_inefficiency_vol_ratio_300;
                TempZBTickData.sum_inefficiency_buy_vol_ratio_300 = PreZBTickData.sum_inefficiency_buy_vol_ratio_300;
                TempZBTickData.sum_inefficiency_sell_vol_ratio_300 = PreZBTickData.sum_inefficiency_sell_vol_ratio_300;

                TempZBTickData.price_vol_bar = PreZBTickData.price_vol_bar;
                TempZBTickData.EF_vol_bar_300 = PreZBTickData.EF_vol_bar_300;
                TempZBTickData.EFVOL_vol_bar_300 = PreZBTickData.EFVOL_vol_bar_300;
                TempZBTickData.net_time_ratio_300 = PreZBTickData.net_time_ratio_300;

                TempZBTickData.angle_state_EF_EFVOL = PreZBTickData.angle_state_EF_EFVOL;
                TempZBTickData.angle_state_buy_sell_move_ratio = PreZBTickData.angle_state_buy_sell_move_ratio;
                TempZBTickData.angle_state_buy_sell_HHI = PreZBTickData.angle_state_buy_sell_HHI;
                TempZBTickData.angle_state_up_down_HHI = PreZBTickData.angle_state_up_down_HHI;
                TempZBTickData.angle_state_buy_sell_inefficiency = PreZBTickData.angle_state_buy_sell_inefficiency;

                TempZBTickData.angle_state_buy_sell_QRR = 0;
                TempZBTickData.angle_state_move_300_900 = 0;

                TempZBTickData.entropy_vol_300 = 0.0;
                TempZBTickData.entropy_volB_300 = 0.0;
                TempZBTickData.entropy_volS_300 = 0.0;

                TempZBTickData.entropy_dprice_300 = 0.0;
                TempZBTickData.entropy_dprice_UP_300 = 0.0;
                TempZBTickData.entropy_dprice_DOWN_300 = 0.0;

                TempZBTickData.entropy_dprice_vol_300 = 0.0;
                TempZBTickData.entropy_dprice_UP_volB_300 = 0.0;
                TempZBTickData.entropy_dprice_DOWN_volS_300 = 0.0;

                TempZBTickData.entropy_time_price_vol_bar_300 = 0.0;
                TempZBTickData.entropy_timeB_price_vol_bar_300 = 0.0;
                TempZBTickData.entropy_timeS_price_vol_bar_300 = 0.0;

                TempZBTickData.avg_vol_300 = 0.0;
                TempZBTickData.avg_vol_allday = 0.0;
                TempZBTickData.dprice_TWAP_allday = PreZBTickData.dprice_TWAP_allday;

                TempZBTickData.std_EF_300 = PreZBTickData.std_EF_300;
                TempZBTickData.std_EFVOL_300 = PreZBTickData.std_EFVOL_300;
                TempZBTickData.EF_allday = PreZBTickData.EF_allday;
                TempZBTickData.EFVOL_allday = PreZBTickData.EFVOL_allday;

                TempZBTickData.inefficiency_vol_ratio_allday = PreZBTickData.inefficiency_vol_ratio_allday;
                TempZBTickData.inefficiency_buy_vol_ratio_allday = PreZBTickData.inefficiency_buy_vol_ratio_allday;
                TempZBTickData.inefficiency_sell_vol_ratio_allday = PreZBTickData.inefficiency_sell_vol_ratio_allday;

                TempZBTickData.std_inefficiency_vol_300 = PreZBTickData.std_inefficiency_vol_300;
                TempZBTickData.std_inefficiency_volB_300 = PreZBTickData.std_inefficiency_volB_300;
                TempZBTickData.std_inefficiency_volS_300 = PreZBTickData.std_inefficiency_volS_300;

                TempZBTickData.timeStamp = PreZBTickData.timeStamp + i + 1;
                ZBTickDataCbuff[StockId]->add(TempZBTickData);
            }
            CurZbtickData.price = nPrice;
            CurZbtickData.ZB_price = nPrice;
            CurZbtickData.PriceChange = int(nPrice) - int(PreZBTickData.price);

            CurZbtickData.VolChange = int(nVolume) - int(ZBTickDataCbuff[StockId]->get(0).volume);

            CurZbtickData.timeStamp = TimeStamp;
            CurZbtickData.mTime = mTime;
            if(trade.type == 0)
            {
                CurZbtickData.PriceVolBuy = CurAmount;
                CurZbtickData.volumeB = nVolume;
                CurZbtickData.numB = 1;
                CurZbtickData.wait_numS = wait_nums;
                CurZbtickData.wait_numS_vol_weighted = wait_nums * nVolume;

                CurZbtickData.VolChangeB = int(nVolume) - int(ZBTickDataCbuff[StockId]->get(0).volumeB);
                CurZbtickData.VolChangeS = 0 - int(ZBTickDataCbuff[StockId]->get(0).volumeS);
                CurZbtickData.VolChangeN = int(nVolume) - int(ZBTickDataCbuff[StockId]->get(0).volumeB) + int(ZBTickDataCbuff[StockId]->get(0).volumeS);
                
                if(abs(int(nPrice) - last_ZB_price[StockId]) * 1.0 >= nPrice * 0.0015)
                {
                    CurZbtickData.volumeB_A += nVolume;
                }else{
                    CurZbtickData.volumeB_B += nVolume;
                }
                if(last_VWAP_300[StockId] != 0)
                {
                    if(nPrice < last_VWAP_300[StockId])
                    {
                        CurZbtickData.earn_VWAP_buy_vol_300 += nVolume;
                    }
                }
                if(last_TWAP_300[StockId] != 0)
                {
                    if(nPrice < last_TWAP_300[StockId])
                    {
                        CurZbtickData.earn_TWAP_buy_vol_300 += nVolume;
                    }
                }

                if(ask_price_1_pre[StockId] != 0 && nPrice > ask_price_1_pre[StockId])
                {
                    CurZbtickData.volume_exceed_buy_1 += nVolume;
                }
                if(ask_price_2_pre[StockId] != 0 && nPrice > ask_price_2_pre[StockId])
                {
                    CurZbtickData.volume_exceed_buy_2 += nVolume;
                }                    
                if(ask_price_3_pre[StockId] != 0 && nPrice > ask_price_3_pre[StockId])
                {
                    CurZbtickData.volume_exceed_buy_3 += nVolume;
                }

                if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
                {
                    CurZbtickData.percent_25_volumeB += nVolume;
                }
                else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
                {
                    CurZbtickData.percent_90_volumeB += nVolume;
                }                  
            }
            else
            {
                CurZbtickData.PriceVolSell = CurAmount;
                CurZbtickData.volumeS = nVolume;
                CurZbtickData.numS = 1;
                CurZbtickData.wait_numB = wait_nums;
                CurZbtickData.wait_numB_vol_weighted = wait_nums * nVolume;

                CurZbtickData.VolChangeB = 0 - int(ZBTickDataCbuff[StockId]->get(0).volumeB);
                CurZbtickData.VolChangeS = int(nVolume) - int(ZBTickDataCbuff[StockId]->get(0).volumeS);
                CurZbtickData.VolChangeN = -int(nVolume) - int(ZBTickDataCbuff[StockId]->get(0).volumeB) + int(ZBTickDataCbuff[StockId]->get(0).volumeS);
                
                if(abs(int(nPrice) - last_ZB_price[StockId]) * 1.0 >= nPrice * 0.0015)
                {
                    CurZbtickData.volumeS_A += nVolume;
                }else{
                    CurZbtickData.volumeS_B += nVolume;
                }
                if(last_VWAP_300[StockId] != 0)
                {
                    if(nPrice > last_VWAP_300[StockId])
                    {
                        CurZbtickData.earn_VWAP_sell_vol_300 += nVolume;
                    }
                }
                if(last_TWAP_300[StockId] != 0)
                {
                    if(nPrice > last_TWAP_300[StockId])
                    {
                        CurZbtickData.earn_TWAP_sell_vol_300 += nVolume;
                    }
                }

                if(bid_price_1_pre[StockId] != 0 && nPrice < bid_price_1_pre[StockId])
                {
                    CurZbtickData.volume_exceed_sell_1 += nVolume;
                }
                if(bid_price_2_pre[StockId] != 0 && nPrice < bid_price_2_pre[StockId])
                {
                    CurZbtickData.volume_exceed_sell_2 += nVolume;
                } 
                if(bid_price_3_pre[StockId] != 0 && nPrice < bid_price_3_pre[StockId])
                {
                    CurZbtickData.volume_exceed_sell_3 += nVolume;
                }

                if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
                {
                    CurZbtickData.percent_25_volumeS += nVolume;
                }
                else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
                {
                    CurZbtickData.percent_90_volumeS += nVolume;
                }                  
            }
            CurZbtickData.volume = nVolume;

            if(int(nVolume) <= dayFactorMp[code].vol_25_percent_avg_20days)
            {
                CurZbtickData.percent_25_volume += nVolume;
            }
            else if(int(nVolume) >= dayFactorMp[code].vol_90_percent_avg_20days)
            {
                CurZbtickData.percent_90_volume += nVolume;
            }                  

            ZBTickDataCbuff[StockId]->add(CurZbtickData);
        }
    }

    sum_volume[StockId] += int64_t(nVolume);



    if(TimeStamp != time_ter_last_trade[StockId] || mTime != mTime_last_trade[StockId])
    {
        if(TimeStamp > 300 && TimeStamp % 5 == 0)
        {
            ofi<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<to_pre_close<<","<<to_last_5days_close<<","<<to_last_20days_close<<","<<to_last_60days_close<<","<<to_pre_VWAP<<","<<to_pre_high<<","<<to_pre_low<<","<<high_to_pre_close<<","<<low_to_pre_close<<","<<to_pre_QRR<<","<<avg_QRR_factor<<","<<avg_net_QRR_factor<<","<<move_300_factor<<","<<move_900_factor<<","<<avg_QRR_300_factor<<","<<avg_net_QRR_300_factor<<","<<move_allday<<","<<net_ratio_A_300<<","<<net_ratio_B_300<<","<<r_second<<","<<r_QRR_second<<","<<r_buy_QRR_second<<","<<r_sell_QRR_second<<","<<r_net_QRR_second<<","<<percent_90_buy_vol_ratio_300<<std::endl;
            ofi2<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<percent_90_sell_vol_ratio_300<<","<<percent_90_vol_ratio_300<<","<<percent_90_net_ratio_300<<","<<percent_25_buy_vol_ratio_300<<","<<percent_25_sell_vol_ratio_300<<","<<percent_25_vol_ratio_300<<","<<percent_25_net_ratio_300<<","<<Y_to_20days_percent_90_ratio<<","<<percent_90_to_20_ratio_20days<<","<<buy_ratio_exceed1_300<<","<<sell_ratio_exceed1_300<<","<<buy_ratio_exceed2_300<<","<<sell_ratio_exceed2_300<<","<<buy_ratio_exceed3_300<<","<<sell_ratio_exceed3_300<<","<<net_ratio_exceed1_300<<","<<net_ratio_exceed2_300<<","<<net_ratio_exceed3_300<<","<<up_odds_300<<","<<down_odds_300<<","<<up_odds_allday<<","<<down_odds_allday<<","<<Efficiency_price_300<<","<<Efficiency_num_300<<","<<Efficiency_vol_300<<std::endl;
            ofi3<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<Efficiency_price_allday<<","<<Efficiency_vol_allday<<","<<Flipping_depth_price_300<<","<<Flipping_depth_vol_300<<","<<Flipping_depth_num_300<<","<<Efficiency_price_netQRR_weighted_300<<","<<Efficiency_vol_direction_weighted_300<<","<<Efficiency_price_netQRR_weighted_allday<<","<<Efficiency_vol_direction_weighted_allday<<","<<Inefficiency_vol_ratio_300<<","<<Inefficiency_vol_ratio_allday<<","<<Inefficiency_buy_vol_ratio_300<<","<<Inefficiency_buy_vol_ratio_allday<<","<<Inefficiency_sell_vol_ratio_300<<","<<Inefficiency_sell_vol_ratio_allday<<","<<activation_300<<","<<activation_today<<","<<VWAP_earn_ratio_buy_300<<","<<TWAP_earn_ratio_buy_300<<","<<VWAP_earn_ratio_sell_300<<","<<TWAP_earn_ratio_sell_300<<","<<VWAP_earn_ratio_300<<","<<TWAP_earn_ratio_300<<","<<sum_vol_w_dp_ratio_300<<","<<VWAP_TWAP_minus_300<<std::endl;
            ofi4<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<max_min_CR_price_300<<","<<max_min_CR_price_slope_300<<","<<max_min_CR_price_300_900<<","<<max_min_CR_price_slope_300_900<<","<<max_min_CR_price<<","<<max_min_CR_price_slope<<","<<max_QRR_300<<","<<max_buy_QRR_300<<","<<max_sell_QRR_300<<","<<max_net_QRR_300<<","<<min_net_QRR_300<<","<<Emax_300_900<<","<<Emin_300_900<<","<<Emax_time_weighted_300_900<<","<<Emin_time_weighted_300_900<<","<<max_min_angle_300_900<<","<<max_min_angle_time_weighted_300_900<<","<<max_mid_angle_300_900<<","<<mid_min_angle_300_900<<","<<max_min_angle_300_allday<<","<<max_mid_angle_300_allday<<","<<mid_min_angle_300_allday<<","<<max_min_angle_time_weighted_300_allday<<","<<HHI_all_300<<","<<HHI_buy_300<<std::endl;
            ofi5<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<HHI_sell_300<<","<<HHI_dprice_300<<","<<HHI_dprice_up_300<<","<<HHI_dprice_down_300<<","<<price_trend_line_300<<","<<dprice_trend_line_300<<","<<vol_trend_line_300<<","<<net_vol_trend_line_300<<","<<buy_vol_trend_line_300<<","<<sell_vol_trend_line_300<<","<<F_M_QRR_300<<","<<abs_F_M_QRR_300<<","<<std_QRR_300<<","<<skew_QRR_300<<","<<F_M_buy_QRR_300<<","<<abs_F_M_buy_QRR_300<<","<<std_buy_QRR_300<<","<<skew_buy_QRR_300<<","<<F_M_sell_QRR_300<<","<<abs_F_M_sell_QRR_300<<","<<std_sell_QRR_300<<","<<skew_sell_QRR_300<<","<<F_M_price_TWAP_300<<","<<abs_F_M_price_TWAP_300<<","<<F_M_price_VWAP_300<<std::endl;    
            ofi6<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<abs_F_M_price_VWAP_300<<","<<std_price_VWAP_300<<","<<std_price_TWAP_300<<","<<VWAP_skew_300<<","<<TWAP_skew_300<<","<<VWAP_kurtosis_300<<","<<TWAP_kurtosis_300<<","<<F_M_dprice_TWAP_300<<","<<F_M_abs_dprice_TWAP_300<<","<<abs_F_M_dprice_TWAP_300<<","<<abs_F_M_abs_dprice_TWAP_300<<","<<std_dprice_TWAP_300<<","<<std_abs_dprice_TWAP_300<<","<<skew_dprice_TWAP_300<<","<<skew_abs_dprice_TWAP_300<<","<<kurtosis_dprice_TWAP_300<<","<<kurtosis_abs_dprice_TWAP_300<<","<<F_M_dprice_VWAP_300<<","<<F_M_abs_dprice_VWAP_300<<","<<abs_F_M_dprice_VWAP_300<<","<<abs_F_M_abs_dprice_VWAP_300<<","<<std_dprice_VWAP_300<<","<<std_abs_dprice_VWAP_300<<","<<skew_dprice_VWAP_300<<","<<skew_abs_dprice_VWAP_300<<std::endl;
            ofi7<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<kurtosis_dprice_VWAP_300<<","<<kurtosis_abs_dprice_VWAP_300<<","<<F_M_dprice_up_TWAP_300<<","<<F_M_dprice_down_TWAP_300<<","<<abs_F_M_dprice_up_TWAP_300<<","<<abs_F_M_dprice_down_TWAP_300<<","<<std_dprice_up_TWAP_300<<","<<std_dprice_down_TWAP_300<<","<<skew_dprice_up_TWAP_300<<","<<skew_dprice_down_TWAP_300<<","<<kurtosis_dprice_up_TWAP_300<<","<<kurtosis_dprice_down_TWAP_300<<","<<F_M_dprice_up_VWAP_300<<","<<F_M_dprice_down_VWAP_300<<","<<abs_F_M_dprice_up_VWAP_300<<","<<abs_F_M_dprice_down_VWAP_300<<","<<std_dprice_up_VWAP_300<<","<<std_dprice_down_VWAP_300<<","<<skew_dprice_up_VWAP_300<<","<<skew_dprice_down_VWAP_300<<","<<kurtosis_dprice_up_VWAP_300<<","<<kurtosis_dprice_down_VWAP_300<<","<<VWAP_change_300<<","<<buy_move_QRR_ratio_300<<","<<sell_move_QRR_ratio_300<<std::endl;
            ofi8<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<move_sumQRR_ratio_300<<","<<move_sum_net_QRR_ratio_300<<","<<abs_move_sumQRR_ratio_300<<","<<move_stdQRR_ratio_300<<","<<std_price_QRR_ratio_300<<","<<sum_abs_dprice_sumQRR_ratio_300<<","<<Efficiency_price_sumQRR_ratio_300<<","<<Efficiency_vol_sumQRR_ratio_300<<","<<VWAP_change_QRR_ratio_300<<","<<abs_VWAP_change_QRR_ratio_300<<","<<VWAP_change_net_QRR_ratio_300<<","<<r_price_QRR_300<<","<<r_price_buy_QRR_300<<","<<r_price_sell_QRR_300<<","<<r_dprice_QRR_300<<","<<r_abs_dprice_QRR_300<<","<<r_dprice_buy_QRR_300<<","<<r_dprice_sell_QRR_300<<","<<r_abs_dprice_buy_QRR_300<<","<<r_abs_dprice_sell_QRR_300<<","<<D_price_second<<","<<D_price_300<<","<<D_price_up_300<<","<<D_price_down_300<<","<<D_price_allday<<std::endl;
            ofi9<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<D_price_up_allday<<","<<D_price_down_allday<<","<<D_QRR_second<<","<<D_buy_QRR_second<<","<<D_sell_QRR_second<<","<<D_net_QRR_second<<","<<D_QRR_300<<","<<D_buy_QRR_300<<","<<D_sell_QRR_300<<","<<D_net_QRR_300<<","<<D_QRR_allday<<","<<D_buy_QRR_allday<<","<<D_sell_QRR_allday<<","<<D_net_QRR_allday<<","<<period_between_now_max_300<<","<<period_between_now_min_300<<","<<period_between_now_max_allday<<","<<period_between_now_min_allday<<","<<cycle_time_300<<","<<cycle_time_allday<<","<<market_move_300_equal_weighted_factor<<","<<market_move_900_equal_weighted_factor<<","<<market_to_pre_close_equal_weighted_factor<<","<<market_avg_QRR_300_equal_weighted_factor<<","<<market_avg_QRR_equal_weighted_factor<<std::endl;
            ofi10<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<market_avg_net_QRR_300_equal_weighted_factor<<","<<market_avg_net_QRR_equal_weighted_factor<<","<<market_up_ratio_300<<","<<market_up_ratio_900<<","<<market_up_ratio<<","<<market_vol_in_ratio_300<<","<<market_vol_in_ratio<<","<<market_EFvol_equal_weighted_factor_300<<","<<market_EF_equal_weighted_factor_300<<","<<market_abs_EF_equal_weighted_factor_300<<","<<to_market_vol_ratio_300<<","<<to_market_buy_vol_ratio_300<<","<<to_market_sell_vol_ratio_300<<","<<to_market_amount_ratio_300<<","<<to_market_buy_amount_ratio_300<<","<<to_market_sell_amount_ratio_300<<","<<market_net_ratio_300<<","<<market_VWAP_change_300_equal_weighted_factor<<","<<to_market_net_amount_ratio_300<<","<<dprice_abs_trend_line_300<<","<<prominence_to_market_300<<","<<sum_residual_300_factor<<","<<move_300_without_market<<","<<market_EF_300<<","<<heavy_ratio_300<<std::endl;
            ofi11<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<heavy_net_ratio_300<<","<<beta_up_avg_60days<<","<<beta_down_avg_60days<<","<<beta_amount_avg_60days<<","<<beta_up_300<<","<<beta_down_300<<","<<market_std_TWAP_300_equal_weighted_factor<<","<<std_TWAP_300_without_market<<","<<Concavity_price_300<<","<<Concavity_QRR_300<<","<<Concavity_buy_QRR_300<<","<<Concavity_sell_QRR_300<<","<<wait_seconds<<","<<wait_seconds_avg_300<<","<<buy_wait_seconds_avg_300<<","<<sell_wait_seconds_avg_300<<","<<wait_seconds_vol_adjust_300<<","<<buy_wait_seconds_vol_adjust_300<<","<<sell_wait_seconds_vol_adjust_300<<","<<wait_cost_300<<","<<buy_wait_cost_300<<","<<sell_wait_cost_300<<","<<wait_QRR_passed_300<<","<<buy_wait_QRR_passed_300<<","<<sell_wait_QRR_passed_300<<std::endl;
            ofi12<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<avg_entropy1_300<<","<<F_M_entropy1_300<<","<<abs_F_M_entropy1_300<<","<<std_entropy1_300<<","<<skew_entropy1_300<<","<<avg_entropy2_300<<","<<F_M_entropy2_300<<","<<abs_F_M_entropy2_300<<","<<std_entropy2_300<<","<<skew_entropy2_300<<","<<Lya_TWAP_VWAP_minus_300<<","<<Lya_net_ratio_300<<","<<DDTW_price_vol_minus_300<<","<<DDTW_price_net_vol_minus_300<<","<<DDTW_price_EFVOL_minus_300<<","<<DDTW_price_EF_minus_300<<","<<DDTW_vol_net_vol_minus_300<<","<<DDTW_vol_EF_minus_300<<","<<DDTW_vol_EFVOL_minus_300<<","<<DDTW_net_vol_EF_minus_300<<","<<DDTW_net_vol_EFVOL_minus_300<<","<<DDTW_EF_EFVOL_minus_300<<","<<move_300_vol_bar_factor<<","<<move_900_vol_bar_factor<<","<<EF_vol_bar_300<<std::endl;
            ofi13<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<net_time_ratio_300<<","<<TWAP_minus_time_vol_bar_300<<","<<difference_of_prices_300<<","<<DDTW_prices_minus_300<<","<<HHI_time_300<<","<<HHI_timeB_300<<","<<HHI_timeS_300<<","<<HHI_E_timeB_300<<","<<HHI_E_timeS_300<<","<<buy_time_E_real_ratio<<","<<sell_time_E_real_ratio<<","<<TWAP_earned_buy_time_ratio_vol_bar_300<<","<<TWAP_earned_sell_time_ratio_vol_bar_300<<","<<TWAP_earned_time_ratio_vol_bar_300<<","<<avg_time_vol_bar_300<<","<<avg_timeB_vol_bar_300<<","<<avg_timeS_vol_bar_300<<","<<avg_time_vol_bar_allday<<","<<avg_timeB_vol_bar_allday<<","<<avg_timeS_vol_bar_allday<<","<<EFVOL_vol_bar_300<<","<<EF_vol_bar_allday<<","<<HHI_volB_vol_bar_300<<","<<HHI_volS_vol_bar_300<<","<<HHI_dprice_vol_bar_300<<std::endl;
            ofi14<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<HHI_dprice_up_vol_bar_300<<","<<HHI_dprice_down_vol_bar_300<<","<<Inefficiency_vol_ratio_vol_bar_300<<","<<Inefficiency_volB_ratio_vol_bar_300<<","<<Inefficiency_volS_ratio_vol_bar_300<<","<<Inefficiency_time_ratio_vol_bar_300<<","<<Inefficiency_timeB_ratio_vol_bar_300<<","<<Inefficiency_timeS_ratio_vol_bar_300<<","<<Inefficiency_time_ratio_vol_bar_allday<<","<<Inefficiency_timeB_ratio_vol_bar_allday<<","<<Inefficiency_timeS_ratio_vol_bar_allday<<","<<activation_vol_bar_300<<","<<activation_vol_bar_allday<<","<<move_time_weighted_vol_bar_300<<","<<move_time_weighted_vol_bar_allday<<","<<activation_time_weighted_vol_bar_300<<","<<activation_time_weighted_vol_bar_allday<<","<<max_EF_300<<","<<min_EF_300<<","<<max_abs_EF_300<<","<<max_EFVOL_300<<","<<min_EFVOL_300<<","<<max_abs_EFVOL_300<<","<<period_between_now_max_EF_300<<","<<period_between_now_min_EF_300<<std::endl;
            ofi15<<code<<","<<trade_date<<","<<TimeStamp<<","<<mTime<<","<<period_between_now_max_abs_EF_300<<","<<period_between_now_max_EFVOL_300<<","<<period_between_now_min_EFVOL_300<<","<<period_between_now_max_abs_EFVOL_300<<","<<cycle_time_EF_300<<","<<cycle_time_EFVOL_300<<","<<net_ratio_without_industry_300<<","<<move_without_industry_300<<","<<std_industry_300<<","<<EF_industry_300<<","<<total_EF_industry_300<<","<<beta_industry_up_300<<","<<beta_industry_down_300<<std::endl;
        }
    }

}

void StrategySample::handle_data_trade_two(const Trade& trade){
    

    int trade_date = std::stoi(tradeDate);
    int code = trade.symbol; 
    int len_stock_list = StockIdMap.size();
    int wait_nums = abs(atoi(trade.buy_id.c_str()) - atoi(trade.sale_id.c_str()));

    if(StockIdMap.count(code) == 0)
    {
        return;
    }
    
    if(BJTime < 93000)
        return;
    
    if(BJTime > 113000 && BJTime < 130000)
        return;
    
    if(BJTime >= 150000)
        return;
    
    nPrice = trade.price;
    if(nPrice <= 10000)
        return;
    
    nVolume = trade.volume;
    if(nVolume == 0)
        return;

    long long CurAmount = ((long long)nPrice) * nVolume ;
    long long CurAmount_VB = ((long long)nPrice) * int64_t(nVolume_VB);
    int vb_interVal = Vol_no_Stamp - vol_no_stamp_trade_last[StockId];
    int timeinterval = TimeStamp - time_ter_last_trade[StockId];

    double distance = 0.0;
    if(last_ZB_price[StockId] > 0)
    {
        distance = abs(int(nPrice) - last_ZB_price[StockId]) * 1.0 / nPrice;
    }
    sum_distance[StockId] += distance;
    Distance_no_Stamp = int(sum_distance[StockId]  / dayFactorMp[code].avg_distance);
    CyclingCrraySize = ZPTickDataCbuff[StockId]->size();
    int pb_interVal = Distance_no_Stamp - distance_no_stamp_trade_last[StockId];
    
    nVolume_PB = 0;
    if(distance > 0)
    {
        nVolume_PB = int(nVolume * 1.0 / (distance / dayFactorMp[code].avg_distance));
    }
      
    long long CurAmount_PB = ((long long)nPrice) * int64_t(nVolume_VB);
    double last_seconds = (TimeStamp * 1.0 - time_ter_last_trade[StockId] * 1.0) + 0.001 * (mTime * 1.0 - mTime_last_trade[StockId] * 1.0);

    ZPTickData CurZptickData;  
    
    if(CyclingCrraySize == 0)
    {        
        CurZptickData.price = nPrice;
        CurZptickData.ZB_price = nPrice;
        CurZptickData.timeStamp = TimeStamp;
        CurZptickData.mTime = mTime;
        CurZptickData.distance_no_Stamp = Distance_no_Stamp;
        CurZptickData.volume = nVolume;
        CurZptickData.last_seconds = last_seconds;
        if(trade.type == 0)
        {
            CurZptickData.PriceVolBuy = CurAmount;
            CurZptickData.volumeB = nVolume;
            CurZptickData.last_secondsB = last_seconds;
        }
        else
        {
            CurZptickData.PriceVolSell = CurAmount;
            CurZptickData.volumeS = nVolume;
            CurZptickData.last_secondsS = last_seconds;
        }
        if(distance > dayFactorMp[code].avg_distance)
        {
            CurZptickData.volume = int(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
            if(trade.type == 0)
            {
                CurZptickData.volumeB = int(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
                CurZptickData.PriceVolBuy = int64_t(nPrice) * int64_t(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
            }
            else
            {
                CurZptickData.volumeS = nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance));
                CurZptickData.PriceVolSell = int64_t(nPrice) * int64_t(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
            }
            for (int i=0; i < Distance_no_Stamp; i++)
            {
                ZPTickData TempZPTickData;
                TempZPTickData.timeStamp = 0;
                TempZPTickData.mTime = 0;
                TempZPTickData.price = nPrice;
                TempZPTickData.ZB_price = nPrice;
                TempZPTickData.distance_no_Stamp = i;
                TempZPTickData.volume = nVolume_PB;
                TempZPTickData.last_seconds = last_seconds;//last_seconds
                if(trade.type == 0)
                {
                    TempZPTickData.volumeB = nVolume_PB;
                    TempZPTickData.PriceVolBuy = CurAmount_PB;
                    TempZPTickData.last_secondsB = last_seconds;
                }
                else
                {
                    TempZPTickData.volumeS = nVolume_PB;
                    TempZPTickData.PriceVolSell = CurAmount_PB;
                    TempZPTickData.last_secondsS = last_seconds;
                }
                CurZptickData.mTime = mTime;
                ZPTickDataCbuff[StockId]->add(TempZPTickData);
            }    
        }
        ZPTickDataCbuff[StockId]->add(CurZptickData);
    }
    else
    {
        ZPTickData& PreZPTickData = ZPTickDataCbuff[StockId]->get(0);
        if(PreZPTickData.distance_no_Stamp == Distance_no_Stamp)
        {
            PreZPTickData.timeStamp = TimeStamp;
            PreZPTickData.mTime = mTime;
            if(trade.type == 0)
            {
                PreZPTickData.volumeB += nVolume;
                PreZPTickData.PriceVolBuy += CurAmount; 
                PreZPTickData.last_secondsB += last_seconds;          
            }
            else
            {
                PreZPTickData.volumeS += nVolume;
                PreZPTickData.PriceVolSell += CurAmount; 
                PreZPTickData.last_secondsS += last_seconds;            
            }
            PreZPTickData.volume += nVolume;
            PreZPTickData.price = (PreZPTickData.PriceVolBuy + PreZPTickData.PriceVolSell) * 1.0 /\
                                            (PreZPTickData.volumeB + PreZPTickData.volumeS);
            PreZPTickData.ZB_price = nPrice;
            PreZPTickData.last_seconds += last_seconds;
        }
        else
        {
            PB_InterVal = Distance_no_Stamp - PreZPTickData.distance_no_Stamp;
            for(int i = 0; i < (PB_InterVal - 1); i++)
            {
                TempZPTickData.price = nPrice;
                TempZPTickData.ZB_price = PreZPTickData.ZB_price;
                TempZPTickData.distance_no_Stamp = PreZPTickData.distance_no_Stamp + i + 1;
                TempZPTickData.volume = nVolume_PB;
                TempZPTickData.timeStamp = TimeStamp;
                TempZPTickData.mTime = mTime;
                // TempZPTickData.PriceChange = 0;
                TempZPTickData.last_seconds = 0.0;
                TempZPTickData.last_secondsB = 0.0;
                TempZPTickData.last_secondsS = 0.0;
                TempZPTickData.avg_QRR_300 = PreZPTickData.avg_QRR_300;
                TempZPTickData.avg_QRRB_300 = PreZPTickData.avg_QRRB_300;
                TempZPTickData.avg_QRRS_300 = PreZPTickData.avg_QRRS_300;
                TempZPTickData.avg_time_300 = 0.0;
                TempZPTickData.avg_timeB_300 = 0.0;
                TempZPTickData.avg_timeS_300 = 0.0;
                TempZPTickData.entropy_time_price_bar = 0.0;
                TempZPTickData.entropy_timeB_price_bar = 0.0;
                TempZPTickData.entropy_timeS_price_bar = 0.0;

                if(trade.type == 0)
                {
                    TempZPTickData.volumeB = nVolume_PB;
                    TempZPTickData.volumeS = 0;
                    TempZPTickData.PriceVolBuy = CurAmount_PB;
                    TempZPTickData.PriceVolSell = 0;
                }
                else
                {
                    TempZPTickData.volumeS = nVolume_PB;
                    TempZPTickData.volumeB = 0;
                    TempZPTickData.PriceVolSell = CurAmount_PB;
                    TempZPTickData.PriceVolBuy = 0;
                }
                ZPTickDataCbuff[StockId]->add(TempZPTickData);
            }
            CurZptickData.price = nPrice;
            CurZptickData.ZB_price = nPrice;
            CurZptickData.timeStamp = TimeStamp;
            CurZptickData.mTime = mTime;
            CurZptickData.distance_no_Stamp = Distance_no_Stamp;
            CurZptickData.last_seconds = 0.0;
            CurZptickData.last_secondsB = 0.0;
            CurZptickData.last_secondsS = 0.0;
            if(trade.type == 0)
            {
                CurZptickData.PriceVolBuy = int64_t(nPrice) * int64_t(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
                CurZptickData.volumeB = int(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
                CurZptickData.PriceVolSell = 0;
                CurZptickData.volumeS = 0;            
            }
            else
            {
                CurZptickData.PriceVolBuy = 0;
                CurZptickData.volumeB = 0;
                CurZptickData.PriceVolSell = int64_t(nPrice) * int64_t(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
                CurZptickData.volumeS = int(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));               
            }
            CurZptickData.volume = int(nVolume_PB * ((sum_distance[StockId]  / dayFactorMp[code].avg_distance) - int(sum_distance[StockId]  / dayFactorMp[code].avg_distance)));
            ZPTickDataCbuff[StockId]->add(CurZptickData);

            int add_vol = int(nVolume_PB * (1 - ((sum_distance[StockId] - distance) / dayFactorMp[code].avg_distance) + int((sum_distance[StockId] - distance) / dayFactorMp[code].avg_distance)));
            if(trade.type == 0)
            {
                ZPTickDataCbuff[StockId]->get(- PB_InterVal).volumeB += add_vol;
                ZPTickDataCbuff[StockId]->get(- PB_InterVal).PriceVolBuy += int64_t(add_vol) * int64_t(nPrice);
                ZPTickDataCbuff[StockId]->get(- PB_InterVal).last_secondsB += last_seconds;
            }
            else
            {
                ZPTickDataCbuff[StockId]->get(- PB_InterVal).volumeS += add_vol;
                ZPTickDataCbuff[StockId]->get(- PB_InterVal).PriceVolSell += int64_t(add_vol) * int64_t(nPrice);
                ZPTickDataCbuff[StockId]->get(- PB_InterVal).last_secondsS += last_seconds;
            }
            ZPTickDataCbuff[StockId]->get(- PB_InterVal).volume += add_vol;
            ZPTickDataCbuff[StockId]->get(- PB_InterVal).timeStamp = TimeStamp;
            ZPTickDataCbuff[StockId]->get(- PB_InterVal).mTime = mTime;
            ZPTickDataCbuff[StockId]->get(- PB_InterVal).price = (ZPTickDataCbuff[StockId]->get(- PB_InterVal).PriceVolBuy + ZPTickDataCbuff[StockId]->get(- PB_InterVal).PriceVolSell) * 1.0 /\
                                            (ZPTickDataCbuff[StockId]->get(- PB_InterVal).volumeB + ZPTickDataCbuff[StockId]->get(- PB_InterVal).volumeS);
            ZPTickDataCbuff[StockId]->get(- PB_InterVal).ZB_price = nPrice;
            ZPTickDataCbuff[StockId]->get(- PB_InterVal).last_seconds += last_seconds;
        }
    }
    // int PriceChange_PB = 0;
    // if(Distance_no_Stamp >= 1)
    // {
    //     PriceChange_PB = ZPTickDataCbuff[StockId]->get(0).price - ZPTickDataCbuff[StockId]->get(-1).price;
    // }
    // ZPTickData& CurZptickData2 = ZPTickDataCbuff[StockId]->get(0);        
    // CurZptickData2.PriceChange = PriceChange_PB;


    time_ratio = TimeStamp * 1.0 / 14400;
    if(TimeStamp < 7200)
    {
        time_to_noon = 30 * 1.0 / (7200 - TimeStamp + 1);
    }
    else
    {
        time_to_noon = 30 * 1.0 / (7200 - TimeStamp - 1);
    }
    if(time_to_noon > 1)
    {
        time_to_noon = 1;
    }
    else if(time_to_noon < -1)
    {
        time_to_noon = -1;
    }

    int time_a = 900 - TimeStamp % 900;
    int time_b = int(TimeStamp / 900) % 2;
    if(time_b == 1)
    {
        time_to_point = 30 * 1.0 / (time_a + 1);
    }
    else
    {
        time_to_point = 30 * 1.0 / (900 - time_a + 1);
    }
    if(time_to_point > 1)
    {
        time_to_point = 1;
    }
    else if(time_to_point < -1)
    {
        time_to_point = -1;
    }


    if(code <= 9999)
    {
        code_sign = -1;
    }
    else if(code <= 3999999)
    {
        code_sign = 1;
    }
    else if(code < 688000)
    {
        code_sign = -1;
    }
    else
    {
        code_sign = 1;
    }

}

void StrategySample::handle_data_order(const Order& order){

    BJTime = order.datetime / 1000;
    mTime = order.datetime % 1000;
    int trade_date = std::stoi(tradeDate);
    int code = order.symbol; 
    int len_stock_list = StockIdMap.size();
    
    if(StockIdMap.count(code) == 0)
    {
        return;
    }
    
    if(BJTime < 93000)
        return;
    
    if(BJTime > 113000 && BJTime < 130000)
        return;
    
    if(BJTime >= 150000)
        return;
    
    nVolume = order.orderQty;
    if(nVolume == 0)
        return;
            
    StockId = StockIdMap[code];

    if(order.ordType == 1)
    {
        if(order.entrust_type == 50)
        {
            nPrice = order.price;
        }
        else
        {
            if(last_ZB_price[StockId] != 0)
            {
                nPrice = last_ZB_price[StockId];
            }
            else
            {
                nPrice = order.price;
            }
        }

        if((abs(int(nPrice) * 1.0 - last_ZB_price[StockId] * 1.0) > last_ZB_price[StockId] * 0.4) && (last_ZB_price[StockId] > 0))
        {
            nPrice = last_ZB_price[StockId];
        }
    }
    else
    {
        nPrice = 0;
    }
    
    if(nPrice < 0)
        return;
    
    // if((abs(int(nPrice) * 1.0 - last_ZB_price[StockId] * 1.0) > last_ZB_price[StockId] * 0.4) && (last_ZB_price[StockId] > 0))
    // {
    //     return;
    // }

    if((order.ordType == 1) && (nPrice == 0))
    {
        return;
    }
    
    TimeStamp = ComputeIntTimeDiff(93000, BJTime);
            
    CyclingArraySize = ZBOrderDataCbuff[StockId]->size();
    
    ZBOrderData CurZborderData;
    long long CurAmount = ((long long)nPrice) * nVolume ;


    if(CyclingArraySize == 0)
    {   
        CurZborderData.timeStamp = TimeStamp;       
        CurZborderData.mTime = mTime;
        CurZborderData.trade_price = last_ZB_price[StockId];
        CurZborderData.trade_TWAP_300 = last_TWAP_300[StockId];
        CurZborderData.trade_price_change = last_dprice[StockId];
        CurZborderData.trade_dprice_TWAP_300 = last_dprice_TWAP_300[StockId];
        CurZborderData.trade_abs_dprice_TWAP_300 = last_abs_dprice_TWAP_300[StockId];

        if(order.ordType == 1)
        {        
            CurZborderData.EntrustPrice = nPrice;
            CurZborderData.ZB_Entrustprice = nPrice;
            CurZborderData.EntrustQty = nVolume;
            if(order.side == 49)
            {
                CurZborderData.EntrustBuyAmount = CurAmount;
                CurZborderData.EntrustBuyQty = nVolume;
                CurZborderData.numB = 1;//++
                if(ask_price_1_pre[StockId] > 0)
                {
                    if(nPrice >= ask_price_1_pre[StockId])
                    {
                        CurZborderData.anxious_volB = nVolume;
                    }
                    else if(nPrice >= bid_price_10_end[StockId])
                    {
                        CurZborderData.willing_volB = nVolume;
                    }
                    else
                    {
                        CurZborderData.iceberg_volB = nVolume;
                    }
                }
                else
                {
                    if(nPrice >= bid_price_1_pre[StockId])
                    {
                        CurZborderData.anxious_volB = nVolume;
                    }
                    else if(nPrice >= bid_price_10_end[StockId])
                    {
                        CurZborderData.willing_volB = nVolume;
                    }
                    else
                    {
                        CurZborderData.iceberg_volB = nVolume;
                    }
                }

                if(bid_price_1_pre[StockId] > 0)
                {
                    if(nPrice * 1.0 < bid_price_1_pre[StockId] * 0.99)
                    {
                        CurZborderData.further_precent1_volB = nVolume;
                    }
                }
            }
            else
            {
                CurZborderData.EntrustSellAmount = CurAmount;
                CurZborderData.EntrustSellQty = nVolume;
                CurZborderData.numS = 1;//++
                if(bid_price_1_pre[StockId] > 0)
                {
                    if(nPrice <= bid_price_1_pre[StockId])
                    {
                        CurZborderData.anxious_volS = nVolume;
                    }
                    else if(nPrice <= ask_price_10_end[StockId])
                    {
                        CurZborderData.willing_volS = nVolume;
                    }
                    else
                    {
                        CurZborderData.iceberg_volS = nVolume;
                    }
                }
                else
                {
                    if(nPrice <= ask_price_1_pre[StockId])
                    {
                        CurZborderData.anxious_volS = nVolume;
                    }
                    else if (nPrice <= ask_price_10_end[StockId])
                    {
                        CurZborderData.willing_volS = nVolume;
                    }
                    else
                    {
                        CurZborderData.iceberg_volS = nVolume;
                    }
                }

                if(ask_price_1_pre[StockId] > 0)
                {
                    if(nPrice * 1.0 > ask_price_1_pre[StockId] * 1.01)
                    {
                        CurZborderData.further_precent1_volS = nVolume;
                    }
                }
            }
        }
        else
        {
            if(dayFactorMp[code].matiply_ratio > 0)
            {
                CurZborderData.EntrustPrice = int(dayFactorMp[code].real_close_last * 10000 / dayFactorMp[code].matiply_ratio);
                CurZborderData.ZB_Entrustprice = int(dayFactorMp[code].real_close_last * 10000 / dayFactorMp[code].matiply_ratio);
            }
            CurZborderData.cancel_order_vol = nVolume;
            if(order.side == 49)
            {
                CurZborderData.cancel_order_volB = nVolume;
                if(move_300_factor_last[StockId] > 0.0015)
                {
                    CurZborderData.cancel_order_vol_real = nVolume;
                    CurZborderData.cancel_order_volB_real = nVolume;
                }
                else if(move_300_factor_last[StockId] < -0.0015)
                {
                    CurZborderData.cancel_order_vol_unreal = nVolume;
                    CurZborderData.cancel_order_volB_unreal = nVolume;
                }
                else
                {
                    CurZborderData.cancel_order_vol_unconscious = nVolume;
                    CurZborderData.cancel_order_volB_unconscious = nVolume;
                }
            }
            else
            {
                CurZborderData.cancel_order_volS = nVolume;
                if(move_300_factor_last[StockId] > 0.0015)
                {
                    CurZborderData.cancel_order_vol_unreal = nVolume;
                    CurZborderData.cancel_order_volS_unreal = nVolume;
                }
                else if(move_300_factor_last[StockId] < -0.0015)
                {
                    CurZborderData.cancel_order_vol_real = nVolume;
                    CurZborderData.cancel_order_volS_real = nVolume;
                }
                else
                {
                    CurZborderData.cancel_order_vol_unconscious = nVolume;
                    CurZborderData.cancel_order_volS_unconscious = nVolume;
                }
            }
        }
        if(TimeStamp > 0)
        {
            for (int i=0; i < TimeStamp; i++)
            {
                ZBOrderData TempZBOrderData;
                TempZBOrderData.timeStamp = i;
                CurZborderData.mTime = mTime;               
                int price_temp = 0;
                if(order.ordType == 1)
                {
                    price_temp = nPrice;
                }
                else
                {
                    if(dayFactorMp[code].matiply_ratio > 0)
                    {
                       price_temp = int(dayFactorMp[code].real_close_last * 10000 / dayFactorMp[code].matiply_ratio);
                    }
                }
                TempZBOrderData.EntrustPrice = price_temp;
                TempZBOrderData.ZB_Entrustprice = price_temp;
                TempZBOrderData.trade_price = last_ZB_price[StockId];
                TempZBOrderData.trade_TWAP_300 = last_ZB_price[StockId];
                TempZBOrderData.trade_price_change = 0;
                TempZBOrderData.trade_dprice_TWAP_300 = 0;
                TempZBOrderData.trade_abs_dprice_TWAP_300 = 0;
                ZBOrderDataCbuff[StockId]->add(TempZBOrderData);
            }    
        }
        ZBOrderDataCbuff[StockId]->add(CurZborderData);
    }
    else
    {
        ZBOrderData& PreZBOrderData = ZBOrderDataCbuff[StockId]->get(0);
        if(PreZBOrderData.timeStamp == TimeStamp)
        {
            PreZBOrderData.mTime = mTime;
            CurZborderData.EntrustPrice = PreZBOrderData.EntrustPrice;
            CurZborderData.ZB_Entrustprice = PreZBOrderData.ZB_Entrustprice;
            PreZBOrderData.trade_price = last_ZB_price[StockId];
            PreZBOrderData.trade_TWAP_300 = last_TWAP_300[StockId];
            PreZBOrderData.trade_price_change = last_dprice[StockId];
            PreZBOrderData.trade_dprice_TWAP_300 = last_dprice_TWAP_300[StockId];
            PreZBOrderData.trade_abs_dprice_TWAP_300 = last_abs_dprice_TWAP_300[StockId];
            if(order.ordType == 1)
            {
                if(abs(order.ApplSeqNum - last_order_seqnum[StockId]) <= 10)
                {
                    PreZBOrderData.stra_num += 1;
                    PreZBOrderData.stra_qty += nVolume;
                    PreZBOrderData.stra_Amount += CurAmount;
                }
                PrePriceChange = PreZBOrderData.EntrustPriceChange;//notice    
                if(order.side == 49)
                {
                    if(abs(order.ApplSeqNum - last_buy_order_seqnum[StockId]) <= 10)
                    {
                        PreZBOrderData.stra_buy_num += 1;
                        PreZBOrderData.buy_stra_qty += nVolume;
                        PreZBOrderData.stra_BuyAmount += CurAmount;
                    }
                    PreZBOrderData.EntrustBuyQty += nVolume;
                    PreZBOrderData.EntrustBuyAmount += CurAmount;
                    PreZBOrderData.numB += 1;
                    if(ask_price_1_pre[StockId] > 0)
                    {
                        if(nPrice >= ask_price_1_pre[StockId])
                        {
                            PreZBOrderData.anxious_volB += nVolume;
                        }
                        else if(nPrice >= bid_price_10_end[StockId])
                        {
                            PreZBOrderData.willing_volB += nVolume;
                        }
                        else
                        {
                            PreZBOrderData.iceberg_volB += nVolume;
                        }
                    }
                    else
                    {
                        if(nPrice >= bid_price_1_pre[StockId])
                        {
                            PreZBOrderData.anxious_volB = nVolume;
                        }
                        else if(nPrice >= bid_price_10_end[StockId])
                        {
                            PreZBOrderData.willing_volB += nVolume;
                        }
                        else
                        {
                            PreZBOrderData.iceberg_volB += nVolume;
                        }
                    }

                    if(bid_price_1_pre[StockId] > 0)
                    {
                        if(nPrice * 1.0 < bid_price_1_pre[StockId] * 0.99)
                        {
                            PreZBOrderData.further_precent1_volB += nVolume;
                        }
                    }
                }
                else
                {
                    if(abs(order.ApplSeqNum - last_sell_order_seqnum[StockId]) <= 10)
                    {
                        PreZBOrderData.stra_sell_num += 1;
                        PreZBOrderData.sell_stra_qty += nVolume;
                        PreZBOrderData.stra_SellAmount += CurAmount;
                    }
                    PreZBOrderData.EntrustSellQty += nVolume;
                    PreZBOrderData.EntrustSellAmount += CurAmount;
                    PreZBOrderData.numS += 1;
                    if(bid_price_1_pre[StockId] > 0)
                    {
                        if(nPrice <= bid_price_1_pre[StockId])
                        {
                            PreZBOrderData.anxious_volS += nVolume;
                        }
                        else if(nPrice <= ask_price_10_end[StockId])
                        {
                            PreZBOrderData.willing_volS += nVolume;
                        }
                        else
                        {
                            PreZBOrderData.iceberg_volS += nVolume;
                        }
                    }
                    else
                    {
                        if(nPrice <= ask_price_1_pre[StockId])
                        {
                            PreZBOrderData.anxious_volS += nVolume;
                        }
                        else if(nPrice <= ask_price_10_end[StockId])
                        {
                            PreZBOrderData.willing_volS += nVolume;
                        }
                        else
                        {
                            PreZBOrderData.iceberg_volS += nVolume;
                        }
                    }

                    if(ask_price_1_pre[StockId] > 0)
                    {
                        if(nPrice * 1.0 > ask_price_1_pre[StockId] * 1.01)
                        {
                            PreZBOrderData.further_precent1_volS += nVolume;
                        }
                    }
                }
                PreZBOrderData.EntrustQty += nVolume;
                PreZBOrderData.EntrustPrice = (PreZBOrderData.EntrustBuyAmount + PreZBOrderData.EntrustSellAmount) * 1.0 /\
                                            (PreZBOrderData.EntrustBuyQty + PreZBOrderData.EntrustSellQty);
            
                PreZBOrderData.ZB_Entrustprice = nPrice;
                CurZborderData.VWAP_order_300 = PreZBOrderData.EntrustPrice;
                CurZborderData.VWAP_order_buy_300 = PreZBOrderData.EntrustPrice;
                CurZborderData.VWAP_order_sell_300 = PreZBOrderData.EntrustPrice;
                if(CyclingArraySize > 1)
                {
                    PreZBOrderData.EntrustPriceChange = PreZBOrderData.EntrustPrice - ZBOrderDataCbuff[StockId]->get(-1).EntrustPrice;
                }
            }
            else
            {
                if(order.side == 49)
                {
                    PreZBOrderData.cancel_order_volB += nVolume;
                    if(move_300_factor_last[StockId] > 0.0015)
                    {
                        PreZBOrderData.cancel_order_vol_real += nVolume;
                        PreZBOrderData.cancel_order_volB_real += nVolume;
                    }
                    else if(move_300_factor_last[StockId] < -0.0015)
                    {
                        PreZBOrderData.cancel_order_vol_unreal += nVolume;
                        PreZBOrderData.cancel_order_volB_unreal += nVolume;
                    }
                    else
                    {
                        PreZBOrderData.cancel_order_vol_unconscious += nVolume;
                        PreZBOrderData.cancel_order_volB_unconscious += nVolume;
                    }
                }
                else
                {
                    PreZBOrderData.cancel_order_volS += nVolume;
                    if(move_300_factor_last[StockId] > 0.0015)
                    {
                        PreZBOrderData.cancel_order_vol_unreal += nVolume;
                        PreZBOrderData.cancel_order_volS_unreal += nVolume;
                    }
                    else if(move_300_factor_last[StockId] < -0.0015)
                    {
                        PreZBOrderData.cancel_order_vol_real += nVolume;
                        PreZBOrderData.cancel_order_volS_real += nVolume;
                    }
                    else
                    {
                        PreZBOrderData.cancel_order_vol_unconscious += nVolume;
                        PreZBOrderData.cancel_order_volS_unconscious += nVolume;
                    }
                }
                PreZBOrderData.cancel_order_vol += nVolume;
            }
        }
        else
        {
            TimeInterVal = TimeStamp - PreZBOrderData.timeStamp;
            for(int i = 0; i < TimeInterVal - 1; i++)
            {
                TempZBOrderData.EntrustPrice = PreZBOrderData.EntrustPrice;
                TempZBOrderData.ZB_Entrustprice = PreZBOrderData.ZB_Entrustprice;
                TempZBOrderData.trade_price = PreZBOrderData.trade_price;
                TempZBOrderData.trade_TWAP_300 = PreZBOrderData.trade_TWAP_300;
                TempZBOrderData.trade_price_change = 0;
                TempZBOrderData.trade_dprice_TWAP_300 = PreZBOrderData.trade_dprice_TWAP_300;
                TempZBOrderData.trade_abs_dprice_TWAP_300 = PreZBOrderData.trade_abs_dprice_TWAP_300;
                
                TempZBOrderData.VWAP_order_300 = PreZBOrderData.VWAP_order_300;
                TempZBOrderData.VWAP_order_buy_300 = PreZBOrderData.VWAP_order_buy_300;
                TempZBOrderData.VWAP_order_sell_300 = PreZBOrderData.VWAP_order_sell_300;

                TempZBOrderData.trade_order_vol_ratio_300 = PreZBOrderData.trade_order_vol_ratio_300;
                TempZBOrderData.trade_order_buy_vol_ratio_300 = PreZBOrderData.trade_order_buy_vol_ratio_300;
                TempZBOrderData.trade_order_sell_vol_ratio_300 = PreZBOrderData.trade_order_sell_vol_ratio_300;
                TempZBOrderData.order_spread_300 = PreZBOrderData.order_spread_300;

                TempZBOrderData.trade_order_vol_ratio_300_avg = PreZBOrderData.trade_order_vol_ratio_300_avg;
                TempZBOrderData.trade_order_buy_vol_ratio_300_avg = PreZBOrderData.trade_order_buy_vol_ratio_300_avg;
                TempZBOrderData.trade_order_sell_vol_ratio_300_avg = PreZBOrderData.trade_order_sell_vol_ratio_300_avg;
                TempZBOrderData.order_spread_300_avg = PreZBOrderData.order_spread_300_avg;

                TempZBOrderData.stra_num_ratio_300 = PreZBOrderData.stra_num_ratio_300;
                TempZBOrderData.buy_stra_num_ratio_300 = PreZBOrderData.buy_stra_num_ratio_300;
                TempZBOrderData.sell_stra_num_ratio_300 = PreZBOrderData.sell_stra_num_ratio_300;
                TempZBOrderData.net_stra_num_ratio_300 = PreZBOrderData.net_stra_num_ratio_300;
                TempZBOrderData.stra_qty_ratio_300 = PreZBOrderData.stra_qty_ratio_300;
                TempZBOrderData.buy_stra_qty_ratio_300 = PreZBOrderData.buy_stra_qty_ratio_300;
                TempZBOrderData.sell_stra_qty_ratio_300 = PreZBOrderData.sell_stra_qty_ratio_300;
                TempZBOrderData.net_stra_qty_ratio_300 = PreZBOrderData.net_stra_qty_ratio_300;

                TempZBOrderData.stra_num_ratio_300_avg = PreZBOrderData.stra_num_ratio_300_avg;
                TempZBOrderData.buy_stra_num_ratio_300_avg = PreZBOrderData.buy_stra_num_ratio_300_avg;
                TempZBOrderData.sell_stra_num_ratio_300_avg = PreZBOrderData.sell_stra_num_ratio_300_avg;
                TempZBOrderData.net_stra_num_ratio_300_avg = PreZBOrderData.net_stra_num_ratio_300_avg;
                TempZBOrderData.stra_qty_ratio_300_avg = PreZBOrderData.stra_qty_ratio_300_avg;
                TempZBOrderData.buy_stra_qty_ratio_300_avg = PreZBOrderData.buy_stra_qty_ratio_300_avg;
                TempZBOrderData.sell_stra_qty_ratio_300_avg = PreZBOrderData.sell_stra_qty_ratio_300_avg;
                TempZBOrderData.net_stra_qty_ratio_300_avg = PreZBOrderData.net_stra_qty_ratio_300_avg;

                TempZBOrderData.sum_order_vol_300 = 0;
                TempZBOrderData.sum_order_buy_vol_300 = 0;
                TempZBOrderData.sum_order_sell_vol_300 = 0;

                TempZBOrderData.cancel_order_volB = 0;
                TempZBOrderData.cancel_order_volS = 0;
                TempZBOrderData.cancel_order_vol = 0;
                TempZBOrderData.cancel_order_volB_real = 0;
                TempZBOrderData.cancel_order_volS_real = 0;
                TempZBOrderData.cancel_order_vol_real = 0;
                TempZBOrderData.cancel_order_volB_unreal = 0;
                TempZBOrderData.cancel_order_volS_unreal = 0;
                TempZBOrderData.cancel_order_vol_unreal = 0;
                TempZBOrderData.cancel_order_volB_unconscious = 0;
                TempZBOrderData.cancel_order_volS_unconscious = 0;
                TempZBOrderData.cancel_order_vol_unconscious = 0;

                TempZBOrderData.cancel_ratio_300 = 0;
                TempZBOrderData.cancel_buy_ratio_300 = 0;
                TempZBOrderData.cancel_sell_ratio_300 = 0;
                TempZBOrderData.cancel_ratio_300_avg = 0;
                TempZBOrderData.cancel_buy_ratio_300_avg = 0;
                TempZBOrderData.cancel_sell_ratio_300_avg = 0;

                TempZBOrderData.angle_state_trade_order_buy_sell_vol_ratio = 0;
                TempZBOrderData.angle_state_cancel_buy_sell_ratio = 0;

                TempZBOrderData.timeStamp = PreZBOrderData.timeStamp + i + 1;
                ZBOrderDataCbuff[StockId]->add(TempZBOrderData);
            }
            
            CurZborderData.timeStamp = TimeStamp;
            CurZborderData.mTime = mTime;
            CurZborderData.EntrustPrice = PreZBOrderData.EntrustPrice;
            CurZborderData.ZB_Entrustprice = PreZBOrderData.ZB_Entrustprice;
            CurZborderData.trade_price = last_ZB_price[StockId];
            CurZborderData.trade_TWAP_300 = last_TWAP_300[StockId];
            CurZborderData.trade_price_change = last_dprice[StockId];
            CurZborderData.trade_dprice_TWAP_300 = last_dprice_TWAP_300[StockId];
            CurZborderData.trade_abs_dprice_TWAP_300 = last_abs_dprice_TWAP_300[StockId];

            if(order.ordType == 1)
            {
                CurZborderData.EntrustPrice = nPrice;
                CurZborderData.ZB_Entrustprice = nPrice;
                CurZborderData.EntrustPriceChange = nPrice - PreZBOrderData.EntrustPrice;
                if(abs(order.ApplSeqNum - last_order_seqnum[StockId]) <= 10)
                {
                    CurZborderData.stra_num = 1;
                    CurZborderData.stra_qty = nVolume;
                    CurZborderData.stra_Amount = CurAmount;
                }
                if(order.side == 49)
                {
                    if(abs(order.ApplSeqNum - last_buy_order_seqnum[StockId]) <= 10)
                    {
                        CurZborderData.stra_buy_num = 1;
                        CurZborderData.buy_stra_qty = nVolume;
                        CurZborderData.stra_BuyAmount = CurAmount;
                    }
                    CurZborderData.EntrustBuyAmount = CurAmount;
                    CurZborderData.EntrustBuyQty = nVolume;
                    CurZborderData.numB = 1;
                    if(ask_price_1_pre[StockId] > 0)
                    {
                        if(nPrice >= ask_price_1_pre[StockId])
                        {
                            CurZborderData.anxious_volB = nVolume;
                        }
                        else if(nPrice >= bid_price_10_end[StockId])
                        {
                            CurZborderData.willing_volB = nVolume;
                        }
                        else
                        {
                            CurZborderData.iceberg_volB = nVolume;
                        }
                    }
                    else
                    {
                        if(nPrice >= bid_price_1_pre[StockId])
                        {
                            CurZborderData.anxious_volB = nVolume;
                        }
                        else if(nPrice >= bid_price_10_end[StockId])
                        {
                            CurZborderData.willing_volB = nVolume;
                        }
                        else
                        {
                            CurZborderData.iceberg_volB = nVolume;
                        }
                    }

                    if(bid_price_1_pre[StockId] > 0)
                    {
                        if(nPrice * 1.0 < bid_price_1_pre[StockId] * 0.99)
                        {
                            CurZborderData.further_precent1_volB = nVolume;
                        }
                    }
                }
                else
                {
                    if(abs(order.ApplSeqNum - last_sell_order_seqnum[StockId]) <= 10)
                    {
                        CurZborderData.stra_sell_num = 1;
                        CurZborderData.sell_stra_qty = nVolume;
                        CurZborderData.stra_SellAmount = CurAmount;
                    }
                    CurZborderData.EntrustSellAmount = CurAmount;
                    CurZborderData.EntrustSellQty = nVolume;
                    CurZborderData.numS = 1;
                    if(bid_price_1_pre[StockId] > 0)
                    {
                        if(nPrice <= bid_price_1_pre[StockId])
                        {
                            CurZborderData.anxious_volS = nVolume;
                        }
                        else if(nPrice <= ask_price_10_end[StockId])
                        {
                            CurZborderData.willing_volS = nVolume;
                        }
                        else
                        {
                            CurZborderData.iceberg_volS = nVolume;
                        }
                    }
                    else
                    {
                        if(nPrice <= ask_price_1_pre[StockId])
                        {
                            CurZborderData.anxious_volS = nVolume;
                        }
                        else if(nPrice <= ask_price_10_end[StockId])
                        {
                            CurZborderData.willing_volS = nVolume;
                        }
                        else
                        {
                            CurZborderData.iceberg_volS = nVolume;
                        }
                    }

                    if(ask_price_1_pre[StockId] > 0)
                    {
                        if(nPrice * 1.0 > ask_price_1_pre[StockId] * 1.01)
                        {
                            CurZborderData.further_precent1_volS = nVolume;
                        }
                    }
                }
                CurZborderData.EntrustQty = nVolume;
            }
            else
            {
                CurZborderData.cancel_order_vol = nVolume;
                if(order.side == 49)
                {
                    CurZborderData.cancel_order_volB = nVolume;
                    if(move_300_factor_last[StockId] > 0.0015)
                    {
                        CurZborderData.cancel_order_vol_real = nVolume;
                        CurZborderData.cancel_order_volB_real = nVolume;
                    }
                    else if(move_300_factor_last[StockId] < -0.0015)
                    {
                        CurZborderData.cancel_order_vol_unreal = nVolume;
                        CurZborderData.cancel_order_volB_unreal = nVolume;
                    }
                    else
                    {
                        CurZborderData.cancel_order_vol_unconscious = nVolume;
                        CurZborderData.cancel_order_volB_unconscious = nVolume;
                    }
                }
                else
                {
                    CurZborderData.cancel_order_volS = nVolume;
                    if(move_300_factor_last[StockId] > 0.0015)
                    {
                        CurZborderData.cancel_order_vol_unreal = nVolume;
                        CurZborderData.cancel_order_volS_unreal = nVolume;
                    }
                    else if(move_300_factor_last[StockId] < -0.0015)
                    {
                        CurZborderData.cancel_order_vol_real = nVolume;
                        CurZborderData.cancel_order_volS_real = nVolume;
                    }
                    else
                    {
                        CurZborderData.cancel_order_vol_unconscious = nVolume;
                        CurZborderData.cancel_order_volS_unconscious = nVolume;
                    }
                }
            }
            ZBOrderDataCbuff[StockId]->add(CurZborderData);
        }
    }

}

void StrategySample::handle_start(){
    
}

void StrategySample::handle_stop(){
    
}

void StrategySample::handle_timer(){
    
}

void StrategySample::registerTimer(){
    
}

void StrategySample::runTrader(){
    
}

void StrategySample::join(){
    
}

void StrategySample::initialLog(){
    
}

void StrategySample::runNewCombo(){
    
}

void init_env() {}



