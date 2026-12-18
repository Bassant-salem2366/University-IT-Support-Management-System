#ifndef PROBLEM_CONFIG_H
#define PROBLEM_CONFIG_H

#include <iostream>
#include <string>
using namespace std;

struct ProblemConfig {
    int pc;
    char category;  // 'B' (Basic) or 'H' (Hardware)
    int duration;

    ProblemConfig(int code = 0, char cat = 'B', int dur = 0)
        : pc(code), category(cat), duration(dur) {}
};

class ProblemConfigArr {
private:
    ProblemConfig* arr;
    int capacity;

public:
    ProblemConfigArr(int K = 0);
    ProblemConfigArr(const ProblemConfigArr& other);
    ProblemConfigArr& operator=(const ProblemConfigArr& other);
    ~ProblemConfigArr();

    bool loadFromStream(istream& in);

    bool isValidPC(int pc) const;
    bool setProblem(int pc, char category, int duration);
    bool getProblem(int pc, ProblemConfig& outCfg) const;
    char getCategory(int pc) const;
    int getDuration(int pc) const;
    int getCount() const;

    bool isCategoryValidForTicket(int pc, const string& reqType) const;

    void print() const;
};

#endif