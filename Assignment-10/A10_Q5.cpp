// 5. Given a linked list, determine whether it contains a loop (cycle) using a hash set.
// A loop exists if some node's next pointer points to a previous node in the list.
// Input: 1 -> 2 -> 3 -> 4 -> 2 (back to node 2)
// Output: true

#include <iostream>
using namespace std;

#define TABLE_SIZE 101

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(NULL) {}
};

class PointerHashSet {
private:
    Node* table[TABLE_SIZE];

    int hashFunc(Node* ptr) {
        unsigned long long addr = (unsigned long long)ptr;
        return (int)((addr >> 3) % TABLE_SIZE);
    }

public:
    PointerHashSet() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = NULL;
    }

    bool contains(Node* ptr) {
        int idx = hashFunc(ptr);
        int start = idx;
        while (table[idx] != NULL) {
            if (table[idx] == ptr) return true;
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == start) break;
        }
        return false;
    }

    void insert(Node* ptr) {
        int idx = hashFunc(ptr);
        while (table[idx] != NULL && table[idx] != ptr) {
            idx = (idx + 1) % TABLE_SIZE;
        }
        table[idx] = ptr;
    }
};

bool hasCycle(Node* head) {
    PointerHashSet visited;
    Node* curr = head;

    while (curr != NULL) {
        if (visited.contains(curr)) {
            return true;
        }
        visited.insert(curr);
        curr = curr->next;
    }
    return false;
}

int main() {
    Node* head = new Node(1);
    Node* second = new Node(2);
    Node* third = new Node(3);
    Node* fourth = new Node(4);

    head->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = second; // Loop back to node 2

    if (hasCycle(head))
        cout << "true" << endl;
    else
        cout << "false" << endl;

    return 0;
}
