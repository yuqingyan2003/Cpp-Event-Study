#include "DataLoader.h"
#include "Stock.h"
#include "Market.h"
#include "GroupManager.h"
#include "Menu_support.h"
#include "BootstrapEngine.h"
#include "gnuplot.h"
#include <iostream>
#include <map>
using namespace std;
using namespace fre;

int main() {
    srand((unsigned)time(NULL)); // Seed the random number generator
    int N = 30;
    map<string, Stock> allStocks = CreateStocksMap("Russell3000EarningsAnnouncements.csv",
            "iShares-Russell-3000-ETF_fund.csv");
    Market IWV;
    // Find the group of stock
    GroupManager* groupManager = nullptr;
    BootstrapEngine* engine = nullptr;

    cout << "===========================menu==========================="<< endl;
    cout << "Choose your option: "<< endl;
    int choose = 0;
    bool stockget=0;
    while(choose != 5){
        PrintMenu(choose);   // to have the choose first every time
        if(choose == 1){
            if (stockget) {
                cout << "\n[Warning] You have already retrieved data once." << endl;
                cout << "Re-running will recompute everything. Continue? (y/n): ";
                char confirm;
                cin >> confirm;
                if (tolower(static_cast<unsigned char>(confirm)) != 'y') {
                    cout << "Canceled. Back to main menu.\n\n";
                    continue;                    
                }
            }
            // all the function for choose 1
            cout << "Enter N to retrieve 2N+1 days of historical price data for all stock: "; 
            cin >> N;
            while (N < 30 || N > 60) 
            {
                cout << "Invalid N! Please enter a value between 30 and 60: ";
                cin >> N;
            }
            // Map containing all stocks
            AddAdjPrice(allStocks, N);
            
            cout << endl;
            for (map<string, Stock>::iterator it = allStocks.begin(); it != allStocks.end(); ++it) 
            {
                Stock* stock = &(it->second);
                if (!stock->getValidate()) {cout << "Stock " << stock->getTicker() << " data is not validate." << endl;}
            }
            cout << endl;
            
            // Calculate ARs for all valid stocks
            for (map<string, Stock>::iterator it = allStocks.begin(); it != allStocks.end(); it++) {
                if (it->second.getValidate()) {
                    it->second.calculateAbnormalReturns(IWV.getIWVreturn(it->second.getIdx(), N));
                    if (it->second.getAbnormalReturns().empty()) 
                        throw runtime_error("Abnormal returns not calculated successfully. ");
                }
            }
            
            //cout << "Number of stocks loaded: " << oneStock.size() << endl;
            if (groupManager != nullptr) { delete groupManager; groupManager = nullptr; }
            groupManager= new GroupManager(allStocks);
            groupManager->partition();
            
            cout << "ALL Stock historical price data is retrived!"<< endl;
            stockget = 1;
            // Initialize BootstrapEngine
            //cout<<"debug: before new engine"<<endl;
            int sampleSize = 30;
            int B = 40;
            if (engine != nullptr) {delete engine; engine = nullptr;}// Clean up previous instance if any
            engine = new BootstrapEngine(groupManager, N, sampleSize, B);
            //cout<<"debug: before run simulation"<<endl;
            engine->runSimulation();
            //cout<<"debug: after run simulation"<<endl;
            cout << "Bootstrap simulation completed!" << endl;
        }
        else if(choose>= 2 && choose <=4) {
            // check whether the the map exsit
            if(stockget ==0){
                cout<< "Please retrive all the stocks before next action! (Press 1)"<< endl;
                continue;
            }
            else if(choose ==2){
                GetsingleStock(allStocks);
            }
        
            else if(choose == 3){

                while (true) {
                    int groupChoice;
                    cout << "\n========== Display Group Results ==========\n";
                    cout << "Select a group to display results:\n";
                    cout << "  0 - Beat Group\n";
                    cout << "  1 - Meet Group\n";
                    cout << "  2 - Miss Group\n";
                    cout << "  3 - Display ALL Groups\n";
                    cout << "  4 - Back to Main Menu\n";
                    cout << "Enter your choice (0/1/2/3/4): ";
                    cin >> groupChoice;

                    if (groupChoice == 4) {
                        cout << "Returning to Main Menu...\n";
                        break; // exit loop
                    }

                    if (groupChoice >= 0 && groupChoice <= 2) {
                        engine->DisplayResults(groupChoice);
                        break; // suscessful display, exit loop
                    }

                    else if (groupChoice == 3) {
                        cout << "Displaying results for ALL groups:\n";
                        engine->DisplayResults(0);
                        engine->DisplayResults(1);
                        engine->DisplayResults(2);
                        break; // successful display, exit loop
                    }

                    else {
                        // Print error and ask if user wants all
                        cout << "Invalid index. Do you want to display results for ALL groups instead? (y/n): ";
                        char answer;
                        cin >> answer;

                        if (tolower(static_cast<unsigned char>(answer)) == 'y') {

                            engine->DisplayResults(0); // Beat
                            engine->DisplayResults(1); // Meet
                            engine->DisplayResults(2); // Miss
                            break; // successful display, exit loop
                        } 
                        else {
                            // N: reprint menu and ask again
                            cout << "Returning to selection...\n";
                        }
                    }
                }
            }

            else if(choose ==4){
                cout << endl;
                cout << "Plot CAAR curves with gnuplot? (y/n): ";
                char answer = 'n';
                cin >> answer;

                if (tolower(static_cast<unsigned char>(answer)) == 'y' || tolower(static_cast<unsigned char>(answer)) == 'Y') {

                    plotCAARForThreeGroups(engine->GetAvgCAAR("Beat"),
                       engine->GetAvgCAAR("Meet"),
                       engine->GetAvgCAAR("Miss"),
                       N);
                    cout << "Press Enter to return to menu...";
                    cin.get(); // Wait for Enter key
                }   
            }
        }else if(choose == 5){
            continue;
        }else {
            cout << "The number you choose is invalid!"<< endl;
        }
    }

    if(engine != nullptr) {
        delete engine;
        engine = nullptr;
    }
    if(groupManager != nullptr) {
        delete groupManager;
        groupManager = nullptr;
    }
    cout << "Exiting program.\n";
    return 0;

}
/*
Compile and run:
    g++ -std=c++11 MainMain.cpp DataLoader.cpp Stock.cpp CurlLoader.cpp Matrix.cpp Market.cpp Menu_support.cpp GroupManager.cpp -o main -lcurl
    ./main

*/
