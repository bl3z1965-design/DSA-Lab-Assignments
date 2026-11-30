// 4. Write a program to check if a doubly linked list of characters is palindrome or not.

#include <iostream>
using namespace std;

struct Node {
    char data;
    Node* prev;
    Node* next;
    Node(char val) : data(val), prev(NULL), next(NULL) {}
};

void insertEnd(Node*& head, char val) {
    Node* newNode = new Node(val);
    if (head == NULL) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL) temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

bool isPalindrome(Node* head) {
    if (head == NULL) return true;

    Node* left = head;
    Node* right = head;
    while (right->next != NULL) {
        right = right->next;
    }

    while (left != right && right->next != left) {
        if (left->data != right->data) {
            return false;
        }
        left = left->next;
        right = right->prev;
    }
    return true;
}

int main() {
    Node* head = NULL;
    char str[100];

    cout << "Enter characters (as a string without spaces): ";
    cin >> str;

    for (int i = 0; str[i] != '\0'; i++) {
        insertEnd(head, str[i]);
    }

    if (isPalindrome(head))
        cout << "True (The Doubly Linked List is a Palindrome)" << endl;
    else
        cout << "False (The Doubly Linked List is NOT a Palindrome)" << endl;

    return 0;
}
