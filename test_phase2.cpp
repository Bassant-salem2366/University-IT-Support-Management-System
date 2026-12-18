#include "TechResourceManager.h"
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

int main() {
    std::cout << "=== Test 1: Official Sample Input (01_official.txt) ===\n";
    std::ifstream fin("01_official.txt");
    if (!fin.is_open()) {
        std::cerr << "Error: Could not open 01_official.txt\n";
        return 1;
    }

    TechResourceManager mgr;
    assert(mgr.loadSystemSetup(fin));
    assert(mgr.getLocations().getCount() == 3);
    assert(mgr.getProblemConfigs().getCount() == 3);
    assert(mgr.getSTCount() == 1);
    assert(mgr.getGTCount() == 2);
    assert(mgr.getTotalTechCount() == 3);

    int reqCount = 0;
    fin >> reqCount;
    for (int i = 0; i < reqCount; i++) {
        std::string type;
        int qt = 0, rid = 0, lid = 0, pc = 0, pr = 0;
        fin >> type >> qt >> rid >> lid >> pc;
        if (type == "UR") {
            fin >> pr;
        }
        mgr.recordLocationRequest(lid, type);
    }

    int tid = 0, at = 0, st = 0, ft = 0;
    assert(mgr.assignTicket("UR", 3, 3, 1, 1, tid, at, st, ft));
    assert(tid == 2 && at == 1 && st == 1 && ft == 4);

    assert(mgr.assignTicket("SR", 2, 2, 3, 1, tid, at, st, ft));
    assert(tid == 1 && at == 1 && st == 1 && ft == 6);

    assert(mgr.assignTicket("NR", 1, 1, 1, 1, tid, at, st, ft));
    assert(tid == 3 && at == 1 && st == 1 && ft == 4);

    std::cout << "\n-- Interactive Snapshot at Minute 2 --\n";
    mgr.printInteractiveWorkingState();

    mgr.recordLocationCancelled(2);

    Technician done;
    int completedCount = 0;
    while (mgr.completeNextDue(4, done)) {
        mgr.recordLocationCompleted(done.assLID);
        std::cout << "Completed at t=4: " << done.assReqType << " " << done.assRID
                  << " by " << done.type << " " << done.TechnID << '\n';
        completedCount++;
    }
    assert(completedCount == 2);

    assert(mgr.completeNextDue(6, done));
    mgr.recordLocationCompleted(done.assLID);
    std::cout << "Completed at t=6: " << done.assReqType << " " << done.assRID
              << " by " << done.type << " " << done.TechnID << '\n';
    assert(mgr.allTechniciansAvailable());

    std::cout << "\n-- Phase 2 Statistics Output --\n";
    mgr.printBusyStats(std::cout, 6);
    std::cout << '\n';
    mgr.printLocationStats(std::cout);

    assert(mgr.getTechBusyTime(1) == 5);
    assert(mgr.getTechBusyTime(2) == 3);
    assert(mgr.getTechBusyTime(3) == 3);
    assert(mgr.getTotalBusyTime() == 11);
    assert(std::fabs(mgr.getAverageBusyTime() - (11.0 / 3.0)) < 1e-6);
    assert(std::fabs(mgr.getAverageUtilization(6) - (1100.0 / 18.0)) < 1e-6);

    std::cout << "\n=== Test 2: Cancel Active NR During Service ===\n";
    assert(mgr.assignTicket("NR", 50, 1, 2, 10, tid, at, st, ft));
    assert(tid == 2 && ft == 14);
    assert(mgr.countAvailableGT() == 1);

    Technician released;
    assert(mgr.cancelActiveNR(50, 12, released));
    assert(released.TechnID == 2 && released.assRID == 50);
    assert(mgr.getTechBusyTime(2) == 5);
    assert(mgr.countAvailableGT() == 2);
    assert(mgr.allTechniciansAvailable());

    assert(mgr.assignTicket("SR", 60, 2, 3, 12, tid, at, st, ft));
    assert(!mgr.cancelActiveNR(60, 13, released));
    assert(!mgr.allTechniciansAvailable());

    std::cout << "ALL PHASE 2 TESTS PASSED!\n";
    return 0;
}
