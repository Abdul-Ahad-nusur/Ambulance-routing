#include <bits/stdc++.h>
using namespace std;

int main()
{
    int edges;
    cout << "Enter number of edges: ";
    cin >> edges;

    unordered_map<string, vector<pair<string, int>>> graph;

    cout << "Enter edges (From To Weight):\n";
    for (int i = 0; i < edges; i++)
    {
        string from, to;
        int weight;

        cin >> from >> to >> weight;

        graph[from].push_back({to, weight});
        graph[to].push_back({from, weight}); // Undirected Graph
    }

    string source, destination;

    cout << "Enter Source: ";
    cin >> source;

    cout << "Enter Destination: ";
    cin >> destination;

    unordered_map<string, int> distance;
    unordered_map<string, string> parent;
    unordered_map<string, bool> visited;

    priority_queue<pair<int, string>,
                   vector<pair<int, string>>,
                   greater<pair<int, string>>> pq;

    distance[source] = 0;
    pq.push({0, source});

    while (!pq.empty())
    {
        string current = pq.top().second;
        int currentDistance = pq.top().first;
        pq.pop();

        if (visited[current])
            continue;

        visited[current] = true;

        for (auto edge : graph[current])
        {
            string next = edge.first;
            int weight = edge.second;

            if (!distance.count(next) ||
                currentDistance + weight < distance[next])
            {
                distance[next] = currentDistance + weight;
                parent[next] = current;
                pq.push({distance[next], next});
            }
        }
    }

    if (!distance.count(destination))
    {
        cout << "No Path Found!" << endl;
        return 0;
    }

    vector<string> path;

    for (string node = destination; ; node = parent[node])
    {
        path.push_back(node);

        if (node == source)
            break;
    }

    reverse(path.begin(), path.end());

    cout << "\nShortest Path: ";

    for (int i = 0; i < path.size(); i++)
    {
        cout << path[i];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nShortest Distance: " << distance[destination] << endl;

    return 0;
}