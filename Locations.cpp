#include "Locations.h"

using namespace std;

void LocArr::copyFrom(const LocArr& other) {
    capacity = other.capacity;
    if (capacity > 0) {
        arr = new Location[capacity + 1];
        stats = new LocationStats[capacity + 1];
        for (int i = 1; i <= capacity; i++) {
            arr[i] = other.arr[i];
            stats[i] = other.stats[i];
        }
    } else {
        arr = nullptr;
        stats = nullptr;
    }
}

LocArr::LocArr(int L) : arr(nullptr), stats(nullptr), capacity(L > 0 ? L : 0) {
    if (capacity > 0) {
        arr = new Location[capacity + 1];
        stats = new LocationStats[capacity + 1];
    }
}

LocArr::LocArr(const LocArr& other) : arr(nullptr), stats(nullptr), capacity(0) {
    copyFrom(other);
}

LocArr& LocArr::operator=(const LocArr& other) {
    if (this != &other) {
        delete[] arr;
        delete[] stats;
        copyFrom(other);
    }
    return *this;
}

LocArr::~LocArr() {
    delete[] arr;
    delete[] stats;
}

bool LocArr::loadFromStream(istream& in) {
    int L = 0;
    if (!(in >> L) || L < 0) {
        return false;
    }

    delete[] arr;
    delete[] stats;
    capacity = L;
    if (capacity > 0) {
        arr = new Location[capacity + 1];
        stats = new LocationStats[capacity + 1];
    } else {
        arr = nullptr;
        stats = nullptr;
    }

    for (int i = 1; i <= capacity; i++) {
        string code;
        if (!(in >> code)) {
            return false;
        }
        setLocation(i, code);
    }
    return true;
}

bool LocArr::isValidID(int lid) const {
    return (arr != nullptr && lid >= 1 && lid <= capacity);
}

bool LocArr::setLocation(int lid, const string& code) {
    if (!isValidID(lid) || code.empty()) {
        return false;
    }
    arr[lid] = Location(lid, code);
    return true;
}

bool LocArr::getLocation(int lid, Location& outLoc) const {
    if (!isValidID(lid)) {
        return false;
    }
    outLoc = arr[lid];
    return true;
}

string LocArr::getLocationCode(int lid) const {
    if (!isValidID(lid)) {
        return "INVALID_LID";
    }
    return arr[lid].code;
}

int LocArr::getCount() const {
    return capacity;
}

void LocArr::recordRequest(int lid, const string& reqType) {
    if (!isValidID(lid)) {
        return;
    }
    stats[lid].totalRequests++;
    if (reqType == "NR") {
        stats[lid].nrCount++;
    } else if (reqType == "SR") {
        stats[lid].srCount++;
    } else if (reqType == "UR") {
        stats[lid].urCount++;
    }
}

void LocArr::recordCompleted(int lid) {
    if (!isValidID(lid)) {
        return;
    }
    stats[lid].completedCount++;
}

void LocArr::recordCancelled(int lid) {
    if (!isValidID(lid)) {
        return;
    }
    stats[lid].cancelledCount++;
}

LocationStats LocArr::getStats(int lid) const {
    if (!isValidID(lid)) {
        return LocationStats();
    }
    return stats[lid];
}

void LocArr::resetStats() {
    if (stats == nullptr) {
        return;
    }
    for (int i = 1; i <= capacity; i++) {
        stats[i] = LocationStats();
    }
}

void LocArr::print() const {
    cout << "  Locations Indexed Array (L = " << capacity << "):" << endl;
    for (int i = 1; i <= capacity; i++) {
        cout << "    Index [" << arr[i].lid << "] -> " << arr[i].code << endl;
    }
}

void LocArr::printStats(ostream& out) const {
    out << "Location statistics:" << endl;
    for (int i = 1; i <= capacity; i++) {
        const LocationStats& s = stats[i];
        out << "  " << arr[i].code << " (LID " << arr[i].lid << "): "
            << "Requests: " << s.totalRequests
            << " [NR: " << s.nrCount
            << ", SR: " << s.srCount
            << ", UR: " << s.urCount << "]"
            << " | Completed: " << s.completedCount
            << " | Cancelled: " << s.cancelledCount << endl;
    }
}