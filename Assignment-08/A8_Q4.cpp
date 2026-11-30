// 4. Write a program to determine whether a given binary tree is a BST or not.

#include <iostream>
#include <climits>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int val) : data(val), left(NULL), right(NULL) {}
};

bool isBSTUtil(Node* root, long long minVal, long long maxVal) {
    if (root == NULL) return true;
    if (root->data <= minVal || root->data >= maxVal) return false;

    return isBSTUtil(root->left, minVal, root->data) &&
           isBSTUtil(root->right, root->data, maxVal);
}

bool isBST(Node* root) {
    return isBSTUtil(root, LLONG_MIN, LLONG_MAX);
}

int main() {
    Node* root1 = new Node(4);
    root1->left = new Node(2);
    root1->right = new Node(5);
    root1->left->left = new Node(1);
    root1->left->right = new Node(3);

    Node* root2 = new Node(3);
    root2->left = new Node(2);
    root2->right = new Node(5);
    root2->left->left = new Node(1);
    root2->left->right = new Node(4); // Invalid: 4 > 3 in left subtree

    cout << "Tree 1 is BST: " << (isBST(root1) ? "Yes" : "No") << endl;
    cout << "Tree 2 is BST: " << (isBST(root2) ? "Yes" : "No") << endl;

    return 0;
}
