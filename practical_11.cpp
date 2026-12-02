#include <iostream>
using namespace std;

int main()
{
    int n = 4;  // Number of vertices

    // Distance matrix (999 represents infinity or no direct path)
    int dist[4][4] = {
        {0,   5,  999, 10},
        {999, 0,   3, 999},
        {999, 999, 0,   1},
        {999, 999, 999, 0}
    };

    // Check all vertices as intermediate vertices
    for (int k = 0; k < n; k++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                // Check whether the path through k is shorter
                if (dist[i][k] + dist[k][j] < dist[i][j])
                {
                    // Update with the shorter distance
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    cout << "Shortest distance matrix:\n";

    // Display the final shortest distance matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            // Display INF if no path exists
            if (dist[i][j] == 999)
                cout << "INF ";
            else
                cout << dist[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}
