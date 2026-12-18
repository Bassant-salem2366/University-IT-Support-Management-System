#include "TechResourceManager.h"
#include <iomanip>
#include <utility>

void TechResourceManager::copyTechnicians(const TechResourceManager& other) {
    stCount = other.stCount;
    gtCount = other.gtCount;
    totalTechs = other.totalTechs;
    if (totalTechs == 0) {
        technicians = nullptr;
        return;
    }
    technicians = new Technician[totalTechs + 1];
    for (int i = 1; i <= totalTechs; i++) {
        technicians[i] = other.technicians[i];
    }
}

void TechResourceManager::initTechnicians(int st, int gt) {
    delete[] technicians;
    stCount = st > 0 ? st : 0;
    gtCount = gt > 0 ? gt : 0;
    totalTechs = stCount + gtCount;
    activeQueue.clear();

    if (totalTechs == 0) {
        technicians = nullptr;
        return;
    }

    technicians = new Technician[totalTechs + 1];
    for (int i = 1; i <= stCount; i++) {
        technicians[i] = Technician(i, "ST", -1, -1);
    }
    for (int i = stCount + 1; i <= totalTechs; i++) {
        technicians[i] = Technician(i, "GT", -1, -1);
    }
}

int TechResourceManager::countAvailableInRange(int start, int end) const {
    int freeCount = 0;
    for (int i = start; i <= end; i++) {
        if (!technicians[i].isBusy) {
            freeCount++;
        }
    }
    return freeCount;
}

int TechResourceManager::firstAvailableInRange(int start, int end) const {
    for (int i = start; i <= end; i++) {
        if (!technicians[i].isBusy) {
            return i;
        }
    }
    return -1;
}

void TechResourceManager::releaseTechnician(int techID, int busyDelta, Technician& outTech) {
    if (techID < 1 || techID > totalTechs) {
        return;
    }
    Technician& tech = technicians[techID];
    if (busyDelta > 0) {
        tech.busyT += busyDelta;
    }
    outTech.busyT = tech.busyT;
    tech.clearAssignment();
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
    if (this == &other) {
        return *this;
    }
    TechResourceManager tmp(other);
    std::swap(locations, tmp.locations);
    std::swap(problems, tmp.problems);
    std::swap(activeQueue, tmp.activeQueue);
    std::swap(technicians, tmp.technicians);
    std::swap(stCount, tmp.stCount);
    std::swap(gtCount, tmp.gtCount);
    std::swap(totalTechs, tmp.totalTechs);
    return *this;
}

TechResourceManager::~TechResourceManager() {
    delete[] technicians;
}

bool TechResourceManager::loadSystemSetup(std::istream& in) {
    if (!locations.loadFromStream(in) || !problems.loadFromStream(in)) {
        return false;
    }
    int st = 0;
    int gt = 0;
    if (!(in >> st >> gt) || st < 0 || gt < 0) {
        return false;
    }
    initTechnicians(st, gt);
    return true;
}

int TechResourceManager::getServiceDuration(int pc) const {
    return problems.getDuration(pc);
}

bool TechResourceManager::isValidCategoryForTicket(int pc, const std::string& reqType) const {
    return problems.isCategoryValidForTicket(pc, reqType);
}

int TechResourceManager::countAvailableST() const {
    return countAvailableInRange(1, stCount);
}

int TechResourceManager::countAvailableGT() const {
    return countAvailableInRange(stCount + 1, totalTechs);
}

int TechResourceManager::getSmallestAvailableST() const {
    return firstAvailableInRange(1, stCount);
}

int TechResourceManager::getSmallestAvailableGT() const {
    return firstAvailableInRange(stCount + 1, totalTechs);
}

bool TechResourceManager::allTechniciansAvailable() const {
    return activeQueue.isEmpty();
}

bool TechResourceManager::assignTicket(
    const std::string& reqType,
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
        // Urgent tickets prefer GT first to keep ST free for hardware requests.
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
    if (!activeQueue.dequeueDue(currentTime, completedTech)) {
        return false;
    }
    releaseTechnician(completedTech.TechnID, completedTech.finTime - completedTech.startTime, completedTech);
    return true;
}

bool TechResourceManager::cancelActiveNR(int rid, int currentTime, Technician& releasedTech) {
    Technician activeTech;
    if (!activeQueue.findByRID(rid, activeTech) || activeTech.assReqType != "NR") {
        return false;
    }
    if (!activeQueue.removeByRID(rid, releasedTech)) {
        return false;
    }
    releaseTechnician(releasedTech.TechnID, currentTime - releasedTech.startTime, releasedTech);
    return true;
}

int TechResourceManager::getSTCount() const { return stCount; }
int TechResourceManager::getGTCount() const { return gtCount; }
int TechResourceManager::getTotalTechCount() const { return totalTechs; }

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
    return totalTechs == 0 ? 0.0 : static_cast<double>(getTotalBusyTime()) / totalTechs;
}

double TechResourceManager::getAverageUtilization(int totalSimTime) const {
    if (totalTechs == 0 || totalSimTime <= 0) {
        return 0.0;
    }
    return (100.0 * getTotalBusyTime()) / (static_cast<double>(totalTechs) * totalSimTime);
}

void TechResourceManager::printBusyStats(std::ostream& out, int totalSimTime) const {
    std::ios_base::fmtflags oldFlags = out.flags();
    std::streamsize oldPrec = out.precision();

    out << std::fixed << std::setprecision(2);
    out << "Locations: " << locations.getCount() << '\n';
    out << "Technicians: " << totalTechs
        << " [Specialist: " << stCount << ", General: " << gtCount << "]\n";
    out << "Average busy time: " << getAverageBusyTime() << '\n';
    out << "Simulation time: " << totalSimTime << '\n';
    out << "Average utilisation: " << getAverageUtilization(totalSimTime) << "%\n";
    out << "Individual busy times:";
    for (int i = 1; i <= totalTechs; i++) {
        out << (i == 1 ? " " : "; ") << "technician " << i << " = " << technicians[i].busyT;
    }
    out << ". Total = " << getTotalBusyTime() << " minutes.\n";

    out.flags(oldFlags);
    out.precision(oldPrec);
}

void TechResourceManager::recordLocationRequest(int lid, const std::string& reqType) {
    locations.recordRequest(lid, reqType);
}

void TechResourceManager::recordLocationCompleted(int lid) {
    locations.recordCompleted(lid);
}

void TechResourceManager::recordLocationCancelled(int lid) {
    locations.recordCancelled(lid);
}

void TechResourceManager::printLocationStats(std::ostream& out) const {
    locations.printStats(out);
}

const LocArr& TechResourceManager::getLocations() const { return locations; }
const ProblemConfigArr& TechResourceManager::getProblemConfigs() const { return problems; }
const ActiveTechQueue& TechResourceManager::getActiveQueue() const { return activeQueue; }

void TechResourceManager::printInteractiveWorkingState() const {
    std::cout << "Available technicians: ST=" << countAvailableST()
              << " GT=" << countAvailableGT() << '\n';
    activeQueue.printWorkingState(locations, problems);
}
