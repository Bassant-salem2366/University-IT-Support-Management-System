#include "ProblemConfig.h"

void ProblemConfigArr::copyFrom(const ProblemConfigArr& other) {
    capacity = other.capacity;
    if (capacity == 0) {
        arr = nullptr;
        return;
    }
    arr = new ProblemConfig[capacity + 1];
    for (int i = 1; i <= capacity; i++) {
        arr[i] = other.arr[i];
    }
}

ProblemConfigArr::ProblemConfigArr(int K)
    : arr(nullptr), capacity(K > 0 ? K : 0) {
    if (capacity > 0) {
        arr = new ProblemConfig[capacity + 1];
    }
}

ProblemConfigArr::ProblemConfigArr(const ProblemConfigArr& other)
    : arr(nullptr), capacity(0) {
    copyFrom(other);
}

ProblemConfigArr& ProblemConfigArr::operator=(const ProblemConfigArr& other) {
    if (this == &other) {
        return *this;
    }
    ProblemConfigArr tmp(other);
    std::swap(arr, tmp.arr);
    std::swap(capacity, tmp.capacity);
    return *this;
}

ProblemConfigArr::~ProblemConfigArr() {
    delete[] arr;
}

bool ProblemConfigArr::loadFromStream(std::istream& in) {
    int count = 0;
    if (!(in >> count) || count < 0) {
        return false;
    }

    ProblemConfig* next = count > 0 ? new ProblemConfig[count + 1] : nullptr;
    for (int i = 1; i <= count; i++) {
        char cat = 0;
        int dur = 0;
        if (!(in >> cat >> dur) || (cat != 'B' && cat != 'H') || dur <= 0) {
            delete[] next;
            return false;
        }
        next[i] = ProblemConfig(i, cat, dur);
    }

    delete[] arr;
    arr = next;
    capacity = count;
    return true;
}

bool ProblemConfigArr::isValidPC(int pc) const {
    return arr != nullptr && pc >= 1 && pc <= capacity;
}

bool ProblemConfigArr::setProblem(int pc, char category, int duration) {
    if (!isValidPC(pc) || (category != 'B' && category != 'H') || duration <= 0) {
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
    return isValidPC(pc) ? arr[pc].category : '?';
}

int ProblemConfigArr::getDuration(int pc) const {
    return isValidPC(pc) ? arr[pc].duration : -1;
}

int ProblemConfigArr::getCount() const {
    return capacity;
}

bool ProblemConfigArr::isCategoryValidForTicket(int pc, const std::string& reqType) const {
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
    std::cout << "  Problem Configuration Indexed Array (K = " << capacity << "):\n";
    for (int i = 1; i <= capacity; i++) {
        std::cout << "    PC [" << arr[i].pc << "] -> Category: " << arr[i].category
                  << " | Duration: " << arr[i].duration << " min\n";
    }
}
