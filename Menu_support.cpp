#include "Stock.h"
#include "Menu_support.h"
#include <iostream>
#include <map>
using namespace std;

namespace fre {
    // Helper function to clean ticker string
    string cleanString(const string& s) {
        string result;
        for (char c : s) {
            if (isalpha(c)) result += toupper(c);
        }
        return result;
    }
    
    void PrintMenu(int &choose){
        cout << "1. Retrieve 2N+1 days of historical price data for all stocks "<< endl;
        cout << "2. Pull information for one stock"<< endl;
        cout << "3. Show expected AAR, AAR-STD, expected CAAR and CAAR-STD for one group"<< endl;
        cout << "4. Use gnuplot to display the chart for the expected CAAR of all three groups using X11 "<< endl;
        cout << "5. Exit the project"<< endl;
        cout << "Your Choose : "; 
        cin >> choose;
    }
    
    void GetsingleStock(map<string, Stock> &allStocks){
        string ticker;
        while (true) {
        cout<< "Enter the ticker to search (or type 'EXIT' to return to menu):";
        cin >> ticker;
        // get a good looking ticker 
        
        string cleaned_ticker = cleanString(ticker);

        // Check for exit condition
        if (cleaned_ticker == "EXIT" || cleaned_ticker == "QUIT" || cleaned_ticker == "exit" || cleaned_ticker == "quit") {
                cout << "Returning to Main Menu..." << endl;
                break; // exit loop
            }

        if (allStocks.find(cleaned_ticker) != allStocks.end()) {
            cout << "The ticker: " << cleaned_ticker << " is found."<< endl;
            allStocks[cleaned_ticker].print();   
        } else {
            cout << "This ticker is not existed!" << endl;
        }
        }
    }
}