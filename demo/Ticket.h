#pragma once

#include <ostream>

enum TicketType { NR, UR };

class Ticket {
public:
    Ticket(int id, TicketType type, int priority = 0, int queuedAt = 0, int finishedAt = 0)
        : id_(id), type_(type), priority_(priority), queuedAt_(queuedAt), finishedAt_(finishedAt) {}

    int getRID() const { return id_; }
    TicketType getType() const { return type_; }
    int getPR() const { return priority_; }
    int getQT() const { return queuedAt_; }
    int getFT() const { return finishedAt_; }

private:
    int id_;
    TicketType type_;
    int priority_;
    int queuedAt_;
    int finishedAt_;
};

inline std::ostream& operator<<(std::ostream& out, const Ticket& ticket)
{
    return out << ticket.getRID();
}
