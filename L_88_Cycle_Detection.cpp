bool isCyclicBFS(int src, unordered_map<int, bool>& visited, unordered_map<int, list<int> >& adj){
    unordered_map<int, int> parent;
    parent[src] = -1;
    visited[src] = 1;
    queue<int> q;
    q.push(src);

    while (!q.empty()){
        int front  = q.front();
        q.pop();

        for (auto neighbour: adj[front]){
            if (visited[neighbour] == true && neighbour != parent[front]){
                return true;
            }
            else if (!visited[neighbour]){
                q.push(neighbour);
                visited[neighbour] = 1; 
                parent[neighbour] = front;
            }
        }
    }
    return false;
}
bool isCyclicDFS(int node, int parent, unordered_map<int, bool>& visited, unordered_map<int, list<int>>& adj){
    visited[node] = true;

    for (auto neighbour: adj[node]){
        if (!visited[neighbour]){
            bool cycleDetected = isCyclicDFS(neighbour, node, visited, adj);
            if (cycleDetected)
                return true;
        }
        else if (neighbour != parent){
            // cycle present
            return true;
        }
    }
    return false;
}
string cycleDetection(vector<vector<int>>& edges, int n, int m){
    // create adjList
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < edges.size(); i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u); 
    }
    // to handle disconnected components
    unordered_map<int, bool> visited;
    for (int i = 0; i < n; i++){
        if (!visited[i]){
            // bool ans = isCyclicBFS(i, visited, adj);
            bool ans = isCyclicDFS(i, -1, visited, adj);
            if (ans == 1){
                return "Yes";
            }
        }
    }
    return "No";
}


// L-89 for directed graph
bool checkCycleDFS(int node, unordered_map<int, bool>& visited, unordered_map<int, bool>& dfsVisited unordered_map<int, list<int>>& adj){
    visited[node] = true;
    dfsVisited[node] = true;

    for (auto neighbour: adj[node]){
        if (!visited[neighbour]){
            bool cycleDetected = checkCycleDFS(neighbour, visited, dfsVisited adj);
            if (cycleDetected)
                return true;
        }
        else if (dfsVisited[neighbour]){
            // cycle present
            return true;
        }
    }
    dfsVisited[node] = false;
    return false;
}
int detectCycleInDirectedGraph(int n, vector<pair<int, int>>& edges){
    // create adj List
    unordered_map<int, list<int>> adj;
    for (int  i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);
    }

    // call dfs for all comp
    unordered_map<int, bool> visited;
    unordered_map<int, bool> dfsVisited;
    for (int i = 0; i < n; i++){
        if (!visited[i]){
            bool cyclefound = checkCycleDFS(i, visited, dfsVisited, adj);
            if (cyclefound){
                return 1;
            }
        }
    }
    return 0;
}

// L-92 for DG using BFS
int detectCycleInDirectedGraph(int n, vector<pair<int, int>>& edges){
    // create adj List
    unordered_map<int, list<int>> adj;
    for (int  i = 0; i < edges.size(); i++){
        int u = edges[i].first - 1;
        int v = edges[i].second - 1;
        adj[u].push_back(v);
    }

    // find all indegrees
    vector<int> indegree(n);
    for (auto i : adj){
        for (auto j : i.second){
            indegree[j]++;
        }
    }

    // 0 indeg walo ko push karo
    queue<int> q;
    for (int i = 0; i < n; i++){
        if (indegree[i] == 0){
            q.push(i);
        }
    }
    // do bfs
    int cnt;
    while(!q.empty()){
        int front = q.front();
        q.pop();

        // inc count
        cnt++;

        // neighbour indegree update karo
        for (auto neighbour : adj[front]){
            indegree[neighbour--];
            if (indegree[neighbour] == 0){
                q.push(neighbour);
            }
        }
    }
    if(cnt == n)
        return false;
    else
        return true;
}