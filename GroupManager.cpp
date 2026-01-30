#include "GroupManager.h"
#include "Stock.h"
#include <algorithm>
#include <map>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

namespace fre {

    void GroupManager::partition() {
        // Clear previous results
        beatStocks.clear();
        meetStocks.clear();
        missStocks.clear();

        // Step1 (Sort): Classify stocks by sector, then sort each sector by SurprisePct descending
        map<string, vector<Stock*>> sectorMap;
        
        // Group stocks by sector using iterator
        for (map<string, Stock>::iterator it = allStocks->begin(); it != allStocks->end(); ++it) {
            Stock* stock = &(it->second);
            
            // Skip if stock is not validated
            if (!stock->getValidate()) {
                continue;
            }
            
            string sector = stock->getSector();
            sectorMap[sector].push_back(stock);
        }

        // Sort each sector by SurprisePct in descending order
        for (map<string, vector<Stock*>>::iterator it = sectorMap.begin(); it != sectorMap.end(); ++it) {
            vector<Stock*>& stocks = it->second;
            sort(stocks.begin(), stocks.end(), 
                [](Stock* a, Stock* b) {
                    return a->getSurprisePct() > b->getSurprisePct();
                });
        }

        // Step2 (Cut): Calculate the total number of stocks in each sector and remove the top and bottom 2%
        // Step3 (Split): Divide the remaining stocks into three groups: Beat, Meet, Miss
        for (map<string, vector<Stock*>>::iterator it = sectorMap.begin(); it != sectorMap.end(); ++it) {
            string sector = it->first;
            vector<Stock*>& stocks = it->second;
            int totalCount = stocks.size();

            if (totalCount == 0) continue;

            // Calculate how many to remove from each end (2%)
            int removeCount = static_cast<int>(ceil(totalCount * 0.02));
            
            // Calculate valid range
            int startIdx = removeCount;
            int endIdx = totalCount - removeCount;
            int validCount = endIdx - startIdx;

            if (validCount <= 0) {
                // If sector too small, skip trimming
                startIdx = 0;
                endIdx = totalCount;
                validCount = totalCount;
            }

            // Mark outliers (top 2% and bottom 2% that are excluded)
            for (int i = 0; i < startIdx; i++) {
                stocks[i]->setGroup("Outlier - Top 2%");
            }
            for (int i = endIdx; i < totalCount; i++) {
                stocks[i]->setGroup("Outlier - Bottom 2%");
            }

            // Split the remaining stocks into three groups
            // Beat: top 1/3, Meet: middle 1/3, Miss: bottom 1/3
            int groupSize = validCount / 3;
            int beatEnd = startIdx + groupSize;
            int meetEnd = beatEnd + groupSize;

            // Assign to Beat group (highest SurprisePct after removing outliers)
            for (int i = startIdx; i < beatEnd && i < endIdx; i++) {
                stocks[i]->setGroup("Beat");
                beatStocks.push_back(stocks[i]);
            }

            // Assign to Meet group (middle SurprisePct)
            for (int i = beatEnd; i < meetEnd && i < endIdx; i++) {
                stocks[i]->setGroup("Meet");
                meetStocks.push_back(stocks[i]);
            }

            // Assign to Miss group (lowest SurprisePct)
            for (int i = meetEnd; i < endIdx; i++) {
                stocks[i]->setGroup("Miss");
                missStocks.push_back(stocks[i]);
            }
        }

        cout << "Partition complete:" << endl;
        cout << "  Beat group: " << beatStocks.size() << " stocks" << endl;
        cout << "  Meet group: " << meetStocks.size() << " stocks" << endl;
        cout << "  Miss group: " << missStocks.size() << " stocks" << endl;
    }
    void GroupManager::sampleStocks(vector<Stock*>& beatSample, 
                                    vector<Stock*>& meetSample, 
                                    vector<Stock*>& missSample, 
                                    int sampleSize) {
        // Clear output vectors
        beatSample.clear();
        meetSample.clear();
        missSample.clear();

        // Normalize sample size to avoid signed/unsigned mismatches
        // 这里beatStocks.size()是size_t类型 （无符号整数 (size_t，即 unsigned)）
        // 直接和int类型的sampleSize比较会有警告
        size_t requested;
        if (sampleSize < 0) {
            requested = 0;
        } else {
            requested = static_cast<size_t>(sampleSize);
        }

        // Sample from Beat group
        if (beatStocks.size() >= requested) {
            vector<Stock*> tempBeat = beatStocks;
            random_shuffle(tempBeat.begin(), tempBeat.end());
            beatSample.assign(tempBeat.begin(), tempBeat.begin() + requested);
        } else {
            cout << "Warning: Beat group has only " << beatStocks.size() 
                 << " stocks, less than requested " << sampleSize << endl;
            beatSample = beatStocks;
        }

        // Sample from Meet group
        if (meetStocks.size() >= requested) {
            vector<Stock*> tempMeet = meetStocks;
            random_shuffle(tempMeet.begin(), tempMeet.end());
            meetSample.assign(tempMeet.begin(), tempMeet.begin() + requested);
        } else {
            cout << "Warning: Meet group has only " << meetStocks.size() 
                 << " stocks, less than requested " << sampleSize << endl;
            meetSample = meetStocks;
        }

        // Sample from Miss group
        if (missStocks.size() >= requested) {
            vector<Stock*> tempMiss = missStocks;
            random_shuffle(tempMiss.begin(), tempMiss.end());
            missSample.assign(tempMiss.begin(), tempMiss.begin() + requested);
        } else {
            cout << "Warning: Miss group has only " << missStocks.size() 
                 << " stocks, less than requested " << sampleSize << endl;
            missSample = missStocks;
        }
    }

}

