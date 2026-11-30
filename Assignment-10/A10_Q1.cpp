// 1. Given an integer array, check if it contains any duplicates using hash set.
// Input: nums = [1, 2, 3, 1]
// Output: true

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

bool containsDuplicate(int nums[], int n) {
    HashSet set;
    for (int i = 0; i < n; i++) {
        if (set.contains(nums[i])) {
            return true;
        }
        set.insert(nums[i]);
    }
    return false;
}

int main() {
    int nums[100], n;
    cout << "Enter size of array: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> nums[i];
    }

    if (containsDuplicate(nums, n))
        cout << "true" << endl;
    else
        cout << "false" << endl;

    return 0;
}
