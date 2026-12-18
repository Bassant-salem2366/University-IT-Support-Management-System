#include "TechResourceManager.h"
#include <iomanip>

using namespace std;

void TechResourceManager::copyTechnicians(const TechResourceManager& other) {
    stCount = other.stCount;
    gtCount = other.gtCount;
    totalTechs = other.totalTechs;
    if (totalTechs > 0) {
        technicians = new Technician[totalTechs + 1];
        for (int i = 1; i <= totalTechs; i++) {
            technicians[i] = other.technicians[i];
        }
    } else {
        technicians = nullptr;
    }
}

void TechResourceManager::initTechnicians(int st, int gt) {
    delete[] technicians;
    stCount = (st > 0) ? st : 0;
    gtCount = (gt > 0) ? gt : 0;
    totalTechs = stCount + gtCount;

    activeQueue.clear();

    if (totalTechs > 0) {
        technicians = new Technician[totalTechs + 1];
        int id = 1;
        for (int i = 0; i < stCount; i++) {
            technicians[id] = Technician(id, "ST", -1, -1);
            id++;
        }
        for (int i = 0; i < gtCount; i++) {
            technicians[id] = Technician(id, "GT", -1, -1);
            id++;
        }
    } else {
        technicians = nullptr;
    }
}

TechResourceManager::TechResourceManager()
    : technicians(nullptr), stCount(0), gtCount(0), totalTechs(0) {}

TechResourceManager::TechResourceManager(const TechResourceManager& other)
    : locations(other.locations),
      problems(other.problems),
      activeQueue(other.activeQueue),
      technicians(nullptr),
      stCount(0),
      gtCount(0),
      totalTechs(0) {
    copyTechnicians(other);
}

TechResourceManager& TechResourceManager::operator=(const TechResourceManager& other) {
    if (this != &other) {
        locations = other.locations;
        problems = other.problems;
        activeQueue = other.activeQueue;
        delete[] technicians;
        copyTechnicians(other);
    }
    return *this;
}

TechResourceManager::~TechResourceManager() {
    delete[] technicians;
}

bool TechResourceManager::loadSystemSetup(istream& in) {
    if (!locations.loadFromStream(in)) {
        return false;
    }
    if (!problems.loadFromStream(in)) {
        return false;
    }
    int st = 0, gt = 0;
    if (!(in >> st >> gt) || st < 0 || gt < 0) {
        return false;
    }
    initTechnicians(st, gt);
    return true;
}

int TechResourceManager::getServiceDuration(int pc) const {
    return problems.getDuration(pc);
}

bool TechResourceManager::isValidCategoryForTicket(int pc, const string& reqType) const {
    return problems.isCategoryValidForTicket(pc, reqType);
}

int TechResourceManager::countAvailableST() const {
    int count = 0;
    for (int i = 1; i <= stCount; i++) {
        if (!technicians[i].isBusy) {
            count++;
        }
    }
    return count;
}

int TechResourceManager::countAvailableGT() const {
    int count = 0;
    for (int i = stCount + 1; i <= totalTechs; i++) {
        if (!technicians[i].isBusy) {
            count++;
        }
    }
    return count;
}

int TechResourceManager::getSmallestAvailableST() const {
    for (int i = 1; i <= stCount; i++) {
        if (!technicians[i].isBusy) {
            return i;
        }
    }
    return -1;
}

int TechResourceManager::getSmallestAvailableGT() const {
    for (int i = stCount + 1; i <= totalTechs; i++) {
        if (!technicians[i].isBusy) {
            return i;
        }
    }
    return -1;
}

bool TechResourceManager::allTechniciansAvailable() const {
    return activeQueue.isEmpty();
}

bool TechResourceManager::assignTicket(
    const string& reqType,
    int rid,
    int lid,
    int pc,
    int currentTime,
    int& outTechID,
    int& outAT,
    int& outST,
    int& outFT
) {
    if (!locations.isValidID(lid) || !problems.isCategoryValidForTicket(pc, reqType)) {
        return false;
    }

    int duration = problems.getDuration(pc);
    if (duration <= 0) {
        return false;
    }

    int chosenID = -1;
    if (reqType == "UR") {
        chosenID = getSmallestAvailableGT();
        if (chosenID == -1) {
            chosenID = getSmallestAvailableST();
        }
    } else if (reqType == "SR") {
        chosenID = getSmallestAvailableST();
    } else if (reqType == "NR") {
        chosenID = getSmallestAvailableGT();
    }

    if (chosenID == -1) {
        return false;
    }

    Technician& tech = technicians[chosenID];
    tech.assRID = rid;
    tech.assLID = lid;
    tech.assPC = pc;
    tech.assReqType = reqType;
    tech.assTime = currentTime;
    tech.startTime = currentTime;
    tech.finTime = currentTime + duration;
    tech.isBusy = true;

    activeQueue.enqueue(tech);

    outTechID = tech.TechnID;
    outAT = tech.assTime;
    outST = tech.startTime;
    outFT = tech.finTime;
    return true;
}

