#ifndef UNIVERSITY_IT_SIMULATION_H
#define UNIVERSITY_IT_SIMULATION_H

#include "Models.h"
#include "FIFOQueues.h"
#include "TechResourceManager.h"
#include <iosfwd>

class WaitingURQueue;

struct SimulationState {
    LinkedQueue<Ticket*>& unarrived;
    LinkedQueue<Cancellation>& pendingCancellations;
    WaitingNRQueue& waitingNR;
    LinkedQueue<Ticket*>& waitingSR;
    WaitingURQueue& waitingUR;
    LinkedQueue<Ticket*>& completed;
    LinkedQueue<Ticket*>& cancelled;

    TechResourceManager& resources;

    Ticket* tickets = nullptr;
    int requestCount = 0;
    int currentMinute = 1;
};

bool loadRequestsAndCancellations(
    std::istream& input,
    SimulationState& state
);

void processArrivals(SimulationState& state);

void processCancellations(SimulationState& state);

bool generateOutput(
    std::ostream& output,
    const SimulationState& state
);

void completeServices(SimulationState& state);

void assignTickets(SimulationState& state);

void displayState(
    std::ostream& console,
    const SimulationState& state
);

bool isFinished(const SimulationState& state);

bool runSimulation(
    SimulationState& state,
    SimulationMode mode,
    std::istream& consoleInput,
    std::ostream& consoleOutput
);

#endif