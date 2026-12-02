#include <iostream>
using namespace std;

int main()
{
    int n = 4; // Number of vertices in the graph

    int graph[4][4] = {
        {0, 10, 15, 20},
        {10, 0, 35, 25},
        {15, 35, 0, 30},
        {20, 25, 30, 0}
    };

    int selected[4] = {0}; // Track vertices already included in the MST
    selected[0] = 1; // Start the MST from vertex 0

    int edges = 0; // Count the number of edges selected
    int totalCost = 0; // Store the total cost of the MST

    cout << "Edges in Minimum Spanning Tree:\n";

    // Continue until the MST contains n-1 edges
    while (edges < n - 1)
    {
        int min = 9999; // Initially assume a very large minimum weight
        int x = -1, y = -1; 

        // Find the minimum-weight edge connecting selected and unselected vertices
        for (int i = 0; i < n; i++)
        {
            if (selected[i] == 1)
            {
                for (int j = 0; j < n; j++)
                {
                    if (selected[j] == 0 &&
                        graph[i][j] != 0 &&
                        graph[i][j] < min)
                    {
                        min = graph[i][j]; // Update minimum edge weight
                        x = i; 
                        y = j; 
                    }
                }
            }
        }

        // Display the selected minimum-weight edge
        cout << x << " - " << y << " : " << min << endl;

        totalCost += min; // Add edge weight to the total cost
        selected[y] = 1; 
        edges++; 
    }

    // Display the total minimum spanning tree cost
    cout << "Minimum Cost = " << totalCost << endl;

    return 0;
}
