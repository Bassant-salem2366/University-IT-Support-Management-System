#include "ProblemConfig.h"

using namespace std;

ProblemConfigArr::ProblemConfigArr(int K) : arr(nullptr), capacity(K > 0 ? K : 0) {
    if (capacity > 0) {
        arr = new ProblemConfig[capacity + 1];
    }
}

ProblemConfigArr::ProblemConfigArr(const ProblemConfigArr& other)
    : arr(nullptr), capacity(other.capacity) {
    if (capacity > 0) {
        arr = new ProblemConfig[capacity + 1];
        for (int i = 1; i <= capacity; i++) {
            arr[i] = other.arr[i];
        }
    }
}

ProblemConfigArr& ProblemConfigArr::operator=(const ProblemConfigArr& other) {
    if (this != &other) {
        delete[] arr;
        capacity = other.capacity;
        arr = (capacity > 0) ? new ProblemConfig[capacity + 1] : nullptr;
        for (int i = 1; i <= capacity; i++) {
            arr[i] = other.arr[i];
        }
    }
    return *this;
}

ProblemConfigArr::~ProblemConfigArr() {
    delete[] arr;
}

bool ProblemConfigArr::loadFromStream(istream& in) {
    int K = 0;
    if (!(in >> K) || K < 0) {
        return false;
    }

    delete[] arr;
    capacity = K;
    arr = (capacity > 0) ? new ProblemConfig[capacity + 1] : nullptr;

    for (int i = 1; i <= capacity; i++) {
        char cat;
        int dur;
        if (!(in >> cat >> dur)) {
            return false;
        }
        if (!setProblem(i, cat, dur)) {
            return false;
        }
    }
    return true;
}

bool ProblemConfigArr::isValidPC(int pc) const {
    return (arr != nullptr && pc >= 1 && pc <= capacity);
}

bool ProblemConfigArr::setProblem(int pc, char category, int duration) {
    if (!isValidPC(pc)) {
        return false;
    }
    if (category != 'B' && category != 'H') {
        return false;
    }
    if (duration <= 0) {
        return false;
    }
    arr[pc] = ProblemConfig(pc, category, duration);
    return true;
}

bool ProblemConfigArr::getProblem(int pc, ProblemConfig& outCfg) const {
    if (!isValidPC(pc)) {
        return false;
    }
    outCfg = arr[pc];
    return true;
}

char ProblemConfigArr::getCategory(int pc) const {
    if (!isValidPC(pc)) {
        return '?';
    }
    return arr[pc].category;
}

int ProblemConfigArr::getDuration(int pc) const {
    if (!isValidPC(pc)) {
        return -1;
    }
    return arr[pc].duration;
}

int ProblemConfigArr::getCount() const {
    return capacity;
}

bool ProblemConfigArr::isCategoryValidForTicket(int pc, const string& reqType) const {
    if (!isValidPC(pc)) {
        return false;
    }
    char cat = arr[pc].category;
    if (reqType == "NR" || reqType == "UR") {
        return cat == 'B';
    }
    if (reqType == "SR") {
        return cat == 'H';
    }
    return false;
}

void ProblemConfigArr::print() const {
    cout << "  Problem Configuration Indexed Array (K = " << capacity << "):" << endl;
    for (int i = 1; i <= capacity; i++) {
        cout << "    PC [" << arr[i].pc << "] -> Category: " << arr[i].category
             << " | Duration: " << arr[i].duration << " min" << endl;
    }
}