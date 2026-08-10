#include "BootstrapEngine.h"
#include "GroupManager.h"
#include "Stock.h"

#include <cassert>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>

using namespace fre;

namespace {

Stock makeSyntheticStock(int id, double surprisePct, int eventWindow) {
    Stock stock;
    stock.setTicker("SYN" + std::to_string(id));
    stock.setSector("Synthetic Sector");
    stock.setSurprisePct(surprisePct);

    const double dailyReturn = surprisePct * 0.0001;
    Vector prices(1, 100.0);
    for (int day = 0; day < 2 * eventWindow; ++day) {
        prices.push_back(prices.back() * std::exp(dailyReturn));
    }

    Vector marketReturns(2 * eventWindow, 0.0);
    stock.setadjClosePrices(prices);
    stock.setValidate(true);
    stock.calculateAbnormalReturns(marketReturns.begin());
    return stock;
}

}  // namespace

int main() {
    std::srand(42);

    const int eventWindow = 3;
    std::map<std::string, Stock> stocks;
    for (int id = 0; id < 15; ++id) {
        const double surprisePct = 7.0 - id;
        Stock stock = makeSyntheticStock(id, surprisePct, eventWindow);
        stocks[stock.getTicker()] = stock;
    }

    GroupManager groups(stocks);
    groups.partition();

    BootstrapEngine engine(&groups, eventWindow, 4, 20);
    engine.runSimulation();

    const Vector beatCAAR = engine.GetAvgCAAR("Beat");
    const Vector meetCAAR = engine.GetAvgCAAR("Meet");
    const Vector missCAAR = engine.GetAvgCAAR("Miss");

    assert(beatCAAR.size() == static_cast<std::size_t>(2 * eventWindow));
    assert(meetCAAR.size() == beatCAAR.size());
    assert(missCAAR.size() == beatCAAR.size());
    assert(beatCAAR.back() > meetCAAR.back());
    assert(meetCAAR.back() > missCAAR.back());

    std::cout << "Bootstrap engine synthetic-data test passed.\n";
    return 0;
}
