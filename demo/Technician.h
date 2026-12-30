#pragma once

#include "Ticket.h"

class Technician {
public:
    Technician(int id, Ticket* currentTicket = nullptr) : id_(id), currentTicket_(currentTicket) {}

    int getID() const { return id_; }
    Ticket* getCurrentTicket() const { return currentTicket_; }

private:
    int id_;
    Ticket* currentTicket_;
};

inline std::ostream& operator<<(std::ostream& out, const Technician& technician)
{
    return out << technician.getID();
}
