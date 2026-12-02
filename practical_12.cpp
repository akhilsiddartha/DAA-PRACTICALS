#include <iostream>
#include <climits>
using namespace std;

int n = 4;  // Number of cities

// Cost matrix representing travel cost between cities
int cost[10][10] = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
};

int visited[10] = {0};  // Track visited cities
int minCost = INT_MAX;  // Store minimum travelling cost

// Function to find the minimum cost using recursion
void tsp(int city, int count, int totalCost, int start)
{
    // Check whether all cities are visited
    if (count == n && cost[city][start] != 0)
    {
        // Add the cost to return to the starting city
        int finalCost = totalCost + cost[city][start];

        // Update minimum cost if a smaller tour is found
        if (finalCost < minCost)
            minCost = finalCost;

        return;
    }

    // Try visiting every unvisited city
    for (int i = 0; i < n; i++)
    {
        if (!visited[i] && cost[city][i] != 0)
        {
            visited[i] = 1;  // Mark the city as visited

            // Recursively visit the next city and add its travel cost
            tsp(i, count + 1,
                totalCost + cost[city][i], start);

            visited[i] = 0;  // Backtrack and mark the city as unvisited
        }
    }
}

int main()
{
    visited[0] = 1;  // Start from city 0

    // Call TSP function with initial values
    tsp(0, 1, 0, 0);

    cout << "Cost Matrix:" << endl;

    // Display the cost matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << cost[i][j] << " ";
        cout << endl;
    }

    // Display the minimum travelling cost
    if (minCost == INT_MAX)
        cout << "No possible tour exists.";
    else
        cout << "Minimum travelling cost: " << minCost << endl;

    return 0;
}
