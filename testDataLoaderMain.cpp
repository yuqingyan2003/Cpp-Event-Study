#include "DataLoader.h"
#include "Stock.h"
#include "Market.h"
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>
using namespace std;
using namespace fre;

int main() {
    int N = 60; // testing purpose

    // Map containing all stocks
    map<string, Stock> allStocks = CreateStocksMap("Russell3000EarningsAnnouncements.csv",
    "iShares-Russell-3000-ETF_fund.csv");

    AddAdjPrice(allStocks, N);

    // Test map containing only one stock

    // map<string, Stock> oneStock = TestMap();
    // AddAdjPrice(oneStock, N);

    Market IWV; 

    // Calculate ARs for all valid stocks
    int count = 0;
    for (auto it = allStocks.begin(); it != allStocks.end(); it++) {
        if (it->second.getValidate()) {

            it->second.calculateAbnormalReturns(IWV.getIWVreturn(it->second.getIdx(), N));
            // Test code below 
            // See if ARs are calculated correctly
            cout << it->second.getAbnormalReturns().size() << " ";
            count ++;
        }
    }
    cout << "Count: " << count << endl;

    N = 30;
    count = 0;

    AddAdjPrice(allStocks, N);
    for (auto it = allStocks.begin(); it != allStocks.end(); it++) {
        if (it->second.getValidate()) {

            it->second.calculateAbnormalReturns(IWV.getIWVreturn(it->second.getIdx(), N));
            // Test code below 
            // See if ARs are calculated correctly
            cout << it->second.getAbnormalReturns().size() << " ";
            count ++;
        }
    }
    cout << "Count: " << count << endl;
    // for (auto it = oneStock.begin(); it != oneStock.end(); it++) {
    //     if (it->second.getValidate()) {

    //         it->second.calculateAbnormalReturns(IWV.getIWVreturn(it->second.getIdx(), N));
    //         // Test code below 
    //         // See if ARs are calculated correctly
    //         cout << it->second.getTicker() << " " << it->second.getIdx() << " " << it->second.getAbnormalReturns().size();
    //         cout << it->second.getAbnormalReturns();
    //         cout << endl;

    //         it->second.print();
    //         cout << endl;
    //     }
    // }

    // N = 30;
    // AddAdjPrice(oneStock, N);
    // for (auto it = oneStock.begin(); it != oneStock.end(); it++) {
    //     if (it->second.getValidate()) {

    //         it->second.calculateAbnormalReturns(IWV.getIWVreturn(it->second.getIdx(), N));
    //         // Test code below 
    //         // See if ARs are calculated correctly
    //         cout << it->second.getTicker() << " " << it->second.getIdx() << " " << it->second.getAbnormalReturns().size();
    //         cout << it->second.getAbnormalReturns();
    //         cout << endl;

    //         it->second.print();
    //     }
    // }
}

/*
Compile and run:
    g++ -std=c++11 testDataLoaderMain.cpp DataLoader.cpp Stock.cpp CurlLoader.cpp Matrix.cpp Market.cpp -o main -lcurl
    ./main
*/
