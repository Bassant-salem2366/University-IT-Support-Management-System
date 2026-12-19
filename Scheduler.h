#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "Simulation.h"
#include "WaitingQueues.h"
#include <string>

class Scheduler {
private:
    TechResourceManager manager;

    LinkedQueue<Ticket*> unarrived;
    LinkedQueue<Cancellation> pendingCancellations;

    WaitingNRQueue waitingNR;
    LinkedQueue<Ticket*> waitingSR;
    WaitingURQueue waitingUR;

    LinkedQueue<Ticket*> completed;
    LinkedQueue<Ticket*> cancelled;

    SimulationState state;

public:
    Scheduler();
    ~Scheduler();

    bool loadFromFile(const std::string& filename);

    bool runSimulation(
        bool interactiveMode,
        std::ostream& out
    );
};

#endif
