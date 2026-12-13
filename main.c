#include <iostream>
#include <queue>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Train {
    int number;
    string name;
    int priority;       
    int arrivalOrder;
};

struct ComparePriority {
    bool operator()(const Train& a, const Train& b) const {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.arrivalOrder > b.arrivalOrder;
    }
};

class RailwaySystem {
private:
    queue<Train> normalQueue;
    priority_queue<Train, vector<Train>, ComparePriority> priorityQueue;
    vector<bool> occupied;
    vector<Train> platformTrains;
    int arrivalCounter = 0;

    bool trainExists(int number) const {
        for (size_t i = 0; i < occupied.size(); ++i)
            if (occupied[i] && platformTrains[i].number == number)
                return true;

        queue<Train> normalCopy = normalQueue;
        while (!normalCopy.empty()) {
            if (normalCopy.front().number == number) return true;
            normalCopy.pop();
        }

        auto priorityCopy = priorityQueue;
        while (!priorityCopy.empty()) {
            if (priorityCopy.top().number == number) return true;
            priorityCopy.pop();
        }
        return false;
    }

    bool hasWaitingTrain() const {
        return !priorityQueue.empty() || !normalQueue.empty();
    }

    Train takeNextTrain() {
        Train t;
        if (!priorityQueue.empty()) {
            t = priorityQueue.top();
            priorityQueue.pop();
        } else {
            t = normalQueue.front();
            normalQueue.pop();
        }
        return t;
    }

    void assignToPlatform(int index) {
        Train t = takeNextTrain();
        platformTrains[index] = t;
        occupied[index] = true;
        cout << "Train " << t.number << " (" << t.name
             << ") assigned to Platform " << index + 1 << ".\n";
    }

    void clearInput() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

public:
    explicit RailwaySystem(int platformCount)
        : occupied(platformCount, false),
          platformTrains(platformCount, Train{0, "", 0, 0}) {}

    void addTrain(bool isPriority) {
        Train t{};
        cout << "Enter train number: ";
        if (!(cin >> t.number)) {
            clearInput();
            cout << "Invalid train number.\n";
            return;
        }
        if (t.number <= 0 || trainExists(t.number)) {
            cout << "Train number must be positive and unique.\n";
            return;
        }

        cout << "Enter train name (one word): ";
        cin >> t.name;

        t.arrivalOrder = ++arrivalCounter;
        if (isPriority) {
            cout << "Enter priority (1 = low, 5 = highest): ";
            if (!(cin >> t.priority)) {
                clearInput();
                cout << "Invalid priority.\n";
                return;
            }
            if (t.priority < 1 || t.priority > 5) {
                cout << "Priority must be from 1 to 5.\n";
                return;
            }
            priorityQueue.push(t);
            cout << "Priority train added successfully.\n";
        } else {
            t.priority = 0;
            normalQueue.push(t);
            cout << "Normal train added successfully.\n";
        }
    }

    void assignNextTrain() {
        int freeIndex = -1;
        for (size_t i = 0; i < occupied.size(); ++i) {
            if (!occupied[i]) {
                freeIndex = static_cast<int>(i);
                break;
            }
        }

        if (freeIndex == -1) {
            cout << "All platforms are occupied.\n";
            return;
        }
        if (!hasWaitingTrain()) {
            cout << "No trains are waiting.\n";
            return;
        }
        assignToPlatform(freeIndex);
    }

    void departTrain() {
        int platform;
        cout << "Enter platform number: ";
        if (!(cin >> platform)) {
            clearInput();
            cout << "Invalid platform number.\n";
            return;
        }

        if (platform < 1 || platform > static_cast<int>(occupied.size())) {
            cout << "Platform number does not exist.\n";
            return;
        }

        int index = platform - 1;
        if (!occupied[index]) {
            cout << "That platform is already empty.\n";
            return;
        }

        cout << "Train " << platformTrains[index].number << " ("
             << platformTrains[index].name << ") departed from Platform "
             << platform << ".\n";
        occupied[index] = false;

        // Immediately use the freed platform for the next waiting train.
        if (hasWaitingTrain())
            assignToPlatform(index);
    }

    void showPlatforms() const {
        cout << "\n----- PLATFORM STATUS -----\n";
        for (size_t i = 0; i < occupied.size(); ++i) {
            cout << "Platform " << i + 1 << ": ";
            if (occupied[i]) {
                cout << "Occupied by Train " << platformTrains[i].number
                     << " (" << platformTrains[i].name << ")\n";
            } else {
                cout << "Available\n";
            }
        }
    }

    void showWaitingTrains() const {
        cout << "\n----- PRIORITY QUEUE -----\n";
        if (priorityQueue.empty()) {
            cout << "No priority trains waiting.\n";
        } else {
            auto copy = priorityQueue;
            while (!copy.empty()) {
                Train t = copy.top();
                copy.pop();
                cout << "Train " << t.number << " | " << t.name
                     << " | Priority: " << t.priority << '\n';
            }
        }

        cout << "\n----- NORMAL QUEUE (FIFO) -----\n";
        if (normalQueue.empty()) {
            cout << "No normal trains waiting.\n";
        } else {
            queue<Train> copy = normalQueue;
            while (!copy.empty()) {
                Train t = copy.front();
                copy.pop();
                cout << "Train " << t.number << " | " << t.name << '\n';
            }
        }
    }
};

int main() {
    int platformCount;
    cout << "========================================\n";
    cout << "   RAILWAY PLATFORM SCHEDULING SYSTEM\n";
    cout << "========================================\n";
    cout << "Enter number of platforms: ";

    if (!(cin >> platformCount) || platformCount <= 0) {
        cout << "Please enter a valid positive number of platforms.\n";
        return 1;
    }

    RailwaySystem railway(platformCount);
    int choice;

    do {
        cout << "\n============== MAIN MENU ==============\n";
        cout << "1. Add normal train\n";
        cout << "2. Add priority train\n";
        cout << "3. Assign next waiting train to a platform\n";
        cout << "4. Depart train from a platform\n";
        cout << "5. Display platform status\n";
        cout << "6. Display waiting trains\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number from the menu.\n";
            continue;
        }

        switch (choice) {
            case 1: railway.addTrain(false); break;
            case 2: railway.addTrain(true); break;
            case 3: railway.assignNextTrain(); break;
            case 4: railway.departTrain(); break;
            case 5: railway.showPlatforms(); break;
            case 6: railway.showWaitingTrains(); break;
            case 0: cout << "Thank you for using the Railway System.\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
