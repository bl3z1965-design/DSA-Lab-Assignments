// 3. Count the frequency of each number in an array using a hash map.
// Input: nums = [2, 3, 2, 4, 3, 2]
// Output:
// 2 -> 3 times
// 3 -> 2 times
// 4 -> 1 time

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
    int nums[100], n;
    cout << "Enter size of array: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> nums[i];
    }

    HashMap freqMap, visited;
    for (int i = 0; i < n; i++) {
        freqMap.increment(nums[i]);
    }

    cout << "Frequencies:\n";
    for (int i = 0; i < n; i++) {
        if (visited.getCount(nums[i]) == 0) {
            int count = freqMap.getCount(nums[i]);
            cout << nums[i] << " -> " << count << (count == 1 ? " time" : " times") << endl;
            visited.increment(nums[i]);
        }
    }

    return 0;
}
