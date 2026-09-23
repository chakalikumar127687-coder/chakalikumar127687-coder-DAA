#include <iostream>
#include <vector>
#include <queue>
#include <chrono>

using namespace std;
using namespace chrono;

// DFS function
void DFS(int node, vector<vector<int>>& graph, vector<bool>& visited)
{
    visited[node] = true;
    cout << node << " ";

    for (int i = 0; i < graph.size(); i++)
    {
        if (graph[node][i] == 1 && !visited[i])
        {
            DFS(i, graph, visited);
        }
    }
}

// BFS function
void BFS(int start, vector<vector<int>>& graph)
{
    vector<bool> visited(graph.size(), false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int i = 0; i < graph.size(); i++)
        {
            if (graph[node][i] == 1 && !visited[i])
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
}

int main()
{
    int V, E;

    cout << "Enter number of vertices: ";
    cin >> V;

    // Adjacency matrix
    vector<vector<int>> graph(V, vector<int>(V, 0));

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v):" << endl;

    for (int i = 0; i < E; i++)
    {
        int u, v;
        cin >> u >> v;

        graph[u][v] = 1;
        graph[v][u] = 1;   // Undirected graph
    }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    // DFS timing
    vector<bool> visited(V, false);

    auto startDFS = high_resolution_clock::now();

    cout << "\nDFS Traversal: ";
    DFS(start, graph, visited);

    auto endDFS = high_resolution_clock::now();

    auto dfsTime =
        duration_cast<nanoseconds>(endDFS - startDFS);

    // BFS timing
    auto startBFS = high_resolution_clock::now();

    cout << "\nBFS Traversal: ";
    BFS(start, graph);

    auto endBFS = high_resolution_clock::now();

    auto bfsTime =
        duration_cast<nanoseconds>(endBFS - startBFS);

    // Display execution time
    cout << "\n\nExecution Time:";
    cout << "\nDFS: " << dfsTime.count() << " ns";
    cout << "\nBFS: " << bfsTime.count() << " ns";
    

    return 0;
}