/*
Edit history:

11-20-2025: 
    Iris Liu: Implemented functions ReadEarningsCSV, AddSectorInfo, and CreateStocksMap
11-21-2025:
    Charon Tang: Implemented function AddAdjPrice
                 Put everything under namespace fre
11-22-2025:
    Iris Liu: Implemented the test function TestMap

*/

#include "DataLoader.h"
#include "CurlLoader.h"
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include "curl/curl.h"

using namespace std;

/*
Reads Russell3000EarningsAnnouncements.csv
Creates a Stock object for each stock and fills in ticker, estimate,
reported earnings, surprse, surprise %, announcement date, and period ending
Stores Stock objects in a map with stock ticker as the key
*/
namespace fre {
    void ReadEarningsCSV(map<string, Stock>& stockMap, const string& filename) {
        ifstream file(filename);
        string line;
        getline(file, line); // Skip header

        // Reads file line by line
        while (getline(file, line)) {
            stringstream ss(line);
            string ticker, date, periodEnding, estStr, repStr, surpriseStr, surprisePctStr;

            getline(ss, ticker, ',');
            getline(ss, date, ',');
            getline(ss, periodEnding, ',');
            getline(ss, estStr, ',');
            getline(ss, repStr, ',');
            getline(ss, surpriseStr, ',');
            getline(ss, surprisePctStr, ',');

            if (ticker.empty() || date.empty() || periodEnding.empty() ||
                estStr.empty() || repStr.empty() ||
                surpriseStr.empty() || surprisePctStr.empty()) {
                continue;
            }

            Stock stock;
            stock.setTicker(ticker);
            stock.setAnnounceDate(date);
            stock.setPeriodEnding(periodEnding);
            stock.setEstimate(stod(estStr));
            stock.setReported(stod(repStr));
            stock.setSurprise(stod(surpriseStr));
            stock.setSurprisePct(stod(surprisePctStr));
            stockMap[ticker] = stock;
        }
    }

    // Adds sector information to each Stock object in the stock map
    // by matching stock tickers from iShares-Russell-3000-ETF_fund.csv
    void AddSectorInfo(map<string, Stock>& stockMap, const string& filename) {
        ifstream file(filename);
        string line;
        getline(file, line); // Skip header

        while (getline(file, line)) {
            stringstream ss(line);
            string ticker, name, sector;
            getline(ss, ticker, ',');
            getline(ss, name, ',');
            getline(ss, sector, ',');

            // Only update if ticker exists
            map<string, Stock>::iterator it = stockMap.find(ticker);
            if (it != stockMap.end()) it->second.setSector(sector);
        }
    }


    // function for getting the adjusted price for each stock
    void AddAdjPrice(map<string, Stock>& stockMap, int N){

        // open the curl_global, when using it only open and cleanup once
        string api_token_file = "api_token.txt";
        string url_common = "https://eodhistoricaldata.com/api/eod/";
        vector<string> AllBusinessDate;
        allbusinessdate(AllBusinessDate);
        vector<string> AllDate;
        alldate(AllDate);
        vector<string> StartEndDate;
        // set a overallProgress
        int totalTasks = stockMap.size();   // 总共需要下载几次
        int finishedTasks = 0;               // 已完成次数
        // interate all the stock inside
        CURL * handle;
        curl_global_init(CURL_GLOBAL_ALL); // open the curl for all price getting
        handle = curl_easy_init();
        for (map<string, Stock>::iterator it = stockMap.begin(); it != stockMap.end(); it++) {
            string ticker = it->first;
            // get start date and end_date for the formula 
            string announce_date = it->second.getannounceDate();
            GetStartEndDate(AllBusinessDate, AllDate, StartEndDate, &(it->second), N);
            // GetStartEndDate(AllBusinessDate, AllDate, StartEndDate, announce_date, N);
            Vector AdjVector;
            CurlAdjPrice(api_token_file, url_common, StartEndDate[0], StartEndDate[1], ticker, AdjVector, handle);
            if (AdjVector.size() == (size_t)(2*N+1)){
                it->second.setadjClosePrices(AdjVector);
                it->second.setValidate(1);
            }
            // very time finish
            finishedTasks++;
            printOverallProgress(finishedTasks, totalTasks);
        }
        curl_easy_cleanup(handle);
        curl_global_cleanup();
    }

    void printOverallProgress(int finished, int total) {
        double progress = double(finished) / total;
        int barWidth = 50;

        cout << "\rOverall progress: [";
        int pos = progress * barWidth;
        for (int i = 0; i < barWidth; ++i)
            std::cout << (i < pos ? "#" : (i == pos ? ">" : " "));
    
        std::cout << "] " << int(progress * 100) << "%";
        std::cout.flush();
    }

    // Wrapper function that calls ReadEarningsCSV and AddSectorInfo to read earnings and sector CSVs
    // Returns a fully populated map<string, Stock> 
    map<string, Stock> CreateStocksMap(const string& earningsCSV, const string& sectorCSV) {
        map<string, Stock> stockMap;
        ReadEarningsCSV(stockMap, earningsCSV);
        AddSectorInfo(stockMap, sectorCSV);
        return stockMap;
    }

    // Test map with only one stock
    map<string, Stock> TestMap() {
        Stock stock;
        // stock.setTicker("WEN");
        // stock.setAnnounceDate("2025-05-02");

        stock.setTicker("WERN");
        stock.setAnnounceDate("2025-04-29");
        // stock.setIdx(103); 
        // Vector price = {
        //     12.451, 12.4705, 12.2659, 12.1782, 12.1684,
        //     12.2269, 12.1977, 11.5644, 11.4572, 11.808, 11.6911
        // };
        // stock.setadjClosePrices(price);
        
        map<string, Stock> allStocks;
        allStocks[stock.getTicker()] = stock;
        return allStocks;
    }
}