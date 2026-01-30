#pragma once

#include <vector>
#include "GroupManager.h"
#include "Matrix.h"
#include "Stock.h"
#include <ostream>
#include <string>


namespace fre {
using namespace std;
/*
Assumes that each Stock already has price / return data inside.
The engine only does:
    1) Random sampling of stocks within each group (beat / meet / miss).
    2) Calls event-study helper functions to compute CAAR for that sample.
    3) Repeats this B times (bootstrap).
    4) Computes the average CAAR and CAAR standard deviation for each group.
*/
    class BootstrapEngine {
    private:
        // Pointer to the GroupManager which owns all stock groups.
        GroupManager* groupMgr;
        int N;   // Event window.
        int sampleSize; // number of stocks sampled in each group
        int B;  // Number of bootstrap iterations.

        int GetGroupIndex(const std::string& groupType) const;

        // resultsMatrix[groupIndex][metricIndex]
        // groupIndex: 0=Beat, 1=Meet, 2=Miss
        // metricIndex: 0=Avg_AAR, 1=Std_AAR, 2=Avg_CAAR, 3=Std_CAAR
        std::vector<std::vector<Vector>> resultsMatrix;


    public:
        // the group manager, the event window N, and the number of bootstrap iterations B.
        BootstrapEngine(GroupManager* mgr,int N_,int sampleSize_ ,int B_ );
        
        ~BootstrapEngine() {}

        Vector computeAARForSample(const vector<Stock*>& sample, int N);
        Vector computeCAARFromAAR(const Vector& aar);


        void runSimulation();


        // Getters: used later for printing results or plotting with gnuplot.
        Vector GetAvgAAR(const std::string& group) const;
        Vector GetStdAAR(const std::string& group) const;
        Vector GetAvgCAAR(const std::string& group) const;
        Vector GetStdCAAR(const std::string& group) const;

        void DisplayResults(int groupIndex) const;

        const std::vector<std::vector<Vector>>& GetResultsMatrix() const { return resultsMatrix; }


    };

}