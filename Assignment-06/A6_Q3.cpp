// 3. Write a program to find size of
// i. Doubly Linked List.
// ii. Circular Linked List.

#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(NULL), next(NULL) {}
};

struct CNode {
    int data;
    CNode* next;
    CNode(int val) : data(val), next(NULL) {}
};

void insertDLL(DNode*& head, int val) {
    DNode* newNode = new DNode(val);
    if (head == NULL) {
        head = newNode;
        return;
    }
    DNode* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

int getSizeDLL(DNode* head) {
    int count = 0;
    DNode* temp = head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    return count;
}

void insertCLL(CNode*& head, int val) {
    CNode* newNode = new CNode(val);
    if (head == NULL) {
        newNode->next = newNode;
        head = newNode;
        return;
    }
    CNode* temp = head;
    while (temp->next != head) temp = temp->next;
    temp->next = newNode;
    newNode->next = head;
}

int getSizeCLL(CNode* head) {
    if (head == NULL) return 0;
    int count = 0;
    CNode* temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

int main() {
    DNode* dHead = NULL;
    CNode* cHead = NULL;
    int n1, n2, val;

    cout << "Enter number of elements for Doubly Linked List: ";
    cin >> n1;
    for (int i = 0; i < n1; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> val;
        insertDLL(dHead, val);
    }

    cout << "Enter number of elements for Circular Linked List: ";
    cin >> n2;
    for (int i = 0; i < n2; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> val;
        insertCLL(cHead, val);
    }

    cout << "\nSize of Doubly Linked List: " << getSizeDLL(dHead) << endl;
    cout << "Size of Circular Linked List: " << getSizeCLL(cHead) << endl;

    return 0;
}
