// 1. Develop a menu driven program for the following operations on a Circular as well
// as a Doubly Linked List.
// (a) Insertion anywhere in the linked list (As a first node, as a last node, and
// after/before a specific node).
// (b) Deletion of a specific node, say 'Delete Node 60'. That mean the node to be
// deleted may appear as a head node, last node or a node in between.
// (c) Search for a node.

#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int val) : data(val), prev(NULL), next(NULL) {}
};

class DoublyLinkedList {
private:
    DNode* head;

public:
    DoublyLinkedList() : head(NULL) {}

    void insertFirst(int val) {
        DNode* newNode = new DNode(val);
        if (head != NULL) {
            newNode->next = head;
            head->prev = newNode;
        }
        head = newNode;
        cout << "Inserted " << val << " at beginning." << endl;
    }

    void insertLast(int val) {
        DNode* newNode = new DNode(val);
        if (head == NULL) {
            head = newNode;
            cout << "Inserted " << val << " at end." << endl;
            return;
        }
        DNode* temp = head;
        while (temp->next != NULL) temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
        cout << "Inserted " << val << " at end." << endl;
    }

    void insertAfter(int target, int val) {
        DNode* temp = head;
        while (temp != NULL && temp->data != target) temp = temp->next;
        if (temp == NULL) {
            cout << "Target node " << target << " not found." << endl;
            return;
        }
        DNode* newNode = new DNode(val);
        newNode->next = temp->next;
        newNode->prev = temp;
        if (temp->next != NULL) temp->next->prev = newNode;
        temp->next = newNode;
        cout << "Inserted " << val << " after " << target << "." << endl;
    }

    void insertBefore(int target, int val) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        if (head->data == target) {
            insertFirst(val);
            return;
        }
        DNode* temp = head;
        while (temp != NULL && temp->data != target) temp = temp->next;
        if (temp == NULL) {
            cout << "Target node " << target << " not found." << endl;
            return;
        }
        DNode* newNode = new DNode(val);
        newNode->prev = temp->prev;
        newNode->next = temp;
        temp->prev->next = newNode;
        temp->prev = newNode;
        cout << "Inserted " << val << " before " << target << "." << endl;
    }

    void deleteNode(int target) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        DNode* temp = head;
        while (temp != NULL && temp->data != target) temp = temp->next;
        if (temp == NULL) {
            cout << "Node " << target << " not found." << endl;
            return;
        }
        if (temp == head) {
            head = head->next;
            if (head != NULL) head->prev = NULL;
        } else {
            temp->prev->next = temp->next;
            if (temp->next != NULL) temp->next->prev = temp->prev;
        }
        delete temp;
        cout << "Deleted node " << target << "." << endl;
    }

    void search(int target) {
        DNode* temp = head;
        int pos = 1;
        while (temp != NULL) {
            if (temp->data == target) {
                cout << "Node " << target << " found at position " << pos << "." << endl;
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Node " << target << " not found." << endl;
    }

    void display() {
        if (head == NULL) {
            cout << "Doubly Linked List is empty." << endl;
            return;
        }
        DNode* temp = head;
        cout << "DLL: NULL <-> ";
        while (temp != NULL) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
};

struct CNode {
    int data;
    CNode* next;
    CNode(int val) : data(val), next(NULL) {}
};

class CircularLinkedList {
private:
    CNode* head;

public:
    CircularLinkedList() : head(NULL) {}

    void insertFirst(int val) {
        CNode* newNode = new CNode(val);
        if (head == NULL) {
            newNode->next = newNode;
            head = newNode;
        } else {
            CNode* temp = head;
            while (temp->next != head) temp = temp->next;
            newNode->next = head;
            temp->next = newNode;
            head = newNode;
        }
        cout << "Inserted " << val << " as first node." << endl;
    }

    void insertLast(int val) {
        CNode* newNode = new CNode(val);
        if (head == NULL) {
            newNode->next = newNode;
            head = newNode;
        } else {
            CNode* temp = head;
            while (temp->next != head) temp = temp->next;
            temp->next = newNode;
            newNode->next = head;
        }
        cout << "Inserted " << val << " as last node." << endl;
    }

    void insertAfter(int target, int val) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        CNode* temp = head;
        do {
            if (temp->data == target) {
                CNode* newNode = new CNode(val);
                newNode->next = temp->next;
                temp->next = newNode;
                cout << "Inserted " << val << " after " << target << "." << endl;
                return;
            }
            temp = temp->next;
        } while (temp != head);
        cout << "Target node " << target << " not found." << endl;
    }

    void insertBefore(int target, int val) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        if (head->data == target) {
            insertFirst(val);
            return;
        }
        CNode* temp = head;
        while (temp->next != head && temp->next->data != target) {
            temp = temp->next;
        }
        if (temp->next == head) {
            cout << "Target node " << target << " not found." << endl;
        } else {
            CNode* newNode = new CNode(val);
            newNode->next = temp->next;
            temp->next = newNode;
            cout << "Inserted " << val << " before " << target << "." << endl;
        }
    }

    void deleteNode(int target) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        if (head->data == target && head->next == head) {
            delete head;
            head = NULL;
            cout << "Deleted node " << target << "." << endl;
            return;
        }
        if (head->data == target) {
            CNode* last = head;
            while (last->next != head) last = last->next;
            CNode* temp = head;
            head = head->next;
            last->next = head;
            delete temp;
            cout << "Deleted node " << target << "." << endl;
            return;
        }
        CNode* temp = head;
        while (temp->next != head && temp->next->data != target) {
            temp = temp->next;
        }
        if (temp->next == head) {
            cout << "Node " << target << " not found." << endl;
        } else {
            CNode* toDelete = temp->next;
            temp->next = toDelete->next;
            delete toDelete;
            cout << "Deleted node " << target << "." << endl;
        }
    }

    void search(int target) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        CNode* temp = head;
        int pos = 1;
        do {
            if (temp->data == target) {
                cout << "Node " << target << " found at position " << pos << "." << endl;
                return;
            }
            temp = temp->next;
            pos++;
        } while (temp != head);
        cout << "Node " << target << " not found." << endl;
    }

    void display() {
        if (head == NULL) {
            cout << "Circular Linked List is empty." << endl;
            return;
        }
        CNode* temp = head;
        cout << "CLL: ";
        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << "(head: " << head->data << ")" << endl;
    }
};

