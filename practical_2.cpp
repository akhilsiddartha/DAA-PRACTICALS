#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Linear Search Function
int linearSearch(vector<int> arr, int key)
{
    // Check each element one by one
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] == key)
            return i;  // Return index if element is found
    }
    return -1;  // Return -1 if element is not found
}

// Binary Search Function
int binarySearch(vector<int> arr, int key)
{
    int low = 0;  // Starting index
    int high = arr.size() - 1;  // Ending index

    // Repeat until the search range becomes empty
    while (low <= high)
    {
        int mid = low + (high - low) / 2;  // Find middle index

        if (arr[mid] == key)
            return mid;  // Element found at middle position
        else if (arr[mid] < key)
            low = mid + 1;  // Search in the right half
        else
            high = mid - 1;  // Search in the left half
    }

    return -1;  // Return -1 if element is not found
}

int main()
{
    int n = 100000;  // Number of elements
    vector<int> arr(n);

    // Creating a sorted array
    for (int i = 0; i < n; i++)
        arr[i] = i + 1;

    int key;
    cout << "Enter element to search: ";
    cin >> key;

    int index;

    // Linear Search Timing
    auto start = high_resolution_clock::now();  // Start timer
    index = linearSearch(arr, key);
    auto stop = high_resolution_clock::now();  // Stop timer

    cout << "\nLinear Search\n";
    if (index != -1)
        cout << "Element found at index " << index << endl;
    else
        cout << "Element not found\n";

    // Display Linear Search execution time
    cout << "Time Taken : "
         << duration_cast<microseconds>(stop - start).count()
         << " microseconds\n";

    // Binary Search Timing
    start = high_resolution_clock::now();  // Start timer
    index = binarySearch(arr, key);
    stop = high_resolution_clock::now();  // Stop timer

    cout << "\nBinary Search\n";
    if (index != -1)
        cout << "Element found at index " << index << endl;
    else
        cout << "Element not found\n";

    // Display Binary Search execution time
    cout << "Time Taken : "
         << duration_cast<microseconds>(stop - start).count()
         << " microseconds\n";

    return 0;
}
