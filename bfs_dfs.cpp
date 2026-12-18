#include <iostream>
#include <vector>
#include <queue>
#include <stack>

using namespace std;

class Graph {
private:
    int numVertices;
    vector<vector<int>> adj;

    void dfsRecursiveHelper(int node, vector<bool>& visited, vector<int>& order) {
        visited[node] = true;
        order.push_back(node);

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsRecursiveHelper(neighbor, visited, order);
            }
        }
    }

public:
    explicit Graph(int vertices) : numVertices(vertices), adj(vertices) {}

    void addEdge(int u, int v, bool undirected = true) {
        adj[u].push_back(v);
        if (undirected) {
            adj[v].push_back(u);
        }
    }

    vector<int> bfs(int start) {
        vector<bool> visited(numVertices, false);
        vector<int> order;
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int current = q.front();
            q.pop();
            order.push_back(current);

            for (int neighbor : adj[current]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        return order;
    }

    vector<int> dfsRecursive(int start) {
        vector<bool> visited(numVertices, false);
        vector<int> order;
        dfsRecursiveHelper(start, visited, order);
        return order;
    }

    vector<int> dfsIterative(int start) {
        vector<bool> visited(numVertices, false);
        vector<int> order;
        stack<int> st;

        st.push(start);

        while (!st.empty()) {
            int current = st.top();
            st.pop();

            if (visited[current]) continue;
            visited[current] = true;
            order.push_back(current);

            // Push in reverse so neighbors are visited in natural order
            for (auto it = adj[current].rbegin(); it != adj[current].rend(); ++it) {
                if (!visited[*it]) {
                    st.push(*it);
                }
            }
        }
        return order;
    }
};

void printOrder(const string& label, const vector<int>& order) {
    cout << label << ": ";
    for (size_t i = 0; i < order.size(); ++i) {
        cout << order[i] << (i + 1 < order.size() ? " -> " : "\n");
    }
}

int main() {
    Graph g(6);
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(1, 4);
    g.addEdge(2, 5);

    int start = 0;
    printOrder("BFS", g.bfs(start));
    printOrder("DFS (Recursive)", g.dfsRecursive(start));
    printOrder("DFS (Iterative)", g.dfsIterative(start));

    return 0;
}
