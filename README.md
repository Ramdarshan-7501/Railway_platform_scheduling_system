# Railway Platform Scheduling System (C++)

## DSA concepts used
- Queue: normal trains are processed in FIFO order.
- Priority Queue: priority trains are processed by priority (5 is highest).
- Vector: stores platform occupancy and the train assigned to each platform.
- Struct and class: represent train data and organize system operations.

## Features
1. Add a normal train.
2. Add a priority train.
3. Assign the next waiting train to the first available platform.
4. Depart a train from a platform; the next waiting train is automatically assigned.
5. Display platform status.
6. Display both waiting queues.

Priority trains are selected before normal trains. Within the priority queue, higher priority wins; ties are resolved by earlier arrival.

## Compile and run
Using g++:

```bash
g++ -std=c++17 -Wall -Wextra -o railway main.cpp
./railway
```

On Windows:

```bash
g++ -std=c++17 -Wall -Wextra -o railway.exe main.cpp
railway.exe
```

Train names are entered as one word in this simple console version.
