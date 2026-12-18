#include "ActiveTechQueue.h"
#include "Locations.h"
#include "ProblemConfig.h"
#include <utility>

ActiveTechQueue::ActiveTechQueue(int initialCap)
    : PriorityQueue<Technician>(initialCap) {}

int ActiveTechQueue::indexByRID(int rid) const {
    for (int i = 0; i < count; i++) {
        if (heap[i].assRID == rid) {
            return i;
        }
    }
    return -1;
}

bool ActiveTechQueue::findByRID(int rid, Technician& foundTech) const {
    int idx = indexByRID(rid);
    if (idx == -1) {
        return false;
    }
    foundTech = heap[idx];
    return true;
}

bool ActiveTechQueue::removeByRID(int rid, Technician& removedTech) {
    int idx = indexByRID(rid);
    if (idx == -1) {
        return false;
    }

    removedTech = heap[idx];
    heap[idx] = heap[--count];

    // The swapped tail element may need to move either up or down.
    if (idx < count) {
        heapUp(idx);
        heapDown(idx);
    }
    return true;
}

bool ActiveTechQueue::hasDueCompletion(int currentTime) const {
    return count > 0 && heap[0].finTime <= currentTime;
}

bool ActiveTechQueue::dequeueDue(int currentTime, Technician& finishedTech) {
    return hasDueCompletion(currentTime) && dequeue(finishedTech);
}

void ActiveTechQueue::print() const {
    if (count == 0) {
        std::cout << "  Active Technicians Heap: empty\n";
        return;
    }
    std::cout << "  Active Technicians Heap (size = " << count << "):\n";
    for (int i = 0; i < count; i++) {
        std::cout << "    [" << i << "] " << heap[i].type << " " << heap[i].TechnID
                  << " | Assigned RID: " << heap[i].assRID
                  << " | Finish Time (FT): " << heap[i].finTime << '\n';
    }
}

void ActiveTechQueue::printWorkingState(const LocArr& locations, const ProblemConfigArr& problems) const {
    if (count == 0) {
        std::cout << "Working technicians: none\n";
        return;
    }

    Technician* snapshot = new Technician[count];
    for (int i = 0; i < count; i++) {
        snapshot[i] = heap[i];
    }
    for (int i = 1; i < count; i++) {
        Technician key = snapshot[i];
        int j = i - 1;
        while (j >= 0 && key.TechnID < snapshot[j].TechnID) {
            snapshot[j + 1] = snapshot[j];
            j--;
        }
        snapshot[j + 1] = key;
    }

    std::cout << "Working technicians:\n";
    for (int i = 0; i < count; i++) {
        const Technician& t = snapshot[i];
        std::cout << "  " << t.type << " " << t.TechnID
                  << " -> " << (t.assReqType.empty() ? "REQ" : t.assReqType) << " " << t.assRID
                  << " | " << locations.getLocationCode(t.assLID)
                  << " | PC " << t.assPC << " (" << problems.getCategory(t.assPC) << ")"
                  << " | ST " << t.startTime
                  << " | FT " << t.finTime << '\n';
    }
    delete[] snapshot;
}
