/*
 * Sorting & Searching Algorithm Comparator
 * ------------------------------------------
 * Implements Bubble Sort, Insertion Sort, and Merge Sort, plus
 * Linear Search and Binary Search. Tracks and displays the number
 * of comparisons and swaps made by each algorithm so you can see
 * efficiency differences on the same dataset.
 *
 * Author: Atiqa Maryam
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace std::chrono;

// ---------------------------------------------------------
// Utility
// ---------------------------------------------------------
void printArray(const vector<int>& arr) {
    cout << "[ ";
    for (int val : arr) cout << val << " ";
    cout << "]\n";
}

// ---------------------------------------------------------
// SORTING ALGORITHMS (each returns comparisons + swaps via reference)
// ---------------------------------------------------------
void bubbleSort(vector<int> arr, long& comparisons, long& swaps) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

void insertionSort(vector<int> arr, long& comparisons, long& swaps) {
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                swaps++;
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

void merge(vector<int>& arr, int left, int mid, int right, long& comparisons, long& swaps) {
    vector<int> leftArr(arr.begin() + left, arr.begin() + mid + 1);
    vector<int> rightArr(arr.begin() + mid + 1, arr.begin() + right + 1);

    size_t i = 0, j = 0;
    int k = left;
    while (i < leftArr.size() && j < rightArr.size()) {
        comparisons++;
        if (leftArr[i] <= rightArr[j]) {
            arr[k++] = leftArr[i++];
        } else {
            arr[k++] = rightArr[j++];
        }
        swaps++;
    }
    while (i < leftArr.size()) { arr[k++] = leftArr[i++]; swaps++; }
    while (j < rightArr.size()) { arr[k++] = rightArr[j++]; swaps++; }
}

void mergeSortHelper(vector<int>& arr, int left, int right, long& comparisons, long& swaps) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSortHelper(arr, left, mid, comparisons, swaps);
    mergeSortHelper(arr, mid + 1, right, comparisons, swaps);
    merge(arr, left, mid, right, comparisons, swaps);
}

void mergeSort(vector<int> arr, long& comparisons, long& swaps) {
    mergeSortHelper(arr, 0, arr.size() - 1, comparisons, swaps);
}

// ---------------------------------------------------------
// SEARCHING ALGORITHMS
// ---------------------------------------------------------
bool linearSearch(const vector<int>& arr, int target, long& comparisons) {
    for (int val : arr) {
        comparisons++;
        if (val == target) return true;
    }
    return false;
}

bool binarySearch(vector<int> arr, int target, long& comparisons) {
    // Binary search requires a sorted array.
    sort(arr.begin(), arr.end());
    int low = 0, high = arr.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        comparisons++;
        if (arr[mid] == target) return true;
        else if (arr[mid] < target) low = mid + 1;
        else high = mid - 1;
    }
    return false;
}

// ---------------------------------------------------------
// MENU-DRIVEN INTERFACE
// ---------------------------------------------------------
vector<int> getInputArray() {
    int n;
    cout << "How many elements? ";
    cin >> n;
    vector<int> arr(n);
    cout << "Enter " << n << " integers:\n";
    for (int i = 0; i < n; i++) cin >> arr[i];
    return arr;
}

void runSortComparison() {
    vector<int> arr = getInputArray();
    cout << "\nOriginal array: ";
    printArray(arr);

    long comparisons, swaps;

    comparisons = 0; swaps = 0;
    bubbleSort(arr, comparisons, swaps);
    cout << "\nBubble Sort   -> Comparisons: " << comparisons << ", Swaps: " << swaps << "\n";

    comparisons = 0; swaps = 0;
    insertionSort(arr, comparisons, swaps);
    cout << "Insertion Sort -> Comparisons: " << comparisons << ", Swaps: " << swaps << "\n";

    comparisons = 0; swaps = 0;
    mergeSort(arr, comparisons, swaps);
    cout << "Merge Sort    -> Comparisons: " << comparisons << ", Swaps: " << swaps << "\n";

    cout << "\nNote: lower comparisons/swaps generally means better efficiency\n"
         << "for that specific input. Merge Sort scales best on large datasets\n"
         << "(O(n log n)) while Bubble/Insertion Sort are O(n^2).\n";
}

void runSearchComparison() {
    vector<int> arr = getInputArray();
    int target;
    cout << "Enter value to search for: ";
    cin >> target;

    long comparisons = 0;
    bool foundLinear = linearSearch(arr, target, comparisons);
    cout << "\nLinear Search -> " << (foundLinear ? "Found" : "Not found")
         << " | Comparisons: " << comparisons << "\n";

    comparisons = 0;
    bool foundBinary = binarySearch(arr, target, comparisons);
    cout << "Binary Search -> " << (foundBinary ? "Found" : "Not found")
         << " | Comparisons: " << comparisons << " (array sorted internally first)\n";
}

int main() {
    int choice;
    do {
        cout << "\n===== Sorting & Searching Comparator =====\n";
        cout << "1. Compare Sorting Algorithms\n";
        cout << "2. Compare Searching Algorithms\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: runSortComparison(); break;
            case 2: runSearchComparison(); break;
            case 0: cout << "Exiting. Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
