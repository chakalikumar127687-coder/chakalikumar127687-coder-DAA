
#include <iostream>
using namespace std;

int n, cost[10][10];
int visited[10], path[10], bestPath[10];
int minCost = 999999;

void tsp(int city, int count, int totalCost) {
    if (count == n && cost[city][0] != 0) {
        int finalCost = totalCost + cost[city][0];

        if (finalCost < minCost) {
            minCost = finalCost;
            for (int i = 0; i < n; i++)
                bestPath[i] = path[i];
        }
        return;
    }

    for (int next = 0; next < n; next++) {
        if (!visited[next] && cost[city][next] != 0) {
            visited[next] = 1;
            path[count] = next;

            tsp(next, count + 1,
                totalCost + cost[city][next]);

            visited[next] = 0;
        }
    }
}

int main() {
    cout << "Enter number of cities: ";
    cin >> n;

    cout << "Enter cost matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> cost[i][j];
        }
    }

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    visited[0] = 1;
    path[0] = 0;

    tsp(0, 1, 0);

    if (minCost == 999999) {
        cout << "No valid tour exists.\n";
    } else {
        cout << "Minimum cost: " << minCost << endl;
        cout << "Optimal path: ";

        for (int i = 0; i < n; i++)
            cout << bestPath[i] + 1 << " -> ";

        cout << "1" << endl;
    }

    return 0;
}
