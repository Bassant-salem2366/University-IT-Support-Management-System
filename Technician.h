#ifndef TECHNICIAN_H
#define TECHNICIAN_H

#include <string>
using namespace std;

struct Technician {
    int TechnID;
    int assRID;
    int finTime;
    int busyT;
    int assTime;
    int startTime;
    int assLID;
    int assPC;
    string type;        
    string assReqType;  
    bool isBusy;

    Technician(int tid = 0, string t = "GT", int rid = -1, int ft = -1)
        : TechnID(tid),
          assRID(rid),
          finTime(ft),
          busyT(0),
          assTime(-1),
          startTime(-1),
          assLID(-1),
          assPC(-1),
          type(t),
          assReqType(""),
          isBusy(rid != -1) {}

    bool operator<(const Technician& other) const {
        if (finTime != other.finTime) {
            return finTime < other.finTime;
        }
        return TechnID < other.TechnID;
    }
};

#endif