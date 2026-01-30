/*
Edit history:

11-22-2025:
    Iris Liu: Implemented default constructor and getIWVreturn
*/

#include "Market.h"
#include <cmath>

namespace fre {
    Market::Market() {

        // Fill IWV
        const string api_token_file = "api_token.txt";
        const string url_common = "https://eodhistoricaldata.com/api/eod/";
        CURL * handle;
        curl_global_init(CURL_GLOBAL_ALL); // open the curl for all price getting
        handle = curl_easy_init();
        CurlAdjPrice(api_token_file, url_common, "2024-12-02", "2025-10-30", "IWV", IWV, handle);
        curl_easy_cleanup(handle);
        curl_global_cleanup();
        
        // Fill dailyReturn
        for (size_t i = 0; i + 1 < IWV.size(); ++i) {
            if (IWV[i] <= 0) {
                dailyReturn.push_back(NAN);
            } else {
                dailyReturn.push_back(log(IWV[i + 1] / IWV[i]));
            }
        }
    }

    Vector::const_iterator Market::getIWVreturn(int idx, int N) {
        Vector IWVWindow;
        const int size = dailyReturn.size();
        if (size == 0) {
            throw runtime_error("IWV data is empty");
        }

        const int startIdx = (idx - N) + 1; // day -N daily return not used
        const int endIdx = idx + N;
        if (startIdx < 0 || endIdx >= size) {
            throw out_of_range("Requested IWV slice exceeds available range");
        }

        Vector::const_iterator startIt = dailyReturn.begin() + startIdx;
        
        return startIt;
    }
}
