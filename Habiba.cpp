#include <iostream>
#include <iomanip>
#include "Models.h"
#include "FIFOQueues.h"
#include "Simulation.h"
#include "PriorityQueues.h"
#include "TechResourceManager.h"

using namespace std;


static Ticket* findTicket(
    const SimulationState& state, int rid)
{
    for (int i = 0; i < state.requestCount; i++)
    {
        if (state.tickets[i].RID == rid)
            return &state.tickets[i];
    }

    return NULL;
}


bool loadRequestsAndCancellations(
    istream& input, SimulationState& state)
{
    if (state.tickets != NULL ||
        !state.unarrived.isEmpty() ||
        !state.pendingCancellations.isEmpty())
    {
        return false;
    }

    int R;

    if (!(input >> R) || R < 0)
        return false;

    Ticket* tickets = NULL;

    if (R > 0)
        tickets = new Ticket[R];

    int previousQT = 0;

    for (int i = 0; i < R; i++)
    {
        Ticket& t = tickets[i];

        if (!(input >> t.type >> t.QT >> t.RID
                    >> t.LID >> t.PC))
        {
            delete[] tickets;
            return false;
        }

        if (t.type != "NR" &&
            t.type != "SR" &&
            t.type != "UR")
        {
            delete[] tickets;
            return false;
        }

        if (t.type == "UR")
        {
            if (!(input >> t.PR) || t.PR <= 0)
            {
                delete[] tickets;
                return false;
            }
        }

        if (t.RID <= 0 ||
            t.QT < 1 ||
            t.QT < previousQT ||
            !state.resources.getLocations().isValidID(t.LID) ||
            !state.resources.getProblemConfigs().isValidPC(t.PC))
        {
            delete[] tickets;
            return false;
        }

        if (!state.resources.isValidCategoryForTicket(
            t.PC, t.type))
        {
            delete[] tickets;
            return false;
        }

        for (int j = 0; j < i; j++)
        {
            if (tickets[j].RID == t.RID)
            {
                delete[] tickets;
                return false;
            }
        }

        previousQT = t.QT;
    }

    int C;

    if (!(input >> C) || C < 0)
    {
        delete[] tickets;
        return false;
    }

    LinkedQueue<Cancellation> events;

    int previousCT = 0;

    for (int i = 0; i < C; i++)
    {
        Cancellation event;

        if (!(input >> event.CT >> event.RID) ||
            event.CT < 1 ||
            event.CT < previousCT)
        {
            delete[] tickets;
            return false;
        }

        events.enqueue(event);

        previousCT = event.CT;
    }

    input >> ws;

    if (input.bad() || !input.eof())
    {
        delete[] tickets;
        return false;
    }

    state.tickets = tickets;
    state.requestCount = R;

    for (int i = 0; i < R; i++)
    {
        state.unarrived.enqueue(&tickets[i]);

        state.resources.recordLocationRequest(
            tickets[i].LID,
            tickets[i].type
        );
    }

    Cancellation event;

    while (events.dequeue(event))
    {
        state.pendingCancellations.enqueue(event);
    }

    return true;
}


void processArrivals(SimulationState& state)
{
    Ticket* ticket = NULL;

    while (state.unarrived.peek(ticket) &&
           ticket->QT == state.currentMinute)
    {
        state.unarrived.dequeue(ticket);

        ticket->status = TicketStatus::Waiting;

        if (ticket->type == "NR")
            state.waitingNR.enqueue(ticket);

        else if (ticket->type == "SR")
            state.waitingSR.enqueue(ticket);

        else
            state.waitingUR.enqueue(ticket);
    }
}


void processCancellations(SimulationState& state)
{
    Cancellation event;

    while (state.pendingCancellations.peek(event) &&
           event.CT == state.currentMinute)
    {
        state.pendingCancellations.dequeue(event);

        Ticket* ticket = findTicket(state, event.RID);

        if (ticket == NULL || ticket->type != "NR")
            continue;

        if (ticket->status == TicketStatus::Waiting)
        {
            Ticket* removedTicket = NULL;

            if (state.waitingNR.removeByID(
                ticket->RID, removedTicket))
            {
                removedTicket->status =
                    TicketStatus::Cancelled;

                state.cancelled.enqueue(removedTicket);

                state.resources.recordLocationCancelled(
                    removedTicket->LID
                );
            }
        }

        else if (
            ticket->status == TicketStatus::InService &&
            state.currentMinute > ticket->ST &&
            state.currentMinute < ticket->FT)
        {
            Technician releasedTech;

            if (state.resources.cancelActiveNR(
                ticket->RID,
                state.currentMinute,
                releasedTech))
            {
                ticket->status = TicketStatus::Cancelled;

                ticket->FT = -1;

                state.cancelled.enqueue(ticket);

                state.resources.recordLocationCancelled(
                    ticket->LID
                );
            }
        }
    }
}


