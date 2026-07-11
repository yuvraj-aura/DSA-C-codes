void topoSortUtil(int node, vector<bool> &visited, stack<int> &s, unordered_map<int, list<int>> &adj){
    visited[node] = 1;
    for (auto neighbour : adj[node]){
        if (!visited[neighbour])
            topoSortUtil(neighbour, visited, s, adj);
    }
    // At the time of backtracking/returning 
    s.push(node);
}
vector<int> topoSort(vector<vector<int>>& edges, int v, int e){
    // create adj List
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < e; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
    }   

    // call dfs topo sort util fn for all components
    vector<bool> visited(v);
    stack<int> s;
    for (int i = 0; i < v; i++){
        if (!visited[i]){       
            topoSortUtil(i, visited, s, adj);
        }
    }

    vector<int> ans;
    while(!s.empty()){
        ans.push_back(s.top());
        s.pop();
    }
    return ans;
}

// L-91 Kahn's algo
vector<int> topologicalSort(vector<vector<int>> &edges, int v, int e){
    // create adj List
    unordered_map<int, list<int>> adj;
    for (int i = 0; i < e; i++){
        int u = edges[i][0];
        int v = edges[i][1];
        adj[u].push_back(v);
    }   

    // find all indegrees
    vector<int> indegree(v);
    for (auto i : adj){
        for (auto j : i.second){
            indegree[j]++;
        }
    }

    // 0 indeg walo ko push karo
    queue<int> q;
    for (int i = 0; i < v; i++){
        if (indegree[i] == 0){
            q.push(i);
        }
    }

    // do bfs
    vector<int> ans;
    while(!q.empty()){
        int front = q.front();
        q.pop();

        // ans me store karo
        ans.push_back(front);

        // neighbour indegree update karo
        for (auto neighbour : adj[front]){
            indegree[neighbour--];
            if (indegree[neighbour] == 0){
                q.push(neighbour);
            }
        }
    }
    return ans;
}

// L-93
vector<int> shortestPath(vector<pair<int, int>> edges, int n. int m, int s, int t){
    // create adj List
    unordered_map<int, list<int>> adj;
    for (int  i = 0; i < edges.size(); i++){
        int u = edges[i].first;
        int v = edges[i].second;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // do bfs
    unordered_map<int, bool> visited;
    unordered_map<int, int> parent;
    queue<int> q;
    q.push(s);
    parent[s] = -1;
    visited[s] = true;

    while (!q.empty()){
        int front  = q.front();
        q.pop();

        for (auto i: adj[front]){
            if (!visited[i]){
                visited[i] = true;
                parent[i] = front;
                q.push(i);
            }
        }
    }

    // prepare shortest path
    vector<int> ans;
    int curNode = t;
    ans.push_back(t);

    while(curNode != s){
        curNode = parent[curNode];
        ans.push_back(curNode);
    }
    reverse(ans.begin(), ans.end());    
    return ans;
}


// L-94
class graph{
    public:
        unordered_map<int, list<pair<int, int>> adj;

        void addEdge(int u, int v, int weight){
            pair<int, int> p = make_pair(v, weight);
            adj[u].push_back(p);
        }

        void printAdjList(){
            for (auto i : adj){
                cout << i.first << " -> ";
                for (auto j : i.second){
                    cout << "[" << j.first << ", " << j.second << "], ";
                }
                cout << endl;
            }
        }

        void dfs(int node, unordered_map<int, bool> &vis, stack<int> &topo){
            vis[node] = true;
            for (auto neighbour : adj[node]){
                if (!vis[neighbour.first]){
                    dfs(neighbour.first, vis, topo);
                }
            }
            topo.push(node);
        }
        void getShortestPath(int src, vector<int> &dist, stack<int> &topo){
            dist[src] = 0;
            while (!topo.empty()){
                int top = topo.top();
                topo.pop();

                if (!dist[top] != INT_MAX){
                    for (auto i : adj[top]){
                        if (dist[top] + i.second < dist[i.first]){
                            dist[i.first] = dist[top] + i.second;
                        }
                    }
                }
            }
        }
};

// L-95
vector<int> dijkstra(vector<vector<int>> &vec, int vertices, int edges, int src){
    unordered_map<int, list<pair<int, int>>> adj;
    for (int i = 0; i < edges; i++){
        int u = vec[i][0];
        int v = vec[i][1];
        int w = vec[i][2];
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

    // create dist arr with inf value initially
    vector<int> dist(vertices);
    for  (int i = 0; i < vertices; i++)
        dist[i] = INT_MAX;
    
    // creation of set on basis(dist, node)
    set<pair<int, int>> st;

    // initialise dist and set with src node
    dist[src] = 0;
    st.insert(make_pair(0, src));
    while (!st.empty()){
        // fetch top record
        auto top = *(st.begin());
        int nodeDistance = top.first;
        int topNode = top.second;

        // remove top record now
        st.erase(st.begin());

        // traversing on neighbours
        for (auto neighbour : adj[topNode]){
            if (nodeDistance + neighbour.second < dist[neighbour.first]){
                auto record = st.find(make_pair(dist[neighbour.first], neighbour.first));
                if (record != st.end()){
                    st.erase(record);
                }

                // distance update
                dist[neighbour.first] = nodeDistance + neighbour.second;
                // record push in set
                st.insert(make_pair(dist[neighbour.first], neighbour.first));
            }
        }
    }
    return dist;
}

int main(){
    graph g;
    g.addEdge(0, 1, 5);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 2, 2);
    g.addEdge(1, 3, 6);
    g.addEdge(2, 3, 7);
    g.addEdge(2, 4, 4);
    g.addEdge(2, 5, 2);
    g.addEdge(3, 4, -1);
    g.addEdge(4, 5, -2);
    g.printAdjList();

    int n = 6;
    // topo sort
    unordered_map<int, bool> vis;
    stack<int> s;
    for (int i = 0; i < n; i++){
        if (!vis[i]){
            g.dfs(i, vis, s);
        }
    }

    int src = 1;
    vector<int> dist(n);
    for (int i = 0; i < n; i++){
        dist[i] = INT_MAX;
    }

    g.getShortestPath(src, dist, s);
    cout << "Ans is: " << endl;
    for (int i = 0; i < dist.size(); i++){
        cout << dist[i] << " ";
    }cout << endl;   
    return 0;
}