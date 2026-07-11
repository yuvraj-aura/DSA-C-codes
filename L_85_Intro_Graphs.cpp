#include<iostream>
#include<list>
#include<queue>
#include<set>
#include<unordered_map>
template <typename T>
using namespace std;
class graph{
    public:
        unordered_map<T, list<T>> adj;

        void addEdge(T u, T v, bool direction){
            // direction = 0 -> undirected graph
            // direction = 1 -> directed graph
            // create an edge from u to v
            adj[u].push_back(v);

            if(direction == 0){
                adj[v].push_back(u);
            }
        }

        void printAdjList(){
            for(auto it : adj){
                cout << it.first << " -> ";
                for(auto it2 : it.second){
                    cout << it2 << " ";
                }
                cout << endl;
            }
        }
};

// using vector
vector<vector<int>> printAdjList(int n, int m, vector<vector<int>>& edges){
    vector<int> ans[n];
    for(int i = 0; i < m; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        ans[u].push_back(v);
        ans[v].push_back(u);
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < n; i++){
        adj[i].push_back(i);

        // entering neighbours
        for (int j = 0; j < ans[i].size(); j++){
            adj[i].push_back(ans[i][j]);
        }
    }
    return adj;
}

// L-86
void prepareAdjList(unordered_map<int, set<int>>& adjList, vector<pair<int, int>>& edges){
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adjList[u].insert(v);
        adjList[v].insert(u);
    }
}
void bfs(unordered_map<int, set<int>>& adjList, unordered_map<int, bool>& visited, vector<int>& ans, int node){
    queue<int> q;
    q.push(node);
    visited[node] = 1;
    while (!q.empty()){
        int frontNode = q.front();
        q.pop();

        // store frontNode into ans
        ans.push_back(frontNode);

        // traverse all neighbours of frontNode
        for (auto i: adjList[frontNode]){
            if (!visited[i]){
                q.push(i);
                visited[i] = 1;
            }
        }
    }
}
vector<int> BFS(int vertex, vector<pair<int, int>> edges){
    unordered_map<int, set<int>> adjList;
    vector<int> ans;
    unordered_map<int, bool> visited;
    
    prepareAdjList(adjList, edges);

    // traverse all components of disconnected graph
    for (int i = 0; i < vertex; i++){
        if (!visited[i]){
            bfs(adjList, visited, ans, i);
        }
    }
    return ans;
}

// L-87
void dfs(int node, unordered_map<int, bool>& visited, unordered_map<int, list<int> >& adj, vector<int>& component){
    // ans store
    component.push_back(node);
    // mark visited
    visited[node] = true;

    // har connected node k lie recursive cal
    for (auto i: adj[node]){
        if (!visited[i]){
            dfs(i, visited, adj, component);
        }
    }
}
vector<vector<int>> depthFirstSearch(int V, int E,  vector<vector<int>>& edges){
    // prepare adjList
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u); 
    }

    vector<vector<int>> ans;
    unordered_map<int, bool> visited;

    // for all nodes call DFS, if not visited
    for (int i = 0; i < V; i++){
        if (!visited[i]){
            vector<int> component;
            dfs(i, visited, adj, component);
            ans.push_back(component);    
        }
    }
    return ans;
}

// L-88


int main(){
    int n, m;
    cout << "Enter the no of nodes and edges: " << endl;
    cin >> n >> m;

    graph<int> g;
    for(int i = 0; i < m; i++){
        int u, v;
        cin >> u >> v;
        // creating an undirected graph;
        g.addEdge(u, v, 0);
    }
    g.printAdjList();
}