# victor_cheng_cpp_used_2

# Brute Force Method

## Algorithm description:

    The brute force method will basically just check every single possible distance point available and output the minimal Euclidean distance between two pairs of coordinates.

    Time Complexity: O(n^2)


## Major codes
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

## Running results 
    Options 1-2:
        0 1 1.41421

        Execution Time: 597590 microseconds.

        0 1 1.41421

        Execution Time: 588929 microseconds.

    Options 2-3:
        2814 2815 2

        Execution Time: 525774 microseconds.

        2798 2799 2

        Execution Time: 523798 microseconds.

# Divide and Conquer Method

## Algorithm description:

    The divide and conquer method will sort the x coordinates of all the pairs of coords and split the array that holds them all at the medians. Then it will find the minimum Euclidean distance of 2 pairs of coordinates on both the left and right side. Then sorting the coordinates using the y coord we can use the minimum / 2, to see if there are any 2 pairs of coordinates on each side of the median that may be smaller than our current min distance. This is done recursively through both sides until the minimum is found. 

    Time Complexity: O(n log n)


## Major codes
    # Recursively fine the minimums
    int median = left + (right - left) / 2;
    double medianX = coords[median].first;

    double leftSideMin = minCoords(left, median);
    double rightSideMin = minCoords(median + 1, right);

    double leftRightMin = min(leftSideMin, rightSideMin);
    double medianMin = medianLineMin(left, right, medianX, leftRightMin);

    // Checks around the median line
    for (int i = 0; i < (int)midLineCoords.size(); i++) {
        for (int j = i + 1; j < (int)midLineCoords.size() && (midLineCoords[j].second - midLineCoords[i].second) < minDist; j++) {

            double dx = midLineCoords[i].first - midLineCoords[j].first;
            double dy = midLineCoords[i].second - midLineCoords[j].second;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist < minDist) {
                minDist = dist;

            }
        }

## Running results 
    Options 1-2:
        0 1 1.41421

        Execution Time: 4457 microseconds.

        0 1 1.41421

        Execution Time: 4685 microseconds.

    Options 2-3:
        2814 2815 2

        Execution Time: 4521 microseconds.

        2798 2799 2

        Execution Time: 4188 microseconds.

### TODO: To use the different coordinate input methods, you need to uncomment out the different options in project2.cpp from lines 22-46. To use an input file, format the file exactly like it was given to us in the example, and in main.cpp switch the comments in lines 19 and 20 and switch from comment and uncomment lines 18, 35, 36 in the Makefile.

        




