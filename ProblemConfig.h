#ifndef PROBLEM_CONFIG_H
#define PROBLEM_CONFIG_H

#include <iostream>
#include <string>

struct ProblemConfig {
    int pc;
    char category;
    int duration;

    ProblemConfig(int code = 0, char cat = 'B', int dur = 0)
        : pc(code), category(cat), duration(dur) {}
};

// 1-indexed array: valid problem codes are 1..capacity.
class ProblemConfigArr {
private:
    ProblemConfig* arr;
    int capacity;

    void copyFrom(const ProblemConfigArr& other);

public:
    explicit ProblemConfigArr(int K = 0);
    ProblemConfigArr(const ProblemConfigArr& other);
    ProblemConfigArr& operator=(const ProblemConfigArr& other);
    ~ProblemConfigArr();

    bool loadFromStream(std::istream& in);

    bool isValidPC(int pc) const;
    bool setProblem(int pc, char category, int duration);
    bool getProblem(int pc, ProblemConfig& outCfg) const;
    char getCategory(int pc) const;
    int getDuration(int pc) const;
    int getCount() const;

    bool isCategoryValidForTicket(int pc, const std::string& reqType) const;

    void print() const;
};

#endif
