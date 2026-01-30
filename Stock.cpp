/*
Edit history:

11-20-2025: 
    Iris Liu: Implemented test function print()
11-21-2025:
    Charon Tang: Modified print()
11-22-2025:
    Iris Liu: Implemented functions calculateDailyReturns, calculateAbnormalReturns, and getAbnormalReturns
              Replaced all vector<double> with Vector
              Modified print()
11-24-2025：
    Iris Liu: Implemented function getCumulativeReturns
              Made changes to calculateDailyReturns and calculateAbnormalReturns to better implement getCumulativeReturns
*/

#include "Stock.h"
#include <iostream>
#include <iomanip>

using namespace std;
namespace fre {
    void Stock::calculateDailyReturns() {

        dailyReturns.clear();
        for (size_t i = 0; i < adjClosePrices.size() - 1; i++) {
            if (adjClosePrices[i] <= 0 || adjClosePrices[i+1] <= 0) 
                validate = 0;
            else 
                dailyReturns.push_back(log(adjClosePrices[i+1] / adjClosePrices[i]));
        }
    }

    void Stock::calculateAbnormalReturns(Vector::const_iterator start) {

        if (!validate) throw runtime_error("Attempted to calculate abnormal returns for an invalid stock.");
        
        calculateDailyReturns();

        if (!validate) return;
        
        abnormalReturns.resize(dailyReturns.size());

        for (size_t i = 0; i < dailyReturns.size(); i++)
        {
            abnormalReturns[i] = dailyReturns[i] - *start;
            start++;
        }

    }

    const Vector& Stock::getAbnormalReturns() {

        if (!validate) throw runtime_error("Attempted to get abnormal returns for an invalid stock.");

        if (abnormalReturns.empty()) {
            throw runtime_error(
                "Abnormal returns have not been calculated. "
                "Call calculateAbnormalReturns() before getAbnormalReturns()."
            );
        }
        return abnormalReturns;
    }

    Vector Stock::getCumulativeReturns() {

        if (!validate) throw runtime_error("Attempted to calculate cumulative returns for an invalid stock.");

        if (dailyReturns.empty()) calculateDailyReturns();
        return cumulativeSum(dailyReturns);
    }
    
    void Stock::print() {
        cout << "Ticker: " << ticker << endl;
        if(validate == 1){
            cout << "Daily Prices" << endl;
            int count = 0;
            for (double x : adjClosePrices) {
                cout << fixed<< setprecision(3)<< x << "  ";
                count++;

            if (count % 5 == 0) {
                cout << endl;   // 每 5 个换行
                }
            }
            cout<< endl;
            
            cout << "Cumulative Daily Returns" << endl;
            Vector CumulativeReturns = getCumulativeReturns();
            count = 0;
            for (double x : CumulativeReturns) {
                cout << fixed<< setprecision(5)<< x << "  ";
                count++;

            if (count % 5 == 0) {
                cout << endl;   // 每 5 个换行
                }
            }
            cout<< endl;
        }else{
            cout<< "This stock has not enough historical prices for 2N+1 !!"<< endl;
            cout << "No Daily Prices and Cumulative Daily Returns can be shown as data missing."<< endl;
        }
        // cout << "Sector: " << sector << endl;
        cout << "Group: " << group << endl;
        cout << "Announcement Date: " << announceDate << endl;
        cout << "Period Ending: " << periodEnding << endl;
        cout << "Estimated: " << estimate << endl;
        cout << "Reported Earnings: " << reported << endl;
        cout << "Surprise: " << surprise << endl;
        cout << "Surprise%: " << surprisePct << endl;
        // cout << "Index: " << date_idx << endl;
        // cout << "AdjClose" << endl;
        // for (double x : adjClosePrices) {
        // cout << x << " ";
        // }
        // cout << endl;
        // cout << endl;
        // cout << "Abnormal returns" << endl;
        // for (double x : abnormalReturns) {
        // cout << x << " ";
        // }
        cout << endl;
    }
}