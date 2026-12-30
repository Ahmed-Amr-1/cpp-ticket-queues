#include "../src/BusyTech_PQ.h"
#include "../src/NR_Queue.h"

#include <iostream>

int main()
{
    int failures = 0;
    const auto check = [&failures](bool passed, const char* name) {
        std::cout << (passed ? "PASS " : "FAIL ") << name << '\n';
        if (!passed) ++failures;
    };

    Ticket first(1, NR, 0, 0, 8);
    Ticket next(2, NR);
    Ticket last(3, NR);
    LinkedQueue fifo;
    fifo.enqueue(&first);
    fifo.enqueue(&next);
    check(fifo.dequeue() == &first && fifo.dequeue() == &next && fifo.isEmpty(), "FIFO");

    NR_Queue normal;
    normal.enqueue(&first);
    normal.enqueue(&next);
    normal.enqueue(&last);
    check(normal.cancelByID(2) == &next && normal.getCount() == 2, "Cancel middle");
    check(normal.cancelByID(1) == &first && normal.cancelByID(3) == &last && normal.isEmpty(),
          "Cancel front and rear");
    normal.enqueue(&next);
    check(normal.cancelByID(99) == nullptr && normal.dequeue() == &next, "Enqueue after cancellation");

    Ticket urgentLater(11, UR, 5, 4, 3);
    Ticket urgentEarlier(12, UR, 5, 2);
    Ticket urgentTie(10, UR, 5, 2);
    Ticket urgentHighest(13, UR, 6, 5);
    PriQueue<Ticket*> urgent;
    urgent.enqueue(&urgentLater);
    urgent.enqueue(&urgentEarlier);
    urgent.enqueue(&urgentTie);
    urgent.enqueue(&urgentHighest);
    check(urgent.dequeue() == &urgentHighest && urgent.dequeue() == &urgentTie &&
          urgent.dequeue() == &urgentEarlier && urgent.dequeue() == &urgentLater,
          "Priority, arrival time, and request ID");

    Technician busyLater(1, &first);
    Technician busyEarlier(2, &urgentLater);
    BusyTech_PQ busy;
    busy.enqueue(&busyLater);
    busy.enqueue(&busyEarlier);
    check(busy.peek() == &busyEarlier && busy.findByTechnicianID(1) == &busyLater,
          "Technician finish time and lookup");
    check(busy.removeByTicketID(11, true) == nullptr && busy.removeByTicketID(1, true) == &busyLater &&
          busy.dequeue() == &busyEarlier && busy.isEmpty(),
          "In-service cancellation is limited to normal tickets");

    return failures == 0 ? 0 : 1;
}
