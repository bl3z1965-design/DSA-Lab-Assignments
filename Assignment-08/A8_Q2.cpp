// 2. Implement following functions for Binary Search Trees
// (a) Search a given item (Recursive & Non-Recursive)
// (b) Maximum element of the BST
// (c) Minimum element of the BST
// (d) In-order successor of a given node the BST
// (e) In-order predecessor of a given node the BST

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(NULL), right(NULL) {}
};

Node* insertBST(Node* root, int val) {
    if (root == NULL) return new Node(val);
    if (val < root->data) root->left = insertBST(root->left, val);
    else if (val > root->data) root->right = insertBST(root->right, val);
    return root;
}

// (a) Recursive Search
Node* searchRecursive(Node* root, int key) {
    if (root == NULL || root->data == key) return root;
    if (key < root->data) return searchRecursive(root->left, key);
    return searchRecursive(root->right, key);
}

// (a) Non-Recursive Search
Node* searchIterative(Node* root, int key) {
    Node* curr = root;
    while (curr != NULL) {
        if (curr->data == key) return curr;
        else if (key < curr->data) curr = curr->left;
        else curr = curr->right;
    }
    return NULL;
}

// (b) Maximum element of BST
Node* findMax(Node* root) {
    if (root == NULL) return NULL;
    while (root->right != NULL) root = root->right;
    return root;
}

// (c) Minimum element of BST
Node* findMin(Node* root) {
    if (root == NULL) return NULL;
    while (root->left != NULL) root = root->left;
    return root;
}

// (d) In-order successor of a given node in BST
Node* inorderSuccessor(Node* root, int key) {
    Node* target = searchIterative(root, key);
    if (target == NULL) return NULL;

    if (target->right != NULL) {
        return findMin(target->right);
    }

    Node* successor = NULL;
    Node* ancestor = root;
    while (ancestor != target) {
        if (target->data < ancestor->data) {
            successor = ancestor;
            ancestor = ancestor->left;
        } else {
            ancestor = ancestor->right;
        }
    }
    return successor;
}

// (e) In-order predecessor of a given node in BST
Node* inorderPredecessor(Node* root, int key) {
    Node* target = searchIterative(root, key);
    if (target == NULL) return NULL;

    if (target->left != NULL) {
        return findMax(target->left);
    }

    Node* predecessor = NULL;
    Node* ancestor = root;
    while (ancestor != target) {
        if (target->data > ancestor->data) {
            predecessor = ancestor;
            ancestor = ancestor->right;
        } else {
            ancestor = ancestor->left;
        }
    }
    return predecessor;
}

int main() {
    Node* root = NULL;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int i = 0; i < 7; i++) {
        root = insertBST(root, values[i]);
    }

    int key;
    cout << "BST Elements inserted: 50, 30, 70, 20, 40, 60, 80\n";
    cout << "Enter key to search and find successor/predecessor: ";
    cin >> key;

    cout << "Recursive Search: " << (searchRecursive(root, key) ? "Found" : "Not Found") << endl;
    cout << "Iterative Search: " << (searchIterative(root, key) ? "Found" : "Not Found") << endl;

    Node* maxNode = findMax(root);
    Node* minNode = findMin(root);
    if (maxNode) cout << "Maximum Element: " << maxNode->data << endl;
    if (minNode) cout << "Minimum Element: " << minNode->data << endl;

    Node* succ = inorderSuccessor(root, key);
    if (succ) cout << "In-order Successor of " << key << ": " << succ->data << endl;
    else cout << "In-order Successor of " << key << ": None" << endl;

    Node* pred = inorderPredecessor(root, key);
    if (pred) cout << "In-order Predecessor of " << key << ": " << pred->data << endl;
    else cout << "In-order Predecessor of " << key << ": None" << endl;

    return 0;
}
