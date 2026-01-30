#include "BootstrapEngine.h"
#include "Matrix.h"
#include "GroupManager.h"
#include "Stock.h"
#include <vector>
#include <cstdlib>   // for std::rand, std::srand
#include <ctime>  // for std::time
#include <stdexcept>
#include <iostream> 
#include <iomanip>


namespace fre {
    BootstrapEngine::BootstrapEngine(GroupManager* mgr,
                                 int N_,
                                 int sampleSize_,
                                 int B_):groupMgr(mgr), N(N_),sampleSize(sampleSize_),B(B_)
    {
        if (groupMgr == nullptr) {
            throw std::runtime_error(
                "Error from BootstrapEngine constructor: groupMgr is null.");
        }
        // initialize 3 groups × 4 stats
        resultsMatrix.resize(3, std::vector<Vector>(4));
    }


    // Compute AAR_t for ONE bootstrap sample.
    // "sample" is a list of Stock* in this sample.

    Vector BootstrapEngine::computeAARForSample(const vector<Stock*>& sample, int N)
    {
        int length = 2 * N;
        Vector aar(length, 0.0);

        if (sample.empty()) return aar;

        for (std::size_t i = 0; i < sample.size(); ++i) {
            Stock* stock = sample[i];
            if (!stock) continue;

            const Vector& ar = stock->getAbnormalReturns();
            int arSize = static_cast<int>(ar.size());

            for (int t = 0; t < length && t < arSize; ++t) {
                aar[t] += ar[t];
            }
        }

        double m = static_cast<double>(sample.size());
        for (int t = 0; t < length; ++t) {
            aar[t] /= m;
        }
        return aar;
    }


    // Compute CAAR_t from AAR_t.
    // Input: AAR vector.
    // Output: CAAR vector with the same length.
    Vector BootstrapEngine::computeCAARFromAAR(const Vector& aar) 
    {
        Vector caar(aar.size(), 0.0);
        if (aar.empty()) return caar;

        caar[0] = aar[0];
        for (std::size_t t = 1; t < aar.size(); ++t) {
            caar[t] = caar[t - 1] + aar[t];
        }
        return caar;
    }

    // Getters for specific group results
    int BootstrapEngine::GetGroupIndex(const std::string& groupType) const
    {
        if (groupType == "Beat" || groupType == "beat") return 0;
        if (groupType == "Meet" || groupType == "meet") return 1;
        if (groupType == "Miss" || groupType == "miss") return 2;
        return -1;
    }


    // Run the full bootstrap simulation.
    void BootstrapEngine::runSimulation()
    {
        // 3 group × (AAR, CAAR) total 6 matrices to hold bootstrap samples.
        Matrix beatAARSamples, beatCAARSamples;
        Matrix meetAARSamples, meetCAARSamples;
        Matrix missAARSamples, missCAARSamples;

        beatAARSamples.reserve(B);
        beatCAARSamples.reserve(B);
        meetAARSamples.reserve(B);
        meetCAARSamples.reserve(B);
        missAARSamples.reserve(B);
        missCAARSamples.reserve(B);

        std::vector<Stock*> beatSample, meetSample, missSample;

        for (int b = 0; b < B; ++b) 
        {
            beatSample.clear();
            meetSample.clear();
            missSample.clear();

            // Sampling logic delegated to GroupManager:
            groupMgr->sampleStocks(beatSample, meetSample, missSample, sampleSize);

            // ---- Beat Group ----
            {
                Vector aar = computeAARForSample(beatSample, N);
                if (!aar.empty()) {
                    Vector caar = computeCAARFromAAR(aar);
                    beatAARSamples.push_back(aar);
                    beatCAARSamples.push_back(caar);
                }
            }

            // ---- Meet Group ----
            {
                Vector aar = computeAARForSample(meetSample, N);
                if (!aar.empty()) {
                    Vector caar = computeCAARFromAAR(aar);
                    meetAARSamples.push_back(aar);
                    meetCAARSamples.push_back(caar);
                }
            }

            // ---- Miss Group ----
            {
                Vector aar = computeAARForSample(missSample, N);
                if (!aar.empty()) {
                    Vector caar = computeCAARFromAAR(aar);
                    missAARSamples.push_back(aar);
                    missCAARSamples.push_back(caar);
                }
            }
        }

        cout << "Sampling complete:" << endl;
        cout << "  Beat sample: " << beatSample.size() << " stocks" << endl;
        cout << "  Meet sample: " << meetSample.size() << " stocks" << endl;
        cout << "  Miss sample: " << missSample.size() << " stocks" << endl;


        // Fill resultsMatrix[3][4]
        // Beat row (0)
        if (!beatAARSamples.empty()) {
            resultsMatrix[0][0] = calcMean(beatAARSamples);     // Avg_AAR
            resultsMatrix[0][1] = calcStdDev(beatAARSamples);   // Std_AAR
            resultsMatrix[0][2] = calcMean(beatCAARSamples);    // Avg_CAAR
            resultsMatrix[0][3] = calcStdDev(beatCAARSamples);  // Std_CAAR
        } else {
            // If no samples, clear the vectors
            resultsMatrix[0][0].clear();
            resultsMatrix[0][1].clear();
            resultsMatrix[0][2].clear();
            resultsMatrix[0][3].clear();
        }

        // Meet row (1)
        if (!meetAARSamples.empty()) {
            resultsMatrix[1][0] = calcMean(meetAARSamples);     // Avg_AAR
            resultsMatrix[1][1] = calcStdDev(meetAARSamples);   // Std_AAR
            resultsMatrix[1][2] = calcMean(meetCAARSamples);    // Avg_CAAR
            resultsMatrix[1][3] = calcStdDev(meetCAARSamples);  // Std_CAAR
        } else {
            resultsMatrix[1][0].clear();
            resultsMatrix[1][1].clear();
            resultsMatrix[1][2].clear();
            resultsMatrix[1][3].clear();
        }

        // Miss row (2)
        if (!missAARSamples.empty()) {
            resultsMatrix[2][0] = calcMean(missAARSamples);     // Avg_AAR
            resultsMatrix[2][1] = calcStdDev(missAARSamples);   // Std_AAR
            resultsMatrix[2][2] = calcMean(missCAARSamples);    // Avg_CAAR
            resultsMatrix[2][3] = calcStdDev(missCAARSamples);  // Std_CAAR
        } else {
            resultsMatrix[2][0].clear();
            resultsMatrix[2][1].clear();
            resultsMatrix[2][2].clear();
            resultsMatrix[2][3].clear();
        }
    }


