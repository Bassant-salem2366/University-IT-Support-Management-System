#include "Scheduler.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;
Scheduler::Scheduler()
    : allRequests(nullptr),
    requestCount(0),
    requestArrived(nullptr),
    allCancels(nullptr),
    cancelCount(0),
    cancelProcessed(nullptr),
    completedCount(0),
    cancelledCount(0),
    totalSimTime(0) {
}
Scheduler::~Scheduler() {
    freeDynamicData();
}
void Scheduler::freeDynamicData() {
    waitingUR.clear();
    waitingSR.clear();
    waitingNR.clear();
    delete[] allRequests;
    delete[] requestArrived;
    delete[] allCancels;
    delete[] cancelProcessed;
    allRequests = nullptr;
    requestArrived = nullptr;
    allCancels = nullptr;
    cancelProcessed = nullptr;
    requestCount = 0;
    cancelCount = 0;
}
bool Scheduler::loadFromFile(const string& filename) {
    freeDynamicData();
    completedCount=0;
    cancelledCount=0;
    totalSimTime=0;
    ifstream fin(filename.c_str());
    if (!fin.is_open()) {
        return false;
    }
    if (!manager.loadSystemSetup(fin)) {
        return false;
    }
    if (!(fin>>requestCount) || requestCount<0) {
        return false;
    }
    if (requestCount>0) {
        allRequests=new Ticket[requestCount];
        requestArrived=new bool[requestCount];
        for (int i=0; i<requestCount; i++) {
            string type;
            int qt=0, rid=0, lid=0, pc=0, pr=0;
            if (!(fin>>type>>qt>>rid>>lid>>pc)) {
                freeDynamicData();
                return false;
            }
            if (type=="UR") {
                if (!(fin >> pr)) {
                    freeDynamicData();
                    return false;
                }
            }
            allRequests[i] = Ticket(rid, pr, qt, lid, pc, type);
            requestArrived[i] = false;
        }
    }
    if (fin>>cancelCount && cancelCount>0) {
        allCancels=new CancelEvent[cancelCount];
        cancelProcessed=new bool[cancelCount];
        for (int i=0; i<cancelCount; i++) {
            int ct=0, rid=0;
            if (!(fin>>ct>>rid)) {
                freeDynamicData();
                return false;
            }
            allCancels[i]=CancelEvent(ct, rid);
            cancelProcessed[i]=false;
        }
    }
    else {
        cancelCount=0;
    }
    return true;
}
bool Scheduler::hasPendingArrivals() const {
    for (int i=0; i<requestCount; i++) {
        if (!requestArrived[i]) {
            return true;
        }
    }
    return false;
}
bool Scheduler::hasPendingCancels() const {
    for (int i=0; i<cancelCount; i++) {
        if (!cancelProcessed[i]) {
            return true;
        }
    }
    return false;
}
void Scheduler::processCompletions(int currentTime, bool interactive) {
    Technician done;
    while (manager.completeNextDue(currentTime, done)) {
        manager.recordLocationCompleted(done.assLID);
        completedCount++;
        if (interactive) {
            cout << "  [DONE] "<< done.assReqType<< " RID=" << done.assRID
                << " completed by "<< done.type<< " " << done.TechnID<< endl;
        }
    }
}

void Scheduler::processArrivals(int currentTime, bool interactive) {
    for (int i=0; i<requestCount; i++) {
        if (!requestArrived[i] && allRequests[i].getQT()==currentTime) {
            requestArrived[i]=true;
            Ticket* t=&allRequests[i];
            manager.recordLocationRequest(t->getLID(), t->getType());

            if (t->getType()=="UR") {
                waitingUR.Enqueue(t);
            }
            else if (t->getType()=="SR") {
                waitingSR.Enqueue(t);
            }
            else if (t->getType()=="NR") {
                waitingNR.Enqueue(t);
            }

            if (interactive) {
                cout << "  [NEW]  " << t->getType() << " RID=" << t->getID()
                    << " LID=" << t->getLID() << " PC=" << t->getPC();
                if (t->getType() == "UR") {
                    cout << " PR=" << t->getPriority();
                }
                cout << endl;
            }
        }
    }
}

void Scheduler::processCancellations(int currentTime, bool interactive) {
    for (int i=0; i<cancelCount; i++) {
        if (!cancelProcessed[i] && allCancels[i].time==currentTime) {
            cancelProcessed[i]=true;
            int rid=allCancels[i].rid;
            Ticket* removed=nullptr;

            if (waitingUR.removeByID(rid, removed) ||
                waitingSR.removeByID(rid, removed) ||
                waitingNR.removeByID(rid, removed)) {
                manager.recordLocationCancelled(removed->getLID());
                cancelledCount++;
                if (interactive) {
                    cout << "  [CANCEL] Waiting " << removed->getType()
                        << " RID=" << rid << " cancelled" << endl;
                }
                continue;
            }
            Technician released;
            if (manager.cancelActiveNR(rid, currentTime, released)) {
                manager.recordLocationCancelled(released.assLID);
                cancelledCount++;
                if (interactive) {
                    cout << "  [CANCEL] Active NR RID=" << rid
                        << " cancelled (released " << released.type
                        << " " << released.TechnID << ")" << endl;
                }
            }
            else if (interactive) {
                cout << "  [CANCEL] RID=" << rid
                    << " couldn't be cancelled (not waiting or not active NR)" << endl;
            }
        }
    }
}

