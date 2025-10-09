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

    Options 3-4:
        2814 2815 2

        Execution Time: 525774 microseconds.

        2798 2799 2

        Execution Time: 523798 microseconds.

# Divide and Conquer Method

## Algorithm description:
    The divide and conquer method will put all my pairs of coordinates in a vector and sort them by their x values in O(nlogn) then recursively find the two smallest distances that are on each side of the median line or half my vector. Which will have a recurrence time complexity of T(n) = 2T(n/2) because it splits the problems into halves and solves both sides. Then it will try to find if there is any distance that is smaller than my current smallest that cross each other through the median line. 

    It will find the coordinates on both sides of the median line that are no larger than the smallest current distance on both sides and put them in another vector. This is done in O(n). This new vector will be sorted by their y value coordinates instead this time, also in O(nlogn). Then it basically looks through the new vector to see if there are any pairs of coords with smaller distances that my current one, and only if they cross the median line and within distance of my current smallest distance which is done in O(n), and if a new smallest distance is found it just returns and prints that. 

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

    Options 3-4:
        2814 2815 2

        Execution Time: 4521 microseconds.

        2798 2799 2

        Execution Time: 4188 microseconds.

### TODO: To use the different coordinate input methods, you need to uncomment out the different options in project2.cpp from lines 22-46. To use an input file, format the file exactly like it was given to us in the example, and in main.cpp switch the comments in lines 19 and 20 and switch from comment and uncomment lines 18, 35, 36 in the Makefile.

        




