// 5. Write a program to check if a linked list is Circular Linked List or not.
// Example 1:
// LinkedList: 2->4->6->7->5
// Output: True

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(NULL) {}
};

bool isCircular(Node* head) {
    if (head == NULL) return true;

    Node* temp = head->next;
    while (temp != NULL && temp != head) {
        temp = temp->next;
    }

    return (temp == head);
}

int main() {
    Node* head = new Node(2);
    head->next = new Node(4);
    head->next->next = new Node(6);
    head->next->next->next = new Node(7);
    head->next->next->next->next = new Node(5);

    int makeCircular;
    cout << "Make the linked list circular? (1 for Yes, 0 for No): ";
    cin >> makeCircular;

    if (makeCircular == 1) {
        head->next->next->next->next->next = head;
    }

    if (isCircular(head))
        cout << "True" << endl;
    else
        cout << "False" << endl;

    return 0;
}
