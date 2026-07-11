int kthSmallest(int arr[], int size, int k){
    priority_queue<int> pq;
    // step1: create k sized heap
    for (int i = 0; i < k; i++){
        pq.push(arr[i]);
    }
    
    // step2: if remaining element samller than root node
    for(int i = k; i < size; i++){
        if (pq.top() > arr[i]){
            pq.pop();
            pq.push(arr[i]);
        }
    }
    
    // step3: ans = pq.top()
    return pq.top();
}

int countNodes(node* root){
    if (root == NULL) return 0;
    
    int ans = 1 + countNodes(root->left) + countNodes(root->right);
    return ans;
}
bool isCBT(node* root, int index, int cnt){
    if (root == NULL)
        return true;

    if (index >= cnt)   
        return false;
    else{
        bool left = isCBT(root->left, 2*index + 1, cnt);
        bool right = isCBT(root->right, 2*index + 2, cnt);
        return (left && right);
    }
}

bool isMaxOrder(node* root){
    // leaf node
    if (root->left == NULL and root->right == NULL)
        return true;
    if (root->right == NULL){
        return (root->data > root->left->data);
    }
    else{
        bool left = isMaxOrder(root->left);
        bool right = isMaxOrder(root->right);
        return (left && right && (root->data > root->left->data) && (root->data > root->right->data)) 
    }
}

bool isHeap(node* root){
    int index = 0;
    int totalNodes = countNodes(root);
    if (isCBT(root, index, totalNodes) ** isMaxOrder(root)){
        return true;
    }else{
        return false;
    } 
}

void mergeTwoHeap(vector<int> &a, vector<int> &b, int asize, int bsize){
    vector<int>  ans;
    // Step1: merge two vectors
    for (auto i : a)
        ans.push_back(i);
    for(auto i:b)
        ans.push_back(i);
        
    // Step2: heapify the merge vector
    int size = ans.size();
    for(int i = size/2-1; i >= 0; i--){
        heapify(ans, size, i);
    }
    
    for(auto i : ans){
        cout << i << ", ";
    }
}

void inorder(node* root, vector<int>& inord){
    if (root == NULL)
        return;
    inorder(root->left, inord);
    inord.push_back(root->data);
    inorder(root->right, inord);
}
void preorderFill(node* root, vector<int>& inord, int index){
    if (root == NULL)
        return;
        
    root->data = inord[index++];
    preorderFill(root->left, inord, index);
    preorderFill(root->right, inord, index);
}
void bstToHeap(node* root){
    vector<int> inord;
    // step1: bst to inorder
    inord(root, inord);
    int index = 0;
    // step2:  inorder to heap
    inordToHeap(root, inord, index);
}


// L-76
int getKthLargest(int arr[], int size, int k){
    vector<int> ans;
    for (int i = 0; i < size; i++){
        int sum = 0;
        for (int k = i; k < size; k++){
            sum += arr[k];
            ans.push_back(sum);
        }
    }
    sort(ans.begin(), ans.end());
    return ans[ans.size()-k];
}
int kthLargest(int arr[], int size, int k){
    priority_queue<int, vector<int>, greater<int> > mini;
    for (int i = 0; i < size; i++){
        int sum = 0;
        for (int j = i; j < size; j++){
            sum += arr[j];
            if (mini.size() < k){
                mini.push(sum);
            }
            else{
                if (sum > mini.top()){
                    mini.pop();
                    mini.push(sum);
                }
            }
        }
    }
    return mini.top();
}

class node{
    public: 
        int data;
        int row;
        int col;
    node(int value, int rows, int cols){
        data = value;
        row = rows;
        col = cols;
    }
};
class compare{
    public: 
    bool operator()(node* a, node* b){
        return a->data > b->data;
    }
};
vector<int> mergeSortedArrays(vector<vector<int>>& arr, int k){
    priority_queue<node*, vector<node*>, compare> minHeap;
    // step1: saare arr ke first element insert karo
    for (int i = 0; i < k; i++){
        node* temp = new node(arr[i][0], i, 0);
        minHeap.push(temp);
    }
    vector<int> ans;
    
    // step2;
    while (minHeap.size() > 0){
        node* temp = minHeap.top();
        ans.push_back(temp->data);
        minHeap.pop()
    
        int i = temp -> row;
        int j = temp -> col;
        
        if (j + 1 < arr[i].size()){
            node* next = new node(arr[i][j+1], i, j+1);
            minHeap.push(next);
        }
    }
    return ans;
}

