#include "Locations.h"
#include <utility>

void LocArr::copyFrom(const LocArr& other) {
    capacity = other.capacity;
    if (capacity == 0) {
        arr = nullptr;
        stats = nullptr;
        return;
    }
    arr = new Location[capacity + 1];
    stats = new LocationStats[capacity + 1];
    for (int i = 1; i <= capacity; i++) {
        arr[i] = other.arr[i];
        stats[i] = other.stats[i];
    }
}

LocArr::LocArr(int L)
    : arr(nullptr), stats(nullptr), capacity(L > 0 ? L : 0) {
    if (capacity > 0) {
        arr = new Location[capacity + 1];
        stats = new LocationStats[capacity + 1];
    }
}

LocArr::LocArr(const LocArr& other)
    : arr(nullptr), stats(nullptr), capacity(0) {
    copyFrom(other);
}

LocArr& LocArr::operator=(const LocArr& other) {
    if (this == &other) {
        return *this;
    }
    LocArr tmp(other);
    std::swap(arr, tmp.arr);
    std::swap(stats, tmp.stats);
    std::swap(capacity, tmp.capacity);
    return *this;
}

LocArr::~LocArr() {
    delete[] arr;
    delete[] stats;
}

bool LocArr::loadFromStream(std::istream& in) {
    int count = 0;
    if (!(in >> count) || count < 0) {
        return false;
    }

    Location* nextArr = count > 0 ? new Location[count + 1] : nullptr;
    LocationStats* nextStats = count > 0 ? new LocationStats[count + 1] : nullptr;
    for (int i = 1; i <= count; i++) {
        std::string code;
        if (!(in >> code) || code.empty()) {
            delete[] nextArr;
            delete[] nextStats;
            return false;
        }
        nextArr[i] = Location(i, std::move(code));
    }

    delete[] arr;
    delete[] stats;
    arr = nextArr;
    stats = nextStats;
    capacity = count;
    return true;
}

bool LocArr::isValidID(int lid) const {
    return arr != nullptr && lid >= 1 && lid <= capacity;
}

bool LocArr::setLocation(int lid, const std::string& code) {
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

std::string LocArr::getLocationCode(int lid) const {
    return isValidID(lid) ? arr[lid].code : "INVALID_LID";
}

int LocArr::getCount() const {
    return capacity;
}

void LocArr::recordRequest(int lid, const std::string& reqType) {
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
    if (isValidID(lid)) {
        stats[lid].completedCount++;
    }
}

void LocArr::recordCancelled(int lid) {
    if (isValidID(lid)) {
        stats[lid].cancelledCount++;
    }
}

LocationStats LocArr::getStats(int lid) const {
    return isValidID(lid) ? stats[lid] : LocationStats();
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
    std::cout << "  Locations Indexed Array (L = " << capacity << "):\n";
    for (int i = 1; i <= capacity; i++) {
        std::cout << "    Index [" << arr[i].lid << "] -> " << arr[i].code << '\n';
    }
}

void LocArr::printStats(std::ostream& out) const {
    out << "Location statistics:\n";
    for (int i = 1; i <= capacity; i++) {
        const LocationStats& s = stats[i];
        out << "  " << arr[i].code << " (LID " << arr[i].lid << "): "
            << "Requests: " << s.totalRequests
            << " [NR: " << s.nrCount
            << ", SR: " << s.srCount
            << ", UR: " << s.urCount << "]"
            << " | Completed: " << s.completedCount
            << " | Cancelled: " << s.cancelledCount << '\n';
    }
}
