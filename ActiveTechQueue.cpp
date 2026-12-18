#include "ActiveTechQueue.h"
#include "Locations.h"
#include "ProblemConfig.h"

using namespace std;

ActiveTechQueue::ActiveTechQueue(int initialCap)
    : PriorityQueue<Technician>(initialCap) {}

bool ActiveTechQueue::findByRID(int rid, Technician& foundTech) const {
    for (int i = 0; i < count; i++) {
        if (heap[i].assRID == rid) {
            foundTech = heap[i];
            return true;
        }
    }
    return false;
}

bool ActiveTechQueue::removeByRID(int rid, Technician& removedTech) {
    int targetIndex = -1;
    for (int i = 0; i < count; i++) {
        if (heap[i].assRID == rid) {
            targetIndex = i;
            break;
        }
    }
    if (targetIndex == -1) {
        return false;
    }

    removedTech = heap[targetIndex];
    heap[targetIndex] = heap[count - 1];
    count--;

    if (targetIndex < count) {
        heapUp(targetIndex);
        heapDown(targetIndex);
    }
    return true;
}

bool ActiveTechQueue::hasDueCompletion(int currentTime) const {
    return (!isEmpty() && heap[0].finTime <= currentTime);
}

bool ActiveTechQueue::dequeueDue(int currentTime, Technician& finishedTech) {
    if (!hasDueCompletion(currentTime)) {
        return false;
    }
    return dequeue(finishedTech);
}

void ActiveTechQueue::print() const {
    if (isEmpty()) {
        cout << "  Active Technicians Heap: empty" << endl;
        return;
    }
    cout << "  Active Technicians Heap (size = " << count << "):" << endl;
    for (int i = 0; i < count; i++) {
        cout << "    [" << i << "] " << heap[i].type << " " << heap[i].TechnID
             << " | Assigned RID: " << heap[i].assRID
             << " | Finish Time (FT): " << heap[i].finTime << endl;
    }
}

void ActiveTechQueue::printWorkingState(const LocArr& locations, const ProblemConfigArr& problems) const {
    if (isEmpty()) {
        cout << "Working technicians: none" << endl;
        return;
    }
    Technician* snapshot = new Technician[count];
    for (int i = 0; i < count; i++) {
        snapshot[i] = heap[i];
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (snapshot[j].TechnID < snapshot[i].TechnID) {
                swap(snapshot[i], snapshot[j]);
            }
        }
    }

    cout << "Working technicians:" << endl;
    for (int i = 0; i < count; i++) {
        const Technician& t = snapshot[i];
        cout << "  " << t.type << " " << t.TechnID
             << " -> " << (t.assReqType.empty() ? "REQ" : t.assReqType) << " " << t.assRID
             << " | " << locations.getLocationCode(t.assLID)
             << " | PC " << t.assPC << " (" << problems.getCategory(t.assPC) << ")"
             << " | ST " << t.startTime
             << " | FT " << t.finTime << endl;
    }
    delete[] snapshot;
}