void Scheduler::scheduleTickets(int currentTime, bool interactive) {
    bool assignedAny=true;
    while (assignedAny) {
        assignedAny=false;

        while (!waitingUR.isEmpty()) {
            Ticket* t=waitingUR.Peek();
            int tid=0, at=0, st=0, ft=0;
            if (manager.assignTicket("UR", t->getID(), t->getLID(), t->getPC(),
                currentTime, tid, at, st, ft)) {
                waitingUR.Dequeue();
                assignedAny = true;
                if (interactive) {
                    cout << "  [ASSIGN] UR RID=" << t->getID()
                        << " -> Tech " << tid << " (FT=" << ft << ")" << endl;
                }
            }
            else {
                break;
            }
        }
        while (!waitingSR.isEmpty()) {
            Ticket* t=waitingSR.Peek();
            int tid=0, at=0, st=0, ft=0;
            if (manager.assignTicket("SR", t->getID(), t->getLID(), t->getPC(),
                currentTime, tid, at, st, ft)) {
                waitingSR.Dequeue();
                assignedAny = true;
                if (interactive) {
                    cout << "  [ASSIGN] SR RID=" << t->getID()
                        << " -> ST " << tid << " (FT=" << ft << ")" << endl;
                }
            }
            else {
                break;
            }
        }
        while (!waitingNR.isEmpty()) {
            Ticket* t=waitingNR.Peek();
            int tid=0, at=0, st=0, ft=0;
            if (manager.assignTicket("NR", t->getID(), t->getLID(), t->getPC(),
                currentTime, tid, at, st, ft)) {
                waitingNR.Dequeue();
                assignedAny=true;
                if (interactive) {
                    cout << "  [ASSIGN] NR RID=" << t->getID()
                        << " -> GT " << tid << " (FT=" << ft << ")" << endl;
                }
            }
            else {
                break;
            }
        }
    }
}

void Scheduler::printInteractiveSnapshot(int currentTime) const {
    cout << "---****----*****----****---" << endl;
    cout << "Current Minute: " << currentTime << endl;
    cout << "Waiting UR (" << waitingUR.size() << "): ";
    waitingUR.Print();
    cout << endl;
    cout << "Waiting SR (" << waitingSR.size() << "): ";
    waitingSR.Print();
    cout << endl;
    cout << "Waiting NR (" << waitingNR.size() << "): ";
    waitingNR.Print();
    cout << endl;
    manager.printInteractiveWorkingState();
}

void Scheduler::runSimulation(bool interactiveMode, ostream& out) {
    int currentTime=1;

    while (hasPendingArrivals() ||
        hasPendingCancels() ||
        !waitingUR.isEmpty() ||
        !waitingSR.isEmpty() ||
        !waitingNR.isEmpty() ||
        !manager.allTechniciansAvailable()) {
        if (interactiveMode) {
            cout << "\n=== Minute " << currentTime << " Events ===" << endl;
        }
        processCompletions(currentTime, interactiveMode);
        processArrivals(currentTime, interactiveMode);
        processCancellations(currentTime, interactiveMode);
        scheduleTickets(currentTime, interactiveMode);

        totalSimTime = currentTime;
        if (interactiveMode) {
            printInteractiveSnapshot(currentTime);
            cout << "Press Enter to advance to next minute...";
            cin.get();
        }
        currentTime++;
        if (!hasPendingArrivals() && !hasPendingCancels() && manager.allTechniciansAvailable() &&
            (!waitingUR.isEmpty() || !waitingSR.isEmpty() || !waitingNR.isEmpty())) {
            break;
        }
    }
    if (!interactiveMode) {
        out << "Silent Mode: simulation completed in " << totalSimTime << " minute(s)" << endl;
    }
    else {
        out << "\nSimulation completed in " << totalSimTime << " minute(s)" << endl;
    }
    printFinalStats(out);
}
void Scheduler::printFinalStats(ostream& out) const {
    out << "\n=== Final Statistics ===" << endl;
    out << "Total requests: " << requestCount
        << " | Completed: " << completedCount
        << " | Cancelled: " << cancelledCount
        << " | Remaining waiting: "
        << (waitingUR.size() + waitingSR.size() + waitingNR.size()) << endl;
    manager.printBusyStats(out, totalSimTime);
    out << endl;
    manager.printLocationStats(out);
}