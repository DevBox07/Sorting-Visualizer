#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>     // for clock()

using namespace std;

// Simple delay (portable)
void delay(int ms = 200) {
    clock_t start = clock();
    while (clock() < start + ms) {}
}

// Print array and highlight two positions
void printArray(const vector<int>& arr, int a = -1, int b = -1) {
    for (int i = 0; i < arr.size(); i++) {
        if (i == a || i == b)
            cout << "[" << arr[i] << "] ";
        else
            cout << arr[i] << " ";
    }
    cout << "\n";
}

// ---------------- BUBBLE SORT ----------------
void bubbleSort(vector<int> arr) {
    cout << "\nBubble Sort Visualization:\n";
    for (int i = 0; i < arr.size(); i++) {
        for (int j = 0; j < arr.size() - i - 1; j++) {
            printArray(arr, j, j+1);
            delay();

            if (arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
                printArray(arr, j, j+1);
                delay();
            }
        }
    }

    cout << "\nSorted Array: ";
    printArray(arr);
}

// ---------------- SELECTION SORT ----------------
void selectionSort(vector<int> arr) {
    cout << "\nSelection Sort Visualization:\n";
    for (int i = 0; i < arr.size(); i++) {
        int minIndex = i;
        for (int j = i+1; j < arr.size(); j++) {
            printArray(arr, minIndex, j);
            delay();
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        swap(arr[i], arr[minIndex]);
    }
    cout << "\nSorted Array: ";
    printArray(arr);
}

// ---------------- INSERTION SORT ----------------
void insertionSort(vector<int> arr) {
    cout << "\nInsertion Sort Visualization:\n";
    for (int i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) {
            printArray(arr, j, j+1);
            delay();
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
        printArray(arr);
        delay();
    }
    cout << "\nSorted Array: ";
    printArray(arr);
}

// --------------- MERGE SORT ---------------
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp;
    int i = left, j = mid + 1;

    while (i <= mid && j <= right) {
        temp.push_back(arr[i] < arr[j] ? arr[i++] : arr[j++]);
    }
    while (i <= mid) temp.push_back(arr[i++]);
    while (j <= right) temp.push_back(arr[j++]);

    for (int k = 0; k < temp.size(); k++) {
        arr[left + k] = temp[k];
        printArray(arr, left + k);
        delay();
    }
}

void mergeSortVisual(vector<int>& arr, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSortVisual(arr, left, mid);
    mergeSortVisual(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// ---------------- QUICK SORT ----------------
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        printArray(arr, j, high);
        delay();
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            printArray(arr, i, j);
            delay();
        }
    }

    swap(arr[i+1], arr[high]);
    printArray(arr, i+1, high);
    delay();
    return i + 1;
}

void quickSortVisual(vector<int>& arr, int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSortVisual(arr, low, p - 1);
        quickSortVisual(arr, p + 1, high);
    }
}

// ---------------- MAIN PROGRAM ----------------
int main() {
    vector<int> arr = {8, 3, 5, 1, 9, 6};

    cout << "Simple Sorting Visualizer (C++)\nArray: ";
    printArray(arr);

    cout << "\nChoose Algorithm:\n";
    cout << "1. Bubble Sort\n";
    cout << "2. Selection Sort\n";
    cout << "3. Insertion Sort\n";
    cout << "4. Merge Sort\n";
    cout << "5. Quick Sort\n";
    cout << "Option: ";

    int choice;
    cin >> choice;

    switch (choice) {
        case 1: bubbleSort(arr); break;
        case 2: selectionSort(arr); break;
        case 3: insertionSort(arr); break;
        case 4:
            mergeSortVisual(arr, 0, arr.size()-1);
            cout << "\nSorted Array: ";
            printArray(arr);
            break;
        case 5:
            quickSortVisual(arr, 0, arr.size()-1);
            cout << "\nSorted Array: ";
            printArray(arr);
            break;
        default:
            cout << "Invalid choice!";
    }

    return 0;
}