bool TechResourceManager::hasDueCompletion(int currentTime) const {
    return activeQueue.hasDueCompletion(currentTime);
}

bool TechResourceManager::completeNextDue(int currentTime, Technician& completedTech) {
    Technician popped;
    if (!activeQueue.dequeueDue(currentTime, popped)) {
        return false;
    }

    completedTech = popped;

    if (popped.TechnID >= 1 && popped.TechnID <= totalTechs) {
        Technician& tech = technicians[popped.TechnID];
        int busyInterval = popped.finTime - popped.startTime;
        if (busyInterval > 0) {
            tech.busyT += busyInterval;
        }
        completedTech.busyT = tech.busyT;

        tech.assRID = -1;
        tech.assLID = -1;
        tech.assPC = -1;
        tech.assReqType = "";
        tech.assTime = -1;
        tech.startTime = -1;
        tech.finTime = -1;
        tech.isBusy = false;
    }

    return true;
}

bool TechResourceManager::cancelActiveNR(int rid, int currentTime, Technician& releasedTech) {
    Technician activeTech;
    if (!activeQueue.findByRID(rid, activeTech)) {
        return false;
    }

    if (activeTech.assReqType != "NR") {
        return false;
    }

    if (!activeQueue.removeByRID(rid, releasedTech)) {
        return false;
    }

    if (releasedTech.TechnID >= 1 && releasedTech.TechnID <= totalTechs) {
        Technician& tech = technicians[releasedTech.TechnID];
        int elapsed = currentTime - releasedTech.startTime;
        if (elapsed > 0) {
            tech.busyT += elapsed;
        }
        releasedTech.busyT = tech.busyT;

        tech.assRID = -1;
        tech.assLID = -1;
        tech.assPC = -1;
        tech.assReqType = "";
        tech.assTime = -1;
        tech.startTime = -1;
        tech.finTime = -1;
        tech.isBusy = false;
    }

    return true;
}

int TechResourceManager::getSTCount() const {
    return stCount;
}

int TechResourceManager::getGTCount() const {
    return gtCount;
}

int TechResourceManager::getTotalTechCount() const {
    return totalTechs;
}

int TechResourceManager::getTechBusyTime(int techID) const {
    if (technicians == nullptr || techID < 1 || techID > totalTechs) {
        return -1;
    }
    return technicians[techID].busyT;
}

int TechResourceManager::getTotalBusyTime() const {
    int total = 0;
    for (int i = 1; i <= totalTechs; i++) {
        total += technicians[i].busyT;
    }
    return total;
}

double TechResourceManager::getAverageBusyTime() const {
    if (totalTechs == 0) {
        return 0.0;
    }
    return static_cast<double>(getTotalBusyTime()) / static_cast<double>(totalTechs);
}

double TechResourceManager::getAverageUtilization(int totalSimTime) const {
    if (totalTechs == 0 || totalSimTime <= 0) {
        return 0.0;
    }
    return (100.0 * static_cast<double>(getTotalBusyTime())) /
           (static_cast<double>(totalTechs) * static_cast<double>(totalSimTime));
}

void TechResourceManager::printBusyStats(ostream& out, int totalSimTime) const {
    out << fixed << setprecision(2);
    out << "Locations: " << locations.getCount() << endl;
    out << "Technicians: " << totalTechs
        << " [Specialist: " << stCount << ", General: " << gtCount << "]" << endl;
    out << "Average busy time: " << getAverageBusyTime() << endl;
    out << "Simulation time: " << totalSimTime << endl;
    out << "Average utilisation: " << getAverageUtilization(totalSimTime) << "%" << endl;
    out << "Individual busy times:";
    for (int i = 1; i <= totalTechs; i++) {
        out << (i == 1 ? " " : "; ") << "technician " << i << " = " << technicians[i].busyT;
    }
    out << ". Total = " << getTotalBusyTime() << " minutes." << endl;
}

void TechResourceManager::recordLocationRequest(int lid, const string& reqType) {
    locations.recordRequest(lid, reqType);
}

void TechResourceManager::recordLocationCompleted(int lid) {
    locations.recordCompleted(lid);
}

void TechResourceManager::recordLocationCancelled(int lid) {
    locations.recordCancelled(lid);
}

void TechResourceManager::printLocationStats(ostream& out) const {
    locations.printStats(out);
}

const LocArr& TechResourceManager::getLocations() const {
    return locations;
}

const ProblemConfigArr& TechResourceManager::getProblemConfigs() const {
    return problems;
}

const ActiveTechQueue& TechResourceManager::getActiveQueue() const {
    return activeQueue;
}

void TechResourceManager::printInteractiveWorkingState() const {
    cout << "Available technicians: ST=" << countAvailableST()
         << " GT=" << countAvailableGT() << endl;
    activeQueue.printWorkingState(locations, problems);
}