class node{
    public:
        int data;
        node* next;

    node(int value){
        data = value;
        next = NULL;
    }
};
class Compare{
    public: 
        bool operator()(node<int>* a, node<int>* b){
            return a->data > b->data;
        }
};
node<int>* mergeKLists(vector<node<int>*>& listArr){
    priority_queue<node<int>*, vector<node<int>*>, compare> minHeap;
    
    int k = listArr.size();
    if (k == 0)
        return NULL;
    // step1:
    for (int i = 0; i < k; i++){
        if (listArr[i] != NULL){
            minHeap.push(listArr[i]);
        }
    }
    node<int>* head = NULL;
    node<int>* tail = NULL;
    while (minHeap.size() > 0){
        node<int>* top = minHeap.top();
        minHeap.pop();
        if (top -> next != NULL){
            minHeap.push(tail->next);
        }
        if (head == NULL){ // ans LL is empty
            head = top;
            tail = top;
            
        } 
        else{ // insert at LL
            tail -> next = top;
            tail = top;
        }
    }
    return head;
}


// L-77
#include<limits.h>
class node{
    public: 
        int data, row, col;
        
    node(int value, int r, int c){
        data = value;
        row = r;
        col = c;
    }
};
class compare{
    public: 
        bool operator()(node* a, node* b){
            return a->data > b->data;
        }
};
int kSorted(vector<vector<int>>& a, int size, int k){
    int mini = INT_MAX, maxi = INT_MIN;
    priority_queue<node*, vector<node*>, compare> minHeap;
    
    // step1: creating min heap for starting element of each list and tracking mini/maxi value
    for(int i = 0; i < k; i++){
        int element = a[i][0];
        mini = min(mini, element);
        maxi = max(maxi, element);
        minHeap.push(new node(element, i, 0));
    }
    int start = mini, end = maxi;
    // process ranges
    while (!minHeap.empty()){
        node* temp = minHeap.top(); // fetching mini
        minHeap.pop();
        mini = temp -> data;
        // ranges or ans updation
        if (maxi - mini < end - start){
            start = mini;
            end = maxi;
        }
        // next element exists
        if (temp->col + 1 < size){
            maxi = max(maxi, a[temp->row][temp->col + 1]);
            minHeap.push(new node(a[temp->row][temp->col + 1], temp->row, temp->col + 1))
        }
        else{ // next element doesn't exists
            break;
        }
    }
    return end - start + 1;
}

int signum(int a, int b){
    if (a == b)
        return 0;
    else if(a > b)
        return 1;
    else
        return -1;
}

void callMedian(int element, priority_queue<int>& maxi, priority_queue<int, vector<int>, greater<int>>& mini, int& median){
    switch(signum(maxi.size(), mini.size())){
        case 0: if (element > median){
                    mini.push(element);
                    median = mini.top();
                } 
                else{
                    maxi.push(element);
                    median = maxi.top();
                }
                break;
        case 1: if (element > median){
                    mini.push(element);
                    median = (mini.top() + maxi.top())/2;
                }
                else{
                    mini.push(maxi.top());
                    maxi.pop();
                    maxi.push(element);
                    median = (mini.top() + maxi.top())/2;
                }
                break;
        
        case -1: if (element > median){
                    maxi.push(mini.top());
                    mini.pop();
                    mini.push(element);
                    median = (mini.top() + maxi.top())/2;
                }
                else{
                    maxi.push(element);
                    median = (mini.top() + maxi.top())/2;
                }
                break;
    }
}

vector<int> findMedian(vector<int>& arr, int size){
    vector<int> ans;
    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, greater<int> > minHeap;
    int median = 0;
    
    for (int i = 0; i < size; i++){
        callMedian(arr[i], maxHeap, minHeap, median);
        ans.push_back(median);
    }
    return ans;
}


int main() {
    int size;
    cout << "Size of array: ";
    cin >> size;
    int arr[size];
    cout << "Enter " << size << " elements for array: ";
    for (int i = 0; i < size; i++){
        cin >> arr[i];
    }
    cout << "Kth smallest: " << kthSmallest(arr, size, 4);
    return 0;
}