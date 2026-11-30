// 2. Given two arrays, find the common elements using a hash set.
// Input: A = [1, 2, 3, 4], B = [3, 4, 5, 6]
// Output: 3, 4

#include <iostream>
using namespace std;

#define TABLE_SIZE 101
#define EMPTY -2147483648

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

int main() {
    int A[100], B[100], n1, n2;

    cout << "Enter size of Array A: ";
    cin >> n1;
    for (int i = 0; i < n1; i++) {
        cout << "Enter A[" << i << "]: ";
        cin >> A[i];
    }

    cout << "Enter size of Array B: ";
    cin >> n2;
    for (int i = 0; i < n2; i++) {
        cout << "Enter B[" << i << "]: ";
        cin >> B[i];
    }

    HashSet setA, printed;
    for (int i = 0; i < n1; i++) {
        setA.insert(A[i]);
    }

    cout << "Common elements: ";
    bool first = true;
    for (int i = 0; i < n2; i++) {
        if (setA.contains(B[i]) && !printed.contains(B[i])) {
            if (!first) cout << ", ";
            cout << B[i];
            printed.insert(B[i]);
            first = false;
        }
    }
    cout << endl;

    return 0;
}
