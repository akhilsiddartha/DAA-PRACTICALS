#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <algorithm>

using namespace std;
using namespace chrono;

// ITERATIVE MAX HEAP //
void maxHeapifyIterative(vector<int> &arr, int n, int i)
{
    while (true)
    {
        int largest = i;  // Assume current node is the largest
        int left = 2 * i + 1;  // Find left child
        int right = 2 * i + 2;  // Find right child

        // Check whether left child is greater
        if (left < n && arr[left] > arr[largest])
            largest = left;

        // Check whether right child is greater
        if (right < n && arr[right] > arr[largest])
            largest = right;

        // Stop if current node is already the largest
        if (largest == i)
            break;

        swap(arr[i], arr[largest]);  
        i = largest;  
    }
}

// Function to perform Max Heap Sort
void maxHeapSort(vector<int> &arr)
{
    int n = arr.size();

    // Build Max Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapifyIterative(arr, n, i);

    // Heap Sort
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);  // Move largest element to the end
        maxHeapifyIterative(arr, i, 0);  // Restore Max Heap property
    }
}

// ITERATIVE MIN HEAP //
void minHeapifyIterative(vector<int> &arr, int n, int i)
{
    while (true)
    {
        int smallest = i;  // Assume current node is the smallest
        int left = 2 * i + 1;  // Find left child
        int right = 2 * i + 2;  // Find right child

        // Check whether left child is smaller
        if (left < n && arr[left] < arr[smallest])
            smallest = left;

        // Check whether right child is smaller
        if (right < n && arr[right] < arr[smallest])
            smallest = right;

        // Stop if current node is already the smallest
        if (smallest == i)
            break;

        swap(arr[i], arr[smallest]);  // Swap with the smallest child
        i = smallest;  // Continue heapifying from the child position
    }
}

// Function to perform Min Heap Sort
void minHeapSort(vector<int> &arr)
{
    int n = arr.size();

    // Build Min Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        minHeapifyIterative(arr, n, i);

    // Heap Sort
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);  // Move smallest element to the end
        minHeapifyIterative(arr, i, 0);  // Restore Min Heap property
    }

    // Reverse to get ascending order
    reverse(arr.begin(), arr.end());
}

int main()
{
    int n;
    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> original(n);
    srand(time(0));  // Initialize random number generator

    // Generate random elements
    for (int i = 0; i < n; i++)
        original[i] = rand() % 100000;

    // Create separate copies for both sorting methods
    vector<int> maxHeapArray = original;
    vector<int> minHeapArray = original;

    // MAX HEAP SORT //
    auto startMax = high_resolution_clock::now();  // Start timer
    maxHeapSort(maxHeapArray);
    auto endMax = high_resolution_clock::now();  // Stop timer

    // MIN HEAP SORT //
    auto startMin = high_resolution_clock::now();  
    minHeapSort(minHeapArray);
    auto endMin = high_resolution_clock::now(); 

    // DISPLAY TIME //
    auto nanoMax = duration_cast<nanoseconds>(endMax - startMax);
    auto microMax = duration_cast<microseconds>(endMax - startMax);

    auto nanoMin = duration_cast<nanoseconds>(endMin - startMin);
    auto microMin = duration_cast<microseconds>(endMin - startMin);

    // Display Max Heap Sort execution time
    cout << "\n ITERATIVE MAX HEAP SORT \n";
    cout << "Nanoseconds  : " << nanoMax.count() << " ns\n";
    cout << "Microseconds : " << microMax.count() << " us\n";

    // Display Min Heap Sort execution time
    cout << "\n ITERATIVE MIN HEAP SORT \n";
    cout << "Nanoseconds  : " << nanoMin.count() << " ns\n";
    cout << "Microseconds : " << microMin.count() << " us\n";

    return 0;
}
