#include <iostream>
#include <chrono>

using namespace std;
using namespace std::chrono;

// 1. Iterative Factorial
long long factorialUsingLoop(int n) {
    long long result = 1;  // Initialize factorial result
    // Multiply numbers from 1 to n
    for (int i = 1; i <= n; i++) {
        result = result * i;
    }
    return result;  // Return factorial result
}

// 2. Recursive Factorial
long long factorialUsingRecursion(int n) {
    // Base condition to stop recursion
    if (n <= 1) {
        return 1;
    } else {
        // Multiply n with factorial of previous number
        return n * factorialUsingRecursion(n - 1);
    }
}

int main() {
    int num;

    cout << "Enter a number from 1-10: ";
    cin >> num;

    // Check for negative input
    if (num < 0) {
        cout << "Enter positive integer." << endl;
        return 1;
    }

    // Number of times each method is executed
    const int RUNS = 1000000; 

    // ITERATIVE FACTORIAL TIME CALCULATION
    auto startLoop = high_resolution_clock::now();  // Start timer

    long long loopResult = 0;
    // Execute iterative factorial multiple times
    for (int i = 0; i < RUNS; i++) {
        loopResult = factorialUsingLoop(num);
    }

    auto endLoop = high_resolution_clock::now();  // Stop timer

    auto loopDuration = duration_cast<microseconds>(endLoop - startLoop).count();

    // RECURSIVE FACTORIAL TIME CALCULATION
    auto startRec = high_resolution_clock::now();  // Start timer

    long long recursionResult = 0;
    
    for (int i = 0; i < RUNS; i++) {
        recursionResult = factorialUsingRecursion(num);
    }

    auto endRec = high_resolution_clock::now();  

    // Calculate recursive execution time
    auto recDuration = duration_cast<microseconds>(endRec - startRec).count();

    cout << "\nResults for:" << num <<"!"<< endl;
    cout << "Iterative: " << loopResult << endl;
    cout << "Iterative Time: " << loopDuration << " microseconds (" << loopDuration / 1000.0 << " ms)" << endl;
    cout << "Recursion Result : " << recursionResult << endl;
    cout << "Recursion Time: " << recDuration << " microseconds (" << recDuration / 1000.0 << " ms)" << endl;

    return 0;
}
