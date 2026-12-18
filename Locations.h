#ifndef LOCATIONS_H
#define LOCATIONS_H

#include <iostream>
#include <string>
using namespace std;

struct Location {
    int lid;
    string code;

    Location(int id = 0, string c = "") : lid(id), code(c) {}
};

struct LocationStats {
    int totalRequests;
    int nrCount;
    int srCount;
    int urCount;
    int completedCount;
    int cancelledCount;

    LocationStats()
        : totalRequests(0),
          nrCount(0),
          srCount(0),
          urCount(0),
          completedCount(0),
          cancelledCount(0) {}
};

class LocArr {
private:
    Location* arr;
    LocationStats* stats;
    int capacity;

    void copyFrom(const LocArr& other);

public:
    LocArr(int L = 0);
    LocArr(const LocArr& other);
    LocArr& operator=(const LocArr& other);
    ~LocArr();

    bool loadFromStream(istream& in);

    bool isValidID(int lid) const;
    bool setLocation(int lid, const string& code);
    bool getLocation(int lid, Location& outLoc) const;
    string getLocationCode(int lid) const;
    int getCount() const;

    void recordRequest(int lid, const string& reqType);
    void recordCompleted(int lid);
    void recordCancelled(int lid);
    LocationStats getStats(int lid) const;
    void resetStats();

    void print() const;
    void printStats(ostream& out) const;
};

#endif