void completeServices(SimulationState& state)
{
    Technician completedTech;

    while (state.resources.completeNextDue(
        state.currentMinute, completedTech))
    {
        Ticket* ticket = findTicket(
            state, completedTech.assRID);

        if (ticket != NULL &&
            ticket->status == TicketStatus::InService)
        {
            ticket->AT = completedTech.assTime;
            ticket->ST = completedTech.startTime;
            ticket->FT = completedTech.finTime;
            ticket->TID = completedTech.TechnID;

            ticket->status = TicketStatus::Completed;

            state.completed.enqueue(ticket);

            state.resources.recordLocationCompleted(
                ticket->LID
            );
        }
    }
}


static void sortCompleted(Ticket** tickets, int count)
{
    for (int i = 1; i < count; i++)
    {
        Ticket* key = tickets[i];

        int j = i - 1;

        while (j >= 0 &&
              (tickets[j]->FT > key->FT ||
              (tickets[j]->FT == key->FT &&
               tickets[j]->RID > key->RID)))
        {
            tickets[j + 1] = tickets[j];

            j--;
        }

        tickets[j + 1] = key;
    }
}


bool generateOutput(
    ostream& output, const SimulationState& state)
{
    int totalNR = 0;
    int totalSR = 0;
    int totalUR = 0;

    int completedNR = 0;
    int completedSR = 0;
    int completedUR = 0;

    int cancelledCount = 0;

    long long totalWaiting = 0;
    long long totalResolution = 0;

    for (int i = 0; i < state.requestCount; i++)
    {
        const Ticket& t = state.tickets[i];

        if (t.type == "NR")
            totalNR++;

        else if (t.type == "SR")
            totalSR++;

        else if (t.type == "UR")
            totalUR++;

        if (t.status == TicketStatus::Completed)
        {
            if (t.type == "NR")
                completedNR++;

            else if (t.type == "SR")
                completedSR++;

            else if (t.type == "UR")
                completedUR++;

            totalWaiting +=
                static_cast<long long>(t.ST) - t.QT;

            totalResolution +=
                static_cast<long long>(t.FT) - t.QT;
        }

        else if (t.status == TicketStatus::Cancelled)
        {
            cancelledCount++;
        }
    }

    int completedCount =
        completedNR + completedSR + completedUR;

    if (completedCount + cancelledCount != state.requestCount ||
        completedCount != state.completed.size() ||
        cancelledCount != state.cancelled.size())
    {
        return false;
    }

    Ticket** ordered = NULL;

    if (completedCount > 0)
    {
        ordered = new Ticket*[completedCount];

        state.completed.copyToArray(ordered);

        sortCompleted(ordered, completedCount);
    }

    output << "FT RID QT WT ST AT TID LID\n";

    for (int i = 0; i < completedCount; i++)
    {
        Ticket* t = ordered[i];

        output << t->FT << " "
               << t->RID << " "
               << t->QT << " "
               << t->ST - t->QT << " "
               << t->ST << " "
               << t->AT << " "
               << t->TID << " "
               << t->LID << "\n";
    }

    delete[] ordered;

    double avgWaiting = 0.0;
    double avgResolution = 0.0;

    if (completedCount > 0)
    {
        avgWaiting =
            static_cast<double>(totalWaiting) /
            completedCount;

        avgResolution =
            static_cast<double>(totalResolution) /
            completedCount;
    }

    const TechResourceManager& resources =
        state.resources;

    int technicianCount =
        resources.getTotalTechCount();

    output << "Requests: " << state.requestCount
           << " [NR: " << totalNR
           << ", SR: " << totalSR
           << ", UR: " << totalUR << "]\n";

    output << "Completed: " << completedCount
           << " [NR: " << completedNR
           << ", SR: " << completedSR
           << ", UR: " << completedUR << "]\n";

    output << "Cancelled: "
           << cancelledCount << "\n";

    output << "Locations: "
           << resources.getLocations().getCount()
           << "\n";

    output << "Technicians: " << technicianCount
           << " [Specialist: " << resources.getSTCount()
           << ", General: " << resources.getGTCount()
           << "]\n";

    output << fixed << setprecision(2);

    output << "Average waiting time: "
           << avgWaiting << "\n";

    output << "Average resolution time: "
           << avgResolution << "\n";

    output << "Average busy time: "
           << resources.getAverageBusyTime() << "\n";

    output << "Simulation time: "
           << state.currentMinute << "\n";

    output << "Average utilisation: "
           << resources.getAverageUtilization(
               state.currentMinute)
           << "%\n";

    output << "Individual busy times: ";

    for (int i = 0; i < technicianCount; i++)
    {
        if (i != 0)
            output << "; ";

        output << "technician " << i + 1
               << " = "
               << resources.getTechBusyTime(i + 1);
    }

    if (technicianCount == 0)
        output << "none";

    output << ". Total = "
           << resources.getTotalBusyTime()
           << " minutes.\n";

    resources.printLocationStats(output);

    return static_cast<bool>(output);
}