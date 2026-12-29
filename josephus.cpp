#include <iostream>
#include <limits>
#include <random>
#include <string>
using namespace std;

template <typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;
    };
    Node* head;
    Node* tail;
    int count;

public:
    Queue() : head(nullptr), tail(nullptr), count(0) {}

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    ~Queue() {
        while (count > 0) {
            dequeue();
        }
    }

    void enqueue(const T& value) {
        Node* node = new Node{value, nullptr};
        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        count++;
    }

    T dequeue() {
        Node* node = head;
        T value = node->data;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete node;
        count--;
        return value;
    }

    T peek() const {
        return head->data;
    }

    int size() const {
        return count;
    }

    T execute(int k) {
        int skips = (k - 1) % count;
        for (int i = 0; i < skips; i++) {
            enqueue(dequeue());
        }
        return dequeue();
    }
};

bool readNumber(const string& prompt, int low, int high, int& value) {
    while (true) {
        cout << prompt << " (" << low << "-" << high << "): ";
        if (cin >> value && value >= low && value <= high) {
            return true;
        }
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again.\n";
    }
}

int main() {
    int n, k;

    cout << "THE JOSEPHUS CIRCLE\n\n";
    if (!readNumber("People (N)", 2, 60, n) || !readNumber("Skip (K)", 1, 99, k)) {
        cout << "\nNo input given.\n";
        return 1;
    }

    random_device seed;
    mt19937 generator(seed());
    uniform_int_distribution<int> pick(0, n - 1);
    int start = pick(generator);

    Queue<int> circle;
    for (int i = 0; i < n; i++) {
        circle.enqueue((start + i) % n + 1);
    }

    cout << "\nThe count begins at Person " << circle.peek() << "\n\n";

    while (circle.size() > 1) {
        int victim = circle.execute(k);
        cout << "The Arbitrator executes Person " << victim
             << " (" << circle.size() << " remain)\n";
    }

    int survivor = circle.peek();
    cout << "\nOnly Person " << survivor << " remains. The Arbitrator calls him to a duel!\n";
    cout << "The Arbitrator falls to the last survivor.\n";
    cout << "Person " << survivor << " is the last one standing.\n";

    return 0;
}
