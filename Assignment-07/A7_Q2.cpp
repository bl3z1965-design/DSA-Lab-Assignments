// 2. A slightly improved selection sort - We know that selection sort algorithm takes the minimum on
// every pass on the array, and place it at its correct position. The idea is to take also the maximum on
// every pass and place it at its correct position. So in every pass, we keep track of both maximum and
// minimum and array becomes sorted from both ends. Implement this logic.

#include <iostream>
using namespace std;

#define MAX_SIZE 100

void bidirectionalSelectionSort(int arr[], int n) {
    int left = 0, right = n - 1;

    while (left < right) {
        int minIdx = left;
        int maxIdx = left;

        for (int i = left; i <= right; i++) {
            if (arr[i] < arr[minIdx]) minIdx = i;
            if (arr[i] > arr[maxIdx]) maxIdx = i;
        }

        // Swap minimum element with left boundary
        int temp = arr[left];
        arr[left] = arr[minIdx];
        arr[minIdx] = temp;

        // If maximum element was at left, its index has moved to minIdx
        if (maxIdx == left) {
            maxIdx = minIdx;
        }

        // Swap maximum element with right boundary
        temp = arr[right];
        arr[right] = arr[maxIdx];
        arr[maxIdx] = temp;

        left++;
        right--;
    }
}

int main() {
    int arr[MAX_SIZE], n;

    cout << "Enter number of elements: ";
    cin >> n;
    for (int i = 0; i < n; i++) {
        cout << "Enter element " << i + 1 << ": ";
        cin >> arr[i];
    }

    cout << "Original Array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;

    bidirectionalSelectionSort(arr, n);

    cout << "Sorted Array: ";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;

    return 0;
}
