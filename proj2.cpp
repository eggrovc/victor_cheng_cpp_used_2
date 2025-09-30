#include "proj2.h"

void Proj2::fileExecute(const string& file){
    ifstream currFile(file);
    string currLine;

     while (getline(currFile, currLine)) {
        if (currLine.empty()) {
            continue;
        }
    
        stringstream line(currLine);
        int x, y;
        line >> x >> y;

        this->coords.push_back({x,y});
     }
}

void Proj2::selfLoad() {
    
    // // Option 1
    // int n = 10000; 

    // for(int i=0; i<n; i++) {
    //     this->coords.push_back({n-i, n-i});
    // }

    // // Option 2
    // int n = 10000; 
    // for (int i=0; i<n; i++) {
    //     this->coords.push_back({i*i, i*i}); 
    // }

    // // Option 3
    // for (int x = 1; x <= 19999; x += 2) {
    //     int y = int(sqrt(9999*9999 - ((x - 10000)*(x - 10000))));
    //     this->coords.push_back({x, y});
    // }

    // Option 4
    for (int x = 0; x >= -20000; x -= 2) {
        int y = int(sqrt(10000*10000 - ((x + 10000)*(x + 10000))));
        
        this->coords.push_back({x, y});
    }

}

void Proj2::printCoords(){
    for (int i = 0; i < (int)this->coords.size(); i++) {
        cout << "(" << this->coords[i].first << ", " << this->coords[i].second << ")" << endl;
    }

}

void Proj2::run(ofstream& outFile) {
    sort(this->coords.begin(), this->coords.end());

    double minDist = minCoords(0, this->coords.size() - 1);

    outFile << "// Recursive Method: " << endl;
    outFile << this->point1<< " " << this->point2 << " " << minDist << endl << endl;

}

double Proj2::minCoords(int left, int right) {
    int n = right - left + 1;

    if (n == 2) {
        double dx = coords[left].first - coords[right].first;
        double dy = coords[left].second - coords[right].second;

        return sqrt(dx * dx + dy * dy);
    } else if (n == 3) {
        double dis1 = sqrt(((coords[left].first - coords[left+1].first) * (coords[left].first - coords[left+1].first)) + 
                        ((coords[left].second - coords[left+1].second) * (coords[left].second - coords[left+1].second)));

        double dis2 = sqrt(((coords[left].first - coords[right].first) * (coords[left].first - coords[right].first)) + 
                        ((coords[left].second - coords[right].second) * (coords[left].second - coords[right].second)));

        double dis3 = sqrt(((coords[left+1].first - coords[right].first) * (coords[left+1].first - coords[right].first)) + 
                        ((coords[left+1].second - coords[right].second) * (coords[left+1].second - coords[right].second)));                

        return min(dis1, min(dis2, dis3));
    }

    int median = left + (right - left) / 2;
    double medianX = coords[median].first;

    double leftSideMin = minCoords(left, median);
    double rightSideMin = minCoords(median + 1, right);

    double leftRightMin = min(leftSideMin, rightSideMin);
    double medianMin = medianLineMin(left, right, medianX, leftRightMin);

    return min(leftRightMin, medianMin);
}

double Proj2::medianLineMin(int left, int right, double medianX, double leftRightMin) {
    vector<pair<int, int>> midLineCoords;

    for (int i = left; i <= right; i++) {
        if (abs(coords[i].first - medianX) < leftRightMin) {
            midLineCoords.push_back(this->coords[i]);
        }
    }

    sort(midLineCoords.begin(), midLineCoords.end(), 
         [](const pair<int,int>& a, const pair<int,int>& b) {
             return a.second < b.second;
         }
    );

    double minDist = leftRightMin;
    
    for (int i = 0; i < (int)midLineCoords.size(); i++) {
        for (int j = i + 1; j < (int)midLineCoords.size() && (midLineCoords[j].second - midLineCoords[i].second) < minDist; j++) {

            double dx = midLineCoords[i].first - midLineCoords[j].first;
            double dy = midLineCoords[i].second - midLineCoords[j].second;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist < minDist) {
                minDist = dist;

            }
        }


    }

    return minDist;

}

void Proj2::bruteForceRun(ofstream& outFile) {
    if ((int)coords.size() < 2) {
        cout << "Not enough values" << endl;
        return;
    }

    double minDist = 1000000000000;

    for (int i = 0; i < (int)this->coords.size(); i++) {
        for (int j = i + 1; j < (int)this->coords.size(); j++) {
            double dx = coords[i].first - coords[j].first;
            double dy = coords[i].second - coords[j].second;

            double dist = sqrt(dx * dx + dy * dy);

            if (dist < minDist) {
                minDist = dist;
                this->point1 = i;  
                this->point2 = j;
            }
        }
    }

    outFile << "// Brute Force Method: " << endl;
    outFile << point1 << " " << point2 << " " << minDist << endl << endl;
 
}