int main() {
    DoublyLinkedList dll;
    CircularLinkedList cll;
    int listType, choice, val, target;

    cout << "Select List Type:\n1. Doubly Linked List\n2. Circular Linked List\nChoice: ";
    cin >> listType;

    do {
        cout << "\n--- LINKED LIST MENU ---\n";
        cout << "1. Insert as First Node\n";
        cout << "2. Insert as Last Node\n";
        cout << "3. Insert After a Specific Node\n";
        cout << "4. Insert Before a Specific Node\n";
        cout << "5. Delete a Specific Node\n";
        cout << "6. Search for a Node\n";
        cout << "7. Display List\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) dll.insertFirst(val);
                else cll.insertFirst(val);
                break;
            case 2:
                cout << "Enter value: ";
                cin >> val;
                if (listType == 1) dll.insertLast(val);
                else cll.insertLast(val);
                break;
            case 3:
                cout << "Enter target node value: ";
                cin >> target;
                cout << "Enter value to insert: ";
                cin >> val;
                if (listType == 1) dll.insertAfter(target, val);
                else cll.insertAfter(target, val);
                break;
            case 4:
                cout << "Enter target node value: ";
                cin >> target;
                cout << "Enter value to insert: ";
                cin >> val;
                if (listType == 1) dll.insertBefore(target, val);
                else cll.insertBefore(target, val);
                break;
            case 5:
                cout << "Enter node value to delete: ";
                cin >> target;
                if (listType == 1) dll.deleteNode(target);
                else cll.deleteNode(target);
                break;
            case 6:
                cout << "Enter node value to search: ";
                cin >> target;
                if (listType == 1) dll.search(target);
                else cll.search(target);
                break;
            case 7:
                if (listType == 1) dll.display();
                else cll.display();
                break;
            case 8:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 8);

    return 0;
}
