#ifndef SCHEDULER_H
#define SCHEDULER_H
#include <iostream>
#include <string>
#include "TechResourceManager.h"
#include "WaitingQueues.h"
struct CancelEvent {
    int time;
    int rid;
    CancelEvent(int t=0, int id=0) :time(t), rid(id) {}
};
class Scheduler {
private:
    TechResourceManager manager;
    WaitingURQueue waitingUR;
    WaitingFIFOQueue waitingSR;
    WaitingFIFOQueue waitingNR;
    Ticket* allRequests;
    int requestCount;
    bool* requestArrived;
    CancelEvent* allCancels;
    int cancelCount;
    bool* cancelProcessed;
    int completedCount;
    int cancelledCount;
    int totalSimTime;
    void freeDynamicData();
    void processCompletions(int currentTime, bool interactive);
    void processArrivals(int currentTime, bool interactive);
    void processCancellations(int currentTime, bool interactive);
    void scheduleTickets(int currentTime, bool interactive);
    void printInteractiveSnapshot(int currentTime) const;
    bool hasPendingArrivals() const;
    bool hasPendingCancels() const;
public:
    Scheduler();
    ~Scheduler();
    bool loadFromFile(const std::string& filename);
    void runSimulation(bool interactiveMode, std::ostream& out=std::cout);
    void printFinalStats(std::ostream& out = std::cout) const;
    int getCompletedCount() const {return completedCount; }
    int getCancelledCount() const {return cancelledCount; }
    int getTotalSimTime() const {return totalSimTime; }
};
#endif