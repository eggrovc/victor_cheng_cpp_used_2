#ifndef PROJ2_H
#define PROJ2_H

using namespace std;
#include <fstream>
#include <chrono>
#include <string>
#include <sstream>
#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include <utility>
#include <vector>
#include <cmath>
#include <algorithm>

class Proj2{

    public:

        void fileExecute(const string& file);
        void selfLoad();
        void printCoords();
        void run(ofstream& outFile);
        void bruteForceRun(ofstream& outFile);

        double minCoords(int left, int right);
        double medianLineMin(int left, int right, double medianX, double leftRightMin);

        
    private: 

        // read file or pushback coords
        vector<pair<int, int>> coords;
        int point1 = -1;
        int point2 = -1;

};


#endif