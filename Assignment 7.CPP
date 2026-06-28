#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib> // for rand
#include <fstream> // for saving timing results

using namespace std;

// Function to heapify a subtree with root at index i in an array of size n
void heapify(vector<int>& arr, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i) {
        swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}

// Heap sort function
void heapSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}

// Bubble sort function
void bubbleSort(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
}

// Function to record execution time of a sorting algorithm and write results to file
void recordTime(vector<int>& arr, void(*sortFunction)(vector<int>&), const string& filename) {
    auto start = chrono::high_resolution_clock::now();
    sortFunction(arr);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start).count();
    
    ofstream file;
    file.open(filename, ios::app);
    file << arr.size() << "," << duration << endl;
    file.close();
}

// Function to generate random array of given size
vector<int> generateArray(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 256; // Random bytes (0-255)
    }
    return arr;
}

int main() {
    vector<int> sizes = {5000, 10000, 15000, 20000, 25000, 30000};
    
    for (int size : sizes) {
        vector<int> arr = generateArray(size);

        // Measure Heap Sort time
        vector<int> arrHeap = arr; // Copy for Heap Sort
        recordTime(arrHeap, heapSort, "heapsort_times.csv");

        // Measure Bubble Sort time
        vector<int> arrBubble = arr; // Copy for Bubble Sort
        recordTime(arrBubble, bubbleSort, "bubblesort_times.csv");
        
        cout << "Sorted array size " << size << " with both sorts." << endl;
    }
    
    cout << "Data recorded in heapsort_times.csv and bubblesort_times.csv" << endl;
    return 0;
}
