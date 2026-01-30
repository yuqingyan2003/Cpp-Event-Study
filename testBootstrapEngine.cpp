#include "DataLoader.h"
#include "Stock.h"
#include "Market.h"
#include "BootstrapEngine_version2.h"
#include <iostream>
#include <map>
using namespace std;
using namespace fre;

int main() {
    int N = 60; // testing purpose

    // Map containing all stocks
    map<string, Stock> allStocks = CreateStocksMap("Russell3000EarningsAnnouncements.csv", "iShares-Russell-3000-ETF_fund.csv");
    // Map containing only one stock
    map<string, Stock> oneStock = TestMap();

    // AddAdjPrice(allStocks, N);
    AddAdjPrice(oneStock, N);

    Market IWV; 

    // Stock stock = allStocks["WERN"];
    Stock stock = oneStock["WERN"];
    vector<double> IWVreturn = IWV.getIWVreturn(stock.getIdx(), N);
    Vector AR = stock.getAbnormalReturns();
    Vector CR = stock.getCumulativeReturns();
    
    
    // test BootstrapEngine
    AddAdjPrice(allStocks, N);
    
    GroupManager gm(allStocks);
    gm.partition();  // 把 allStocks 按 group 分成 beat/meet/miss
    int B = 40; // number of bootstrap iterations
    int sampleSize = 30; // number of stocks sampled in each group
    BootstrapEngine engine(&gm, N, B, sampleSize);
    engine.runSimulation();
 
    engine.displayResults();  
    // name = beatGroup/meetGroup/missGroup/allGroups
    // default = allGroups
    string name = "beatGroup";
    engine.displayResults(cout,"beatGroup");



    //cout << "AR: " << endl << AR <<  endl;
    //cout << "Cumulative Daily Returns: " << endl << CR;
    // stock.print();
    //cout << "Number of stocks loaded: " << oneStock.size() << endl;
    return 0;
}