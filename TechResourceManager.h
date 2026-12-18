#ifndef TECH_RESOURCE_MANAGER_H
#define TECH_RESOURCE_MANAGER_H

#include "ActiveTechQueue.h"
#include "Locations.h"
#include "ProblemConfig.h"
#include "Technician.h"
#include <iostream>
#include <string>

class TechResourceManager {
private:
    LocArr locations;
    ProblemConfigArr problems;
    ActiveTechQueue activeQueue;

    // 1-indexed: [1..stCount] are ST, [stCount+1..totalTechs] are GT.
    Technician* technicians;
    int stCount;
    int gtCount;
    int totalTechs;

    void copyTechnicians(const TechResourceManager& other);
    void initTechnicians(int st, int gt);
    int countAvailableInRange(int start, int end) const;
    int firstAvailableInRange(int start, int end) const;
    void releaseTechnician(int techID, int busyDelta, Technician& outTech);

public:
    TechResourceManager();
    TechResourceManager(const TechResourceManager& other);
    TechResourceManager& operator=(const TechResourceManager& other);
    ~TechResourceManager();

    bool loadSystemSetup(std::istream& in);

    int getServiceDuration(int pc) const;
    bool isValidCategoryForTicket(int pc, const std::string& reqType) const;

    int countAvailableST() const;
    int countAvailableGT() const;
    int getSmallestAvailableST() const;
    int getSmallestAvailableGT() const;
    bool allTechniciansAvailable() const;

    bool assignTicket(
        const std::string& reqType,
        int rid,
        int lid,
        int pc,
        int currentTime,
        int& outTechID,
        int& outAT,
        int& outST,
        int& outFT
    );

    bool hasDueCompletion(int currentTime) const;
    bool completeNextDue(int currentTime, Technician& completedTech);

    bool cancelActiveNR(int rid, int currentTime, Technician& releasedTech);

    int getSTCount() const;
    int getGTCount() const;
    int getTotalTechCount() const;
    int getTechBusyTime(int techID) const;
    int getTotalBusyTime() const;
    double getAverageBusyTime() const;
    double getAverageUtilization(int totalSimTime) const;
    void printBusyStats(std::ostream& out, int totalSimTime) const;

    void recordLocationRequest(int lid, const std::string& reqType);
    void recordLocationCompleted(int lid);
    void recordLocationCancelled(int lid);
    void printLocationStats(std::ostream& out) const;

    const LocArr& getLocations() const;
    const ProblemConfigArr& getProblemConfigs() const;
    const ActiveTechQueue& getActiveQueue() const;
    void printInteractiveWorkingState() const;
};

#endif
