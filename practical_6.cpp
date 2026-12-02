#include <iostream>
using namespace std;

int main()
{

    int p[] = {10, 20, 30, 40};  // Store matrix dimensions
    int n = 3;  // Number of matrices

    int m[4][4];  // DP table to store minimum multiplication cost

    // Cost of multiplying one matrix = 0
    for (int i = 1; i <= n; i++)
    {
        m[i][i] = 0;  // Single matrix requires no multiplication
    }

    // Chain length
    for (int length = 2; length <= n; length++)
    {
        // Select starting position of the matrix chain
        for (int i = 1; i <= n - length + 1; i++)
        {
            int j = i + length - 1;  // Calculate ending position

            // First split: k = i
            int k = i;

            // Calculate multiplication cost for the first split
            m[i][j] = m[i][k]
                    + m[k + 1][j]
                    + p[i - 1] * p[k] * p[j];

            // Print first split
            if (i == 1 && j == 3)
            {
                cout << "A1 x A2 x A3" << endl;
                cout << "k = 1 : " << m[i][j] << endl;
            }

            // Remaining split positions
            for (k = i + 1; k < j; k++)
            {
                // Calculate cost for each possible split position
                int cost = m[i][k]
                         + m[k + 1][j]
                         + p[i - 1] * p[k] * p[j];

                // Display cost of each split
                if (i == 1 && j == 3)
                {
                    cout << "k = " << k
                         << " : " << cost << endl;
                }

                // Update minimum cost if a smaller cost is found
                if (cost < m[i][j])
                {
                    m[i][j] = cost;
                }
            }
        }
    }

    cout << endl;

    // Display minimum costs stored in the DP table
    cout << "m[1][2] (A1 x A2) = "
         << m[1][2] << endl;

    cout << "m[2][3] (A2 x A3) = "
         << m[2][3] << endl;

    cout << "m[1][3] (A1 x A2 x A3) = "
         << m[1][3] << endl;

    cout << endl;

    // Display final minimum multiplication cost
    cout << "Minimum value = "
         << m[1][3] << endl;

    return 0;
}
