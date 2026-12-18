#include <iostream>
#include <limits>
#include <string>
#include "Scheduler.h"
using namespace std;
int main() {
    string filename;
    cout << "Enter input file name (default: 01_official.txt): ";
    getline(cin, filename);
    if (filename.empty()) {
        filename = "01_official.txt";
    }
    int mode = 0;
    cout << "Select Simulation Mode:\n";
    cout << "  1. Interactive Mode (show system status every minute)\n";
    cout << "  2. Silent Mode (no per-minute details during simulation)\n";
    cout << "Choice (1 or 2): ";
    while (!(cin >> mode) || (mode != 1 && mode != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout <<"Invalid choice. Enter 1 or 2: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    Scheduler scheduler;
    if (!scheduler.loadFromFile(filename)) {
        cerr<<"Error: Could not load input file '"<<filename<< "'."<<endl;
        return 1;
    }
    bool interactiveMode=(mode==1);
    scheduler.runSimulation(interactiveMode,cout);
    return 0;
}