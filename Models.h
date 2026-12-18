#ifndef UNIVERSITY_IT_MODELS_H
#define UNIVERSITY_IT_MODELS_H

#include <string>

enum class TicketStatus {
    Unarrived,
    Waiting,
    InService,
    Completed,
    Cancelled
};

enum class SimulationMode {
    Interactive,
    Silent
};

struct Ticket {
    int RID = -1;
    int QT = -1;
    int LID = -1;
    int PC = -1;
    std::string type;
    int PR = 0;
    int AT = -1;
    int ST = -1;
    int FT = -1;
    int TID = -1;

    TicketStatus status = TicketStatus::Unarrived;

    int getID() const {
        return RID;
    }

    int getPriority() const {
        return PR;
    }
};

struct Cancellation {
    int CT = -1;
    int RID = -1;
};

#endif