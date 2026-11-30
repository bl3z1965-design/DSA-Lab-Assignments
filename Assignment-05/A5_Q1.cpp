// 1. Develop a menu driven program for the following operations on a Singly Linked
// List.
// (a) Insertion at the beginning.
// (b) Insertion at the end.
// (c) Insertion in between (before or after a node having a specific value, say 'Insert a
// new Node 35 before/after the Node 30').
// (d) Deletion from the beginning.
// (e) Deletion from the end.
// (f) Deletion of a specific node, say 'Delete Node 60').
// (g) Search for a node and display its position from head.
// (h) Display all the node values.

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(NULL) {}
};

class SinglyLinkedList {
private:
    Node* head;

public:
    SinglyLinkedList() : head(NULL) {}

    void insertAtBeginning(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
        cout << "Inserted " << val << " at the beginning." << endl;
    }

    void insertAtEnd(int val) {
        Node* newNode = new Node(val);
        if (head == NULL) {
            head = newNode;
            cout << "Inserted " << val << " at the end." << endl;
            return;
        }
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
        cout << "Inserted " << val << " at the end." << endl;
    }

    void insertBefore(int target, int val) {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        if (head->data == target) {
            insertAtBeginning(val);
            return;
        }
        Node* temp = head;
        while (temp->next != NULL && temp->next->data != target) {
            temp = temp->next;
        }
        if (temp->next == NULL) {
            cout << "Target node " << target << " not found." << endl;
        } else {
            Node* newNode = new Node(val);
            newNode->next = temp->next;
            temp->next = newNode;
            cout << "Inserted " << val << " before " << target << "." << endl;
        }
    }

    void insertAfter(int target, int val) {
        Node* temp = head;
        while (temp != NULL && temp->data != target) {
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "Target node " << target << " not found." << endl;
        } else {
            Node* newNode = new Node(val);
            newNode->next = temp->next;
            temp->next = newNode;
            cout << "Inserted " << val << " after " << target << "." << endl;
        }
    }

    void deleteFromBeginning() {
        if (head == NULL) {
            cout << "List Underflow: List is empty." << endl;
            return;
        }
        Node* temp = head;
        head = head->next;
        cout << "Deleted " << temp->data << " from the beginning." << endl;
        delete temp;
    }

    void deleteFromEnd() {
        if (head == NULL) {
            cout << "List Underflow: List is empty." << endl;
            return;
        }
        if (head->next == NULL) {
            cout << "Deleted " << head->data << " from the end." << endl;
            delete head;
            head = NULL;
            return;
        }
        Node* temp = head;
        while (temp->next->next != NULL) {
            temp = temp->next;
        }
        cout << "Deleted " << temp->next->data << " from the end." << endl;
        delete temp->next;
        temp->next = NULL;
    }

    void deleteSpecific(int target) {
        if (head == NULL) {
            cout << "List Underflow: List is empty." << endl;
            return;
        }
        if (head->data == target) {
            deleteFromBeginning();
            return;
        }
        Node* temp = head;
        while (temp->next != NULL && temp->next->data != target) {
            temp = temp->next;
        }
        if (temp->next == NULL) {
            cout << "Node " << target << " not found." << endl;
        } else {
            Node* toDelete = temp->next;
            temp->next = toDelete->next;
            cout << "Deleted node " << target << "." << endl;
            delete toDelete;
        }
    }

    void search(int target) {
        Node* temp = head;
        int pos = 1;
        while (temp != NULL) {
            if (temp->data == target) {
                cout << "Element " << target << " found at position " << pos << " from head." << endl;
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Element " << target << " not found in the list." << endl;
    }

    void display() {
        if (head == NULL) {
            cout << "List is empty." << endl;
            return;
        }
        Node* temp = head;
        cout << "Singly Linked List: ";
        while (temp != NULL) {
            cout << temp->data;
            if (temp->next != NULL) cout << " -> ";
            temp = temp->next;
        }
        cout << " -> NULL" << endl;
    }
};

int main() {
    SinglyLinkedList list;
    int choice, val, target, subChoice;

    do {
        cout << "\n--- SINGLY LINKED LIST MENU ---\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert Before/After a Specific Node\n";
        cout << "4. Delete from Beginning\n";
        cout << "5. Delete from End\n";
        cout << "6. Delete a Specific Node\n";
        cout << "7. Search for a Node\n";
        cout << "8. Display List\n";
        cout << "9. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                list.insertAtBeginning(val);
                break;
            case 2:
                cout << "Enter value to insert: ";
                cin >> val;
                list.insertAtEnd(val);
                break;
            case 3:
                cout << "1. Insert Before\n2. Insert After\nChoose option: ";
                cin >> subChoice;
                cout << "Enter target node value: ";
                cin >> target;
                cout << "Enter new value to insert: ";
                cin >> val;
                if (subChoice == 1)
                    list.insertBefore(target, val);
                else if (subChoice == 2)
                    list.insertAfter(target, val);
                else
                    cout << "Invalid sub-choice." << endl;
                break;
            case 4:
                list.deleteFromBeginning();
                break;
            case 5:
                list.deleteFromEnd();
                break;
            case 6:
                cout << "Enter node value to delete: ";
                cin >> target;
                list.deleteSpecific(target);
                break;
            case 7:
                cout << "Enter node value to search: ";
                cin >> target;
                list.search(target);
                break;
            case 8:
                list.display();
                break;
            case 9:
                cout << "Exiting program..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 9);

    return 0;
}
