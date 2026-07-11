#include <bits/stdc++.h>
using namespace std;

void dfs(int node, int parent, vector<int> &disc, vector<int> &low, unordered_map<int, bool> &vis, unordered_map<int, list<int>> &adj, vector<int> &ap, int &timer){
    vis[node] = true;
    disc[node] = low[node] = timer++;
    int child = 0;
    for (auto nbr: adj[node]){
        if (nbr == parent){
            continue;
        }
        if (!vis[nbr]){
            dfs(nbr, node, disc, low, vis, adj, ap, timer);
            low[node] = min(low[node], low[nbr]);
            // check AP or not
            if (low[nbr] >= disc[node] && parent != -1){
                ap[node] = 1;
            }
            child++;
        }
        else{
            low[node] = min(low[node], disc[nbr]);
        }
    }
    if (parent == -1 && child > 1){
        ap[node] = 1;
    }
}

// L_100: kosaraju algo
void dfs2(int node, unordered_map<int, list<int>> &adj, stack<int> &s, unordered_map<int, bool> &vis){
    vis[node] = true;
    for (auto nbr : adj[node]){
        if (!vis[nbr]){
            dfs2(nbr, adj, s, vis);
        }
    }
    // topo logic: push node while returning
    s.push(node);
}
void revDFS(int node, unordered_map<int, bool> &vis, unordered_map<int, list<int>> &adj){
    vis[node] = true;
    for (auto nbr: adj[node]){
        if (!vis[nbr]){
            revDFS(nbr, vis, adj);
        }
    }
    }
int stronglyConnectedComponents(int v, vector<vector<int>> &edges){
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
    }

    // topo sort
    stack<int> s;
    unordered_map<int, bool> vis;
    for(int i = 0; i < v; i++){
        if (!vis[i]){
            dfs2(i, adj, s, vis);    
        }
    }

    // create a transpose graph
    unordered_map<int, list<int>> transpose;
    for (int i = 0; i < v; i++){
        vis[i] = 0;
        for (auto nbr : adj[i]){
            transpose[nbr].push_back(i);
        }
    }

    // dfs call using above ordering
    int count = 0;
    while (!s.empty()){
        int top = s.top();
        s.pop();
        if (!vis[top]){
            count++;
            revDFS(top, transpose, s, vis);
        }
    }
    return count;
}


// L_101: belman ford algo
int bellmonFord(int n, int m, int src, int dest, vector<vector<int>> edges){
    vector<int> dist(n+1, 1e9);
    dist[src] = 0;
    for (int i = 1; i <= n; i++){
        // traverse on edge list
        for (int j = 0; j < m; j++){
            int u = edges[j][0];
            int v = edges[j][1];
            int wt = edges[j][2];
            if (dist[u] != 1e9 && ((dist[u] + wt) < dist[v])){
                dist[v] = dist[u] + wt;
            }
        }
    }

    // checking for -ve cycle
    bool flag = 0;
    for (int j = 0; j < m; j++){
        int u = edges[j][0];
        int v = edges[j][1];
        int wt = edges[j][2];
        if (dist[u] != 1e9 && ((dist[u] + wt) < dist[v])){
            flag = 1;
        }
    }
    if (flag == 0){
        return dist[dest];
    }
    return -1;
}
int main(){
    int n = 5, e = 5;
    vector<pair<int, int>> edges;
    edges.push_back(make_pair(0,3));
    edges.push_back(make_pair(3,4));
    edges.push_back(make_pair(0,4));
    edges.push_back(make_pair(0,1));
    edges.push_back(make_pair(1,2));

    // adj lis
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int timer = 0;
    vector<int> disc(n,-1);
    vector<int> low(n,-1);
    unordered_map<int, bool> vis;
    vector<int> ap(n,0);

    for (int i = 0; i < n; i++){
        if (!vis[i]){
            dfs(i, -1, disc, low, vis, adj, ap, timer);
        }
    }

    cout << "Articulation points: " << endl;
    for (int i = 0; i < n; i++){
        if (ap[i] != 0){
            cout << i << " ";
        }
    }cout << endl;
}