    Vector BootstrapEngine::GetAvgAAR(const std::string& group) const
    {
        int idx = GetGroupIndex(group);
        if (idx < 0 || idx >= static_cast<int>(resultsMatrix.size()))
            return Vector();
        return resultsMatrix[idx][0];
    }

    Vector BootstrapEngine::GetStdAAR(const std::string& group) const
    {
        int idx = GetGroupIndex(group);
        if (idx < 0 || idx >= static_cast<int>(resultsMatrix.size()))
            return Vector();
        return resultsMatrix[idx][1];
    }

    Vector BootstrapEngine::GetAvgCAAR(const std::string& group) const
    {
        int idx = GetGroupIndex(group);
        if (idx < 0 || idx >= static_cast<int>(resultsMatrix.size()))
            return Vector();
        return resultsMatrix[idx][2];
    }

    Vector BootstrapEngine::GetStdCAAR(const std::string& group) const
    {
        int idx = GetGroupIndex(group);
        if (idx < 0 || idx >= static_cast<int>(resultsMatrix.size()))
            return Vector();
        return resultsMatrix[idx][3];
    }



    void BootstrapEngine::DisplayResults(int groupIndex) const
    {
        static const std::vector<std::string> groupNames  = {"Beat", "Meet", "Miss"};
        static const std::vector<std::string> metricNames = {
            "Avg_AAR", "Std_AAR", "Avg_CAAR", "Std_CAAR"
        };

        if (groupIndex < 0 || groupIndex >= static_cast<int>(resultsMatrix.size())) {
            std::cout << "Invalid group index. Use 0 (Beat), 1 (Meet), or 2 (Miss).\n";
            return;
        }

        std::cout << "\n========== [" << groupNames[groupIndex] << " Group] ==========\n";
        std::cout << std::fixed << std::setprecision(5);

        for (std::size_t metricIdx = 0; metricIdx < resultsMatrix[groupIndex].size(); ++metricIdx) {

            const Vector& vec = resultsMatrix[groupIndex][metricIdx];

            std::cout << "  " << metricNames[metricIdx]
                    << " (size=" << vec.size() << "): \n";

            if (vec.empty()) {
                std::cout << "[No data]\n";
                continue;
            }

            int itemsPerLine = 8;
            for (std::size_t i = 0; i < vec.size(); ++i) {

            // at the start of each line
            if (i % itemsPerLine == 0) {
                std::cout << "    "; 
            }

            std::cout << std::setw(10) << vec[i] << " ";

            // at the end of each line
            if ((i + 1) % itemsPerLine == 0 || i == vec.size() - 1) {
                std::cout << "\n";
            }
        }
            std::cout << "\n";
        }
        std::cout << "========================================\n";
    }


}