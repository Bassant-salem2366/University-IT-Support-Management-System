#ifndef ACTIVE_TECH_QUEUE_H
#define ACTIVE_TECH_QUEUE_H

#include "PriorityQueue.h"
#include "Technician.h"
#include <iostream>

class LocArr;
class ProblemConfigArr;

class ActiveTechQueue : public PriorityQueue<Technician> {
public:
    ActiveTechQueue(int initialCap = 16);

    bool findByRID(int rid, Technician& foundTech) const;
    bool removeByRID(int rid, Technician& removedTech);

    bool hasDueCompletion(int currentTime) const;
    bool dequeueDue(int currentTime, Technician& finishedTech);

    void print() const override;
    void printWorkingState(const LocArr& locations, const ProblemConfigArr& problems) const;
};

#endif