#include <iostream>
#include <algorithm>
using namespace std;

// Structure to store edge details
struct Edge
{
    int u, v, weight;
};

int parent[10];

// Find the parent (root) of a vertex
int find(int x)
{
    if (parent[x] == x)
        return x;

    return find(parent[x]);
}

// Combine two sets
void unite(int a, int b)
{
    int rootA = find(a);
    int rootB = find(b);

    parent[rootB] = rootA;  // Connect both sets
}

int main()
{
    int n = 4;  // Number of vertices
    int e = 5;  // Number of edges

    // Store edges with their weights
    Edge edges[5] = {
        {0, 1, 10},
        {0, 2, 6},
        {0, 3, 5},
        {1, 3, 15},
        {2, 3, 4}
    };

    // Sort all edges in increasing order of weight
    sort(edges, edges + e, [](Edge a, Edge b)
    {
        return a.weight < b.weight;
    });

    // Initialize each vertex as its own parent
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    int totalCost = 0;  // Store total MST cost
    int count = 0;      // Count selected edges

    cout << "Edges in Minimum Spanning Tree:\n";

    // Select edges until MST contains n-1 edges
    for (int i = 0; i < e && count < n - 1; i++)
    {
        int rootU = find(edges[i].u);
        int rootV = find(edges[i].v);

        // Check whether adding the edge creates a cycle
        if (rootU != rootV)
        {
            cout << edges[i].u << " - "
                 << edges[i].v << " : "
                 << edges[i].weight << endl;

            totalCost += edges[i].weight;  // Add edge weight to total cost
            unite(rootU, rootV);           // Join the two sets
            count++;
        }
    }

    // Display the minimum spanning tree cost
    cout << "Minimum Cost = " << totalCost << endl;

    return 0;
}
