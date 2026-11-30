// 6. You are given a binary tree (not a binary search tree). Write a program to check if
// the tree contains any duplicate node values using hash set.
// Your task is to:
// 1. Return true (or print "Duplicates Found") if there exists at least one duplicate value.
// 2. Otherwise, return false (or print "No Duplicates").

#include <iostream>
using namespace std;

#define TABLE_SIZE 101
#define EMPTY -2147483648

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(NULL), right(NULL) {}
};

class HashSet {
private:
    int table[TABLE_SIZE];

    int hashFunc(int key) {
        int h = key % TABLE_SIZE;
        return (h < 0) ? h + TABLE_SIZE : h;
    }

public:
    HashSet() {
        for (int i = 0; i < TABLE_SIZE; i++) table[i] = EMPTY;
    }

    bool contains(int key) {
        int idx = hashFunc(key);
        int start = idx;
        while (table[idx] != EMPTY) {
            if (table[idx] == key) return true;
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == start) break;
        }
        return false;
    }

    void insert(int key) {
        int idx = hashFunc(key);
        while (table[idx] != EMPTY && table[idx] != key) {
            idx = (idx + 1) % TABLE_SIZE;
        }
        table[idx] = key;
    }
};

bool checkDuplicatesUtil(Node* root, HashSet& seen) {
    if (root == NULL) return false;

    if (seen.contains(root->data)) {
        return true;
    }
    seen.insert(root->data);

    return checkDuplicatesUtil(root->left, seen) || checkDuplicatesUtil(root->right, seen);
}

bool hasDuplicateValues(Node* root) {
    HashSet seen;
    return checkDuplicatesUtil(root, seen);
}

int main() {
    Node* root = new Node(10);
    root->left = new Node(20);
    root->right = new Node(30);
    root->left->left = new Node(40);
    root->right->right = new Node(20); // Duplicate value

    if (hasDuplicateValues(root))
        cout << "Duplicates Found" << endl;
    else
        cout << "No Duplicates" << endl;

    return 0;
}
