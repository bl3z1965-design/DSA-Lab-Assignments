// 6. Implement priority queues using heaps.

#include <iostream>
using namespace std;

#define MAX_SIZE 100

class MaxPriorityQueue {
private:
    int heap[MAX_SIZE];
    int size;

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (heap[index] > heap[parent]) {
                int temp = heap[index];
                heap[index] = heap[parent];
                heap[parent] = temp;
                index = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int largest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size && heap[left] > heap[largest]) largest = left;
            if (right < size && heap[right] > heap[largest]) largest = right;

            if (largest != index) {
                int temp = heap[index];
                heap[index] = heap[largest];
                heap[largest] = temp;
                index = largest;
            } else {
                break;
            }
        }
    }

public:
    MaxPriorityQueue() : size(0) {}

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == MAX_SIZE;
    }

    void insert(int val) {
        if (isFull()) {
            cout << "Priority Queue Overflow!" << endl;
            return;
        }
        heap[size] = val;
        heapifyUp(size);
        size++;
        cout << "Inserted " << val << " into Priority Queue." << endl;
    }

    int extractMax() {
        if (isEmpty()) {
            cout << "Priority Queue Underflow!" << endl;
            return -1;
        }
        int maxVal = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return maxVal;
    }

    int peekMax() {
        if (isEmpty()) {
            cout << "Priority Queue is empty!" << endl;
            return -1;
        }
        return heap[0];
    }

    void display() {
        if (isEmpty()) {
            cout << "Priority Queue is empty." << endl;
            return;
        }
        cout << "Priority Queue (Heap array): ";
        for (int i = 0; i < size; i++) {
            cout << heap[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    MaxPriorityQueue pq;
    int choice, val;

    do {
        cout << "\n--- PRIORITY QUEUE (MAX-HEAP) MENU ---\n";
        cout << "1. Insert\n";
        cout << "2. Extract Max\n";
        cout << "3. Peek Max\n";
        cout << "4. Display\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                pq.insert(val);
                break;
            case 2:
                val = pq.extractMax();
                if (val != -1) cout << "Extracted Max: " << val << endl;
                break;
            case 3:
                val = pq.peekMax();
                if (val != -1) cout << "Max Element: " << val << endl;
                break;
            case 4:
                pq.display();
                break;
            case 5:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 5);

    return 0;
}
