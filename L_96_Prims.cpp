vector<pair<pair<int, int>, int>> calculatePrimsMST(int n, int m, vector<pair<pair<int, int>, int>> &edges){
    // create adj list nodes from 1
    unordered_map<int, list<pair<int, int>>> adj;
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i].first.first; // for grph starting with node 0, we have to subtract 1
        int v = edges[i].first.second;
        int w = edges[i].second;
        adj[u].push_back(make_pair(v,w));
        adj[v].push_back(make_pair(u,w));
    }

    vector<int> key(n+1);
    vector<bool> mst(n+1);
    vector<int> parent(n+1);

    for (int i = 0; i <= n; i++){
        key[i] = INT_MAX;
        mst[i] = false;
        parent[i] = -1;
    }

    // lets start the algo
    key[1] = 0;
    parent[1] = -1;
    for (int i = 1; i < n; i++){
        int mini = INT_MAX;
        int u;
        // finding the min node, we can use priority queue to find min in O(1)
        for (int v = 1; v <= n; v++){
            if (mst[v] == false && key[v] < mini){
                u = v;
                mini = key[v];
            }
        }
        // mark min node as true;
        mst[u] = true;

        // check its adjacent nodes
        for (auto it: adj[u]){
            int v = it.first;
            int w = it.second;
            if (mst[v] == false && w < key[u]){
                parent[v] = u;
                key[v] = w;
            }
        }
    }

    vector<pair<pair<int, int>, int>> result;
    for (int i = 2; i <= n; i++){
        result.push_back({{parent[i], i}, key[i]});
    }
    return result;
}

// disjoint sets and krushkals (97)
bool compare(vector<int> &a, vector<int> &b){
    return a[2] < b[2];
}
void makeSet(vector<int> &parent, vector<int> &rank, int n){
    for (int i = 0; i < n; i++){
        parent[i] = i;
        rank[i] = 0;
    }
}
int findParent(vector<int> &parent, int node){
    if (parent[node] == node){
        return node;
    }
    return parent[node] = findParent(parent, parent[node]);
}
void unionSet(int u, int v, vector<int> &parent, vector<int> &rank){
    u = findParent(parent, u);
    v = findParent(parent, v);

    if (rank[u] < rank[v]){
        parent[u] = v;
    }
    else if(rank[u] > rank[v]){
        parent[v] = u;
    }
    else{
        parent[u] = v;
        rank[u]++;
    }
}
int minSpanningTree(vector<vector<int>> &edges,int n){
    sort(edges.begin(), edges.end(), compare);
    vector<int> parent(n);
    vector<int> rank(n);
    makeSet(parent, rank, n);
    int minweight = 0;
    
    for (int i = 0; i < edges.size(); i++){
        int u = findParent(parent, edges[i][0]);
        int v = findParent(parent, edges[i][1]);
        int wt = edges[i][2];
        if (u != v){
            minweight += wt;
            unionSet(u, v, parent, rank) ;
        }
    }
    return minweight;
}

// L-98

void dfs(int node, int parent, int &timer, vector<int> &discovery, vector<int> &lowest, vector<vector<int>> &result, unordered_map<int, list<int>> &adj, unordered_map<int, bool> &visited){
    visited[node] = true;
    discovery[node] = lowest[node] = timer++;

    for (auto nbr : adj[node]){
        if (nbr == parent)
            continue;
        
        if (!visited[nbr]){
            dfs(nbr, node, timer, discovery, lowest, result, adj, visited);
            // updating if nbr is coming from back edge
            lowest[node] = min(lowest[node], lowest[nbr]);
            // check edge is bridge
            if (lowest[nbr] > discovery[node]){
                vector<int> ans;
                ans.push_back(node);
                ans.push_back(nbr);
                result.push_back(ans);
            }
            else{
                // node already visited and not parent, so back edge case
                lowest[node] = min(lowest[node], discovery[nbr]);
            }
        }
    }
}
vector<vector<int>> findBridge(vector<vector<int>> &edges, int v, int e){
    // adj list
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int timer = 0;
    vector<int> discovery(v,-1);
    vector<int> lowest(v,-1);
    int parent = -1;
    unordered_map<int, bool> visited;

    vector<vector<int>> result;
    // calling dfs
    for (int i = 0; i < v; i++){
        if (!visited[i]){
            dfs(i, parent, timer, discovery, lowest, result, adj, visited);         
        }
    }
    return result;
}