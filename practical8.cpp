#include <iostream>
#include <vector>
#include <queue>
#include <chrono>

using namespace std;
using namespace std::chrono;

class Graph
{
    int V;
    vector<vector<int>> adj;

public:

    // Constructor to initialize the graph with given vertices
    Graph(int vertices)
    {
        V = vertices;
        adj.resize(V);
    }

    // Add an undirected edge between two vertices
    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Recursive function to perform Depth First Search
    void DFSUtil(int v, vector<bool> &visited)
    {
        visited[v] = true; // Mark the current vertex as visited
        cout << v << " "; 

        // Visit all unvisited neighboring vertices
        for (int neighbor : adj[v])
        {
            if (!visited[neighbor])
            {
                DFSUtil(neighbor, visited); // Recursively visit the neighbor
            }
        }
    }

    void DFS(int start)
    {
        vector<bool> visited(V, false); // Track visited vertices
        DFSUtil(start, visited);
    }

    void BFS(int start)
    {
        vector<bool> visited(V, false); // Track visited vertices
        queue<int> q; 

        visited[start] = true; // Mark starting vertex as visited
        q.push(start); 

        while (!q.empty())
        {
            int node = q.front(); // Get the first vertex from the queue
            q.pop(); 
            cout << node << " "; // Print the current vertex

            for (int neighbor : adj[node])
            {
                if (!visited[neighbor])
                {
                    visited[neighbor] = true; // Mark neighbor as visited
                    q.push(neighbor); // Add neighbor to the queue
                }
            }
        }
    }
};

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V); // Create graph with the given number of vertices

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v): ";

    // Read edges and add them to the graph
    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    cout << "Enter starting vertex: ";
    cin >> start;

    // Start measuring DFS execution time
    auto startDFS = high_resolution_clock::now();

    cout << "\nDFS Traversal: ";
    g.DFS(start);

    auto endDFS = high_resolution_clock::now();

    // Calculate DFS execution time in nanoseconds
    auto dfsTime =
        duration_cast<nanoseconds>(endDFS - startDFS);

    // Start measuring BFS execution time
    auto startBFS = high_resolution_clock::now();

    cout << "\nBFS Traversal: ";
    g.BFS(start);

    auto endBFS = high_resolution_clock::now();

    // Calculate BFS execution time in nanoseconds
    auto bfsTime =
        duration_cast<nanoseconds>(endBFS - startBFS);

    // Display execution times of both traversals
    cout << "\n\nExecution Time:";
    cout << "\nDFS: " << dfsTime.count() << " ns";
    cout << "\nBFS: " << bfsTime.count() << " ns";

    return 0;
}
