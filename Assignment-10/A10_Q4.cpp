// 4. Find the first non-repeating element in an array using a hash map.
// Input: [4, 5, 1, 2, 0, 4]
// Output: 5

#include <iostream>
using namespace std;

#define TABLE_SIZE 101
#define EMPTY -2147483648

class HashMap {
private:
    int keys[TABLE_SIZE];
    int values[TABLE_SIZE];

    int hashFunc(int key) {
        int h = key % TABLE_SIZE;
        return (h < 0) ? h + TABLE_SIZE : h;
    }

public:
    HashMap() {
        for (int i = 0; i < TABLE_SIZE; i++) {
            keys[i] = EMPTY;
            values[i] = 0;
        }
    }

    void increment(int key) {
        int idx = hashFunc(key);
        while (keys[idx] != EMPTY && keys[idx] != key) {
            idx = (idx + 1) % TABLE_SIZE;
        }
        if (keys[idx] == EMPTY) {
            keys[idx] = key;
            values[idx] = 1;
        } else {
            values[idx]++;
        }
    }

    int getCount(int key) {
        int idx = hashFunc(key);
        int start = idx;
        while (keys[idx] != EMPTY) {
            if (keys[idx] == key) return values[idx];
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == start) break;
        }
        return 0;
    }
};

int main() {
    int arr[100], n;
    cout << "Enter size of array: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> arr[i];
    }

    HashMap freqMap;
    for (int i = 0; i < n; i++) {
        freqMap.increment(arr[i]);
    }

    for (int i = 0; i < n; i++) {
        if (freqMap.getCount(arr[i]) == 1) {
            cout << "First non-repeating element: " << arr[i] << endl;
            return 0;
        }
    }

    cout << "No non-repeating element found." << endl;
    return 0;
}
