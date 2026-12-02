#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

// Function to generate random numbers
vector<int> generateData(int n)
{
    vector<int> arr(n);
    for (int i = 0; i < n; i++)
        arr[i] = rand() % 1000 + 1;  // Generate random numbers from 1 to 1000
    return arr;
}

// Bubble Sort
void bubbleSort(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
    {
        // Compare adjacent elements 
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    }
}

// Selection Sort
void selectionSort(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
    {
        int minIndex = i;  // Assume the current element is the minimum
        for (int j = i + 1; j < n; j++)
        {
            // Find the smallest element in the array
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        swap(arr[i], arr[minIndex]);  // Place minimum element at the correct position
    }
}

// Insertion Sort
void insertionSort(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];  // Store the current element
        int j = i - 1;

        // Shift elements greater than key one position to the right
        while (j >= 0 && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;  // Insert key at its correct position
    }
}

// Merge Function
void merge(vector<int>& arr, int l, int m, int r)
{
    vector<int> temp;
    int i = l, j = m + 1;

    // Compare elements from both halves and store them in sorted order
    while (i <= m && j <= r)
    {
        if (arr[i] < arr[j])
            temp.push_back(arr[i++]);
        else
            temp.push_back(arr[j++]);
    }

    // Copy remaining elements from the left half
    while (i <= m)
        temp.push_back(arr[i++]);

    // Copy remaining elements from the right half
    while (j <= r)
        temp.push_back(arr[j++]);

    // Copy sorted elements back into the original array
    for (int k = 0; k < temp.size(); k++)
        arr[l + k] = temp[k];
}

// Merge Sort
void mergeSort(vector<int>& arr, int l, int r)
{
    if (l < r)
    {
        int mid = (l + r) / 2;  // Find the middle position

        // Divide the array into two halves
        mergeSort(arr, l, mid);
        mergeSort(arr, mid + 1, r);

        // Merge both sorted halves
        merge(arr, l, mid, r);
    }
}

// Quick Sort
int partition(vector<int>& arr, int low, int high)
{
    int pivot = arr[high];  // Select the last element as pivot
    int i = low;

    // Move elements smaller than pivot to the left side
    for (int j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            swap(arr[i], arr[j]);
            i++;
        }
    }

    // Place pivot at its correct sorted position
    swap(arr[i], arr[high]);
    return i;  // Return the pivot position
}

// Quick Sort
void quickSort(vector<int>& arr, int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);  // Find the pivot position

        // Sort the left and right parts separately
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main()
{
    srand(time(0));  // Initialize random number generator

    int n = 100;  // Number of elements
    vector<int> original = generateData(n);  // generate random data
    vector<int> temp;

    clock_t start, end;  // Variables to measure execution time

    cout << "Sorting Time Comparison\n\n";

    // Measure Bubble Sort execution time
    temp = original;
    start = clock();
    bubbleSort(temp);
    end = clock();
    cout << "Bubble Sort    : " << (double)(end - start) << endl;

    // Measure Selection Sort execution time
    temp = original;
    start = clock();
    selectionSort(temp);
    end = clock();
    cout << "Selection Sort : " << (double)(end - start) << endl;

    // Measure Insertion Sort execution time
    temp = original;
    start = clock();
    insertionSort(temp);
    end = clock();
    cout << "Insertion Sort : " << (double)(end - start) << endl;

    // Measure Merge Sort execution time
    temp = original;
    start = clock();
    mergeSort(temp, 0, n - 1);
    end = clock();
    cout << "Merge Sort     : " << (double)(end - start) << endl;

    // Measure Quick Sort execution time
    temp = original;
    start = clock();
    quickSort(temp, 0, n - 1);
    end = clock();
    cout << "Quick Sort     : " << (double)(end - start) << endl;

    return 0;
}
