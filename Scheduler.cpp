#include "Scheduler.h"
#include <fstream>
#include <iostream>

using namespace std;

Scheduler::Scheduler()
    : state{unarrived, pendingCancellations,
            waitingNR, waitingSR, waitingUR,
            completed, cancelled, manager} {}

Scheduler::~Scheduler() {
    delete[] state.tickets;
}

bool Scheduler::loadFromFile(const string& filename) {
    ifstream input(filename);

    return input.is_open() &&
           manager.loadSystemSetup(input) &&
           loadRequestsAndCancellations(input, state);
}

static bool assignOne(
    SimulationState& state,
    Ticket* ticket
) {
    if (!state.resources.assignTicket(
            ticket->type,
            ticket->RID,
            ticket->LID,
            ticket->PC,
            state.currentMinute,
            ticket->TID,
            ticket->AT,
            ticket->ST,
            ticket->FT)) {
        return false;
    }

    ticket->status = TicketStatus::InService;
    return true;
}

static void assignFIFO(
    SimulationState& state,
    LinkedQueue<Ticket*>& queue
) {
    Ticket* ticket = nullptr;

    while (queue.peek(ticket)) {
        if (!assignOne(state, ticket))
            break;

        queue.dequeue(ticket);
    }
}

void assignTickets(SimulationState& state) {
    while (!state.waitingUR.isEmpty()) {
        Ticket* ticket = state.waitingUR.Peek();

        if (!assignOne(state, ticket))
            break;

        state.waitingUR.Dequeue();
    }

    assignFIFO(state, state.waitingSR);
    assignFIFO(state, state.waitingNR);
}

static void printIDs(
    ostream& out,
    const LinkedQueue<Ticket*>& queue
) {
    if (queue.isEmpty()) {
        out << "Empty";
        return;
    }

    Ticket** tickets = new Ticket*[queue.size()];

    queue.copyToArray(tickets);

    for (int i = 0; i < queue.size(); ++i) {
        if (i != 0)
            out << ' ';

        out << tickets[i]->RID;
    }

    delete[] tickets;
}

void displayState(
    ostream& console,
    const SimulationState& state
) {
    console << "\nCurrent Minute: "
            << state.currentMinute << '\n';

    console << "Waiting UR: ";
    state.waitingUR.Print();

    console << "\nWaiting SR: ";
    printIDs(console, state.waitingSR);

    console << "\nWaiting NR: ";
    printIDs(console, state.waitingNR);

    console << '\n';

    state.resources.printInteractiveWorkingState();

    console << "Completed: ";
    printIDs(console, state.completed);

    console << '\n';
}

bool isFinished(const SimulationState& state) {
    return state.unarrived.isEmpty() &&
           state.pendingCancellations.isEmpty() &&
           state.waitingUR.isEmpty() &&
           state.waitingSR.isEmpty() &&
           state.waitingNR.isEmpty() &&
           state.resources.allTechniciansAvailable();
}

bool runSimulation(
    SimulationState& state,
    SimulationMode mode,
    istream& consoleInput,
    ostream& consoleOutput
) {
    state.currentMinute = 1;

    while (true) {
        completeServices(state);
        processArrivals(state);
        processCancellations(state);
        assignTickets(state);

        if (mode == SimulationMode::Interactive)
            displayState(consoleOutput, state);

        if (isFinished(state))
            return true;

        if (state.unarrived.isEmpty() &&
            state.pendingCancellations.isEmpty() &&
            state.resources.allTechniciansAvailable()) {

            consoleOutput
                << "Error: waiting tickets have no eligible technician.\n";

            return false;
        }

        if (mode == SimulationMode::Interactive) {
            consoleOutput
                << "Press Enter to advance to the next minute.";

            string line;

            if (!getline(consoleInput, line))
                return false;
        }

        ++state.currentMinute;
    }
}

bool Scheduler::runSimulation(
    bool interactiveMode,
    ostream& out
) {
    const SimulationMode mode = interactiveMode
        ? SimulationMode::Interactive
        : SimulationMode::Silent;

    return ::runSimulation(state, mode, cin, cout) &&
           generateOutput(out, state);
}
