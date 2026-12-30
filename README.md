# C++ Ticket Queues

An individual portfolio excerpt by Ahmed Amr, from the C++ data structures he implemented for a university support-ticket simulator.

| Component | Behavior |
| --- | --- |
| LinkedQueue | FIFO insertion and removal, with front and rear tracking |
| NR_Queue | Removes a normal ticket by request ID |
| PriQueue | Orders urgent tickets by priority, queue time, and request ID |
| BusyTech_PQ | Orders technicians by finish time and supports lookup and cancellation |

The source files contain Ahmed's queue implementations. The standalone demo uses small synthetic ticket and technician types and a verification runner to exercise them independently.

## Build and run

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Idemo src/LinkedQueue.cpp src/NR_Queue.cpp src/BusyTech_PQ.cpp demo/main.cpp -o ticket-queues.exe
.\ticket-queues.exe
```

The demo verifies FIFO processing, cancellation at the front and rear, priority ties, technician lookup, and restricted in-service cancellation.
