#include "proj2.h"


// cmd, output file, input
int main(int argc, char* argv[]) {

    Proj2 dnc;
    if (argc > 2) {

        dnc.fileExecute(argv[1]);

    } else {
        dnc.selfLoad();

    }


    ofstream outFile;

    outFile.open(argv[1]);
    // outFile.open(argv[2]);

    // dnc.printCoords();

    auto start = chrono::high_resolution_clock::now();

    dnc.bruteForceRun(outFile);

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    outFile << "Execution Time: " << duration.count() << " microseconds." << endl << endl << endl;

    start = chrono::high_resolution_clock::now();
    dnc.run(outFile);
    end = chrono::high_resolution_clock::now();
    duration = chrono::duration_cast<chrono::microseconds>(end - start);
    outFile << "Execution Time: " << duration.count() << " microseconds." << endl;

    return 0;
}