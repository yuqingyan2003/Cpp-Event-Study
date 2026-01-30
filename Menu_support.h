#pragma once
#include <map>
#include <string>
#include "Stock.h"

using namespace std;

namespace fre {
    void PrintMenu(int& choose);
    void GetsingleStock(map<string, Stock> &allStocks);
    string cleanString(const string& s);
}