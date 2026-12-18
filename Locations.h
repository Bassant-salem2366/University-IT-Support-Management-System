#ifndef LOCATIONS_H
#define LOCATIONS_H

#include <iostream>
#include <string>

struct Location {
    int lid;
    std::string code;

    Location(int id = 0, std::string c = "") : lid(id), code(std::move(c)) {}
};

struct LocationStats {
    int totalRequests = 0;
    int nrCount = 0;
    int srCount = 0;
    int urCount = 0;
    int completedCount = 0;
    int cancelledCount = 0;
};

// 1-indexed array: valid location IDs are 1..capacity.
class LocArr {
private:
    Location* arr;
    LocationStats* stats;
    int capacity;

    void copyFrom(const LocArr& other);

public:
    explicit LocArr(int L = 0);
    LocArr(const LocArr& other);
    LocArr& operator=(const LocArr& other);
    ~LocArr();

    bool loadFromStream(std::istream& in);

    bool isValidID(int lid) const;
    bool setLocation(int lid, const std::string& code);
    bool getLocation(int lid, Location& outLoc) const;
    std::string getLocationCode(int lid) const;
    int getCount() const;

    void recordRequest(int lid, const std::string& reqType);
    void recordCompleted(int lid);
    void recordCancelled(int lid);
    LocationStats getStats(int lid) const;
    void resetStats();

    void print() const;
    void printStats(std::ostream& out) const;
};

#endif
