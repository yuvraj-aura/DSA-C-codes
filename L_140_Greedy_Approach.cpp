static bool compare(pair<int, int> a, pair<int, int> b){
    return a.second < b.second;
}

int accommodateN_Meeting(int start[], int end[], int n){
    vector<pair<int, int>> meetingTime;
    for (int i = 0; i < n; i++){
        meetingTime.push_back(make_pair(start[i], end[i]));
    }
    sort(meetingTime.begin(), meetingTime.end(), compare);
    int count = 1;
    int endTime = meetingTime[0].second;
    for (int i = 1; i < n; i++){
        if (meetingTime[i].first >= endTime){
            count++;
            endTime = meetingTime[i].second;
        }
    }
    return count;
}

vector<int> candyStore(int candies[], int N, int K){
    sort(candies, candies+N);
    int mini = 0;
    int buy = 0;
    int free = N-1;
    while (buy <= free){
        mini = mini + candies[buy];
        buy++;
        free = free-K;
    }
    int maxi = 0;
    buy = N-1;
    free = 0;
    while (free<=buy){
        maxi = maxi + candies[buy];
        buy--;
        free = free+K;
    }
    return {mini, maxi};
}

int minDays(int S, int N, int M){
    int sunday = N/7;
    int buyingDays = S-sunday;
    int totalFood = S*M;
    int ans = 0;
    if (totalFood % N == 0){
        ans = totalFood/N;
    }else{
        ans = totalFood/N + 1;
    }
    // When N > S and M = 1
    if (ans <= buyingDays){
        return ans;
    }
    else{
        return -1;
    }
}

string reverseWords(string s){
    string ans = "";
    string temp = "";
    for(int i = s.length()-1; i >= 0; i--){
        if (s[i] == '.'){
            reverse(temp.begin(), temp.end());
            ans += temp;
            ans.push_back('.');
            temp = '';
        }else{
            temp.push_back(s[i]);
        }
    }
    reverse(temp.begin(), temp.end());
    ans += temp;    
    return ans;
}

long long findMinDiff(vector<long long> packetSize, long long n, long long M){
    sort(packetSize.begin(), packetSize.end());
    long long ans = INT_MAX;
    int i = 0;
    int j = M-1;
    while(j < n){
        long long diff = packetSize[j] - packetSize[i];
        ans = min(ans, diff);
        i++;
        j++;
    }
    return ans;
}

long long minCost(long long arr[], long long n){
    priority_queue<long long, vector<long long>, greater<long long>> minHeap;
    for (int i = 0; i < n; i++){
        minHeap.push(arr[i]);
    }
    long long cost = 0;
    while (minHeap.size() > 1){
        long long first = minHeap.top();
        minHeap.pop();
        long long sec = minHeap.top();
        minHeap.pop();
        int mergeLen = first + sec;
        cost += mergeLen
        minHeap.push(mergeLen);
    }
    return cost;
}

class node{
    public:
    int data;
    node* left;
    node* right;
    
    node(int val){
        data = val;
        left = NULL;
        right = NULL;
    }
};
class compare{
    public: 
    bool operator()(node* a, node* b){
        return a->data > b->data;
    }
};
void traverse(node* root, vector<string> &ans, string temp){
    if(root->left == NULL && root->right == NULL){
        ans.push_back(temp);
        return;
    }
    traverse(root->left, ans, temp +'0');
    traverse(root->right, ans, temp +'1');
}
vector<string> huffmanCoding(string S, vector<int> f, int n){
    priority_queue<node*, vector<node*>, compare> minheap;
    // inserting values into min heap
    for(int i = 0; i < n; i++){
        node* temp = new node(f[i]);
        minheap.push(temp);
    }
    while (minheap.size() > 1){
        node* left = minheap.top();
        minheap.pop();
        node* right = minheap.top();
        minheap.pop();
        node* newNode = new node(left->data + right->data);
        newNode->left = left;
        newNode->right = right;
        minheap.push(newNode);
    }
    node* root = minheap.top();
    vector<string> ans;
    string temp = ""; 
    traverse(root, ans, temp);
    return ans;
}

struct Item{
    int value;
    int weight;
};
static bool compare(pair<double, Item> a, pair<double, Item> b){
    return a.first > b.first;
}
double fractionalKnapSack(int W_K, Item arr[], int n){
    vector<pair<double, Item> > v;
    for (int i = 0; i < n; i++){
        double perUnitValue = (1.0*arr[i].value)/arr[i].weight;
        pair<double, Item> p = make_pair(perUnitValue, arr[i]);
        v.push_back(p);
    }
    sort(v.begin(),v.end(), compare);
    
    double totalValue = 0;
    for (int i = 0; i < n; i++){
        if (v[i].second.weight > W_K){
            // we can take fraction of items
            totalValue += W_K*v[i].first;
            W_K = 0;
        }
        else{
            totalValue += v[i].second.value;
            W_K = W_K - v[i].second.weight;
        }
    }
    return totalValue;
}

struct job{
    int id;
    int deadline;
    int profit;
};
static bool cmp(job a, job b){
    return a.profit > b.profit;
}
vector<int> JobScheduling(job arr[],int n){
    sort(arr, arr+n, cmp);
    int maxDeadLine = INT_MIN;
    for (int i = 0; i < n; i++){
        maxDeadLine = max(maxDeadLine, arr[i].deadline);
    }
    
    vector<int> schedule(maxDeadLine+1, -1);
    int count = 0;
    int maxProfit = 0;
    for (int i = 0; i < n; i++){
        int currProfit = arr[i].profit;
        int currJobID = arr[i].id;
        int currDead = arr[i].deadline;
        
        for (int k = currDead; k > 0; k--){
            if (schedule[k] == -1){
                count++;
                maxProfit += currProfit;
                schedule[k] = currJobID;
                break;
            }
        }
    }
    vector<int> ans;
    ans.push_back(count);
    ans.push_back(maxProfit);
    return ans;
}
int main(){
    int n = 6;
    int start[] = {1,3,0,5,8,5};
    int end[] = {2,4,6,7,9,9};
    cout << accommodateN_Meeting(start, end, n);

    int candies[] = {3,2,1,4};
    vector<int> ans = candyStore(candies, 4,2);

    vector<int> f = {5,9,12,13,16,45};
	vector<string> finalans = huffmanCoding("abcdef", f, 6);

    Bag1.value = {60,100,120};
    Bag1.weight = {10,20,30};
    Item arr[3];
    arr[0].value = 60;
    arr[0].weight = 10;
    double ans = fractionalKnapSack(50, arr, 3);

    Jobs = {(1,4,20),(2,1,10),(3,1,40),(4,1,30)};
    vector<int> ans = JobScheduling(arr, 4);
}