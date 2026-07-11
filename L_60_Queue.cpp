#include <iostream>
#include<queue>
#include<string>
#include<unordered_map>
using namespace std;

class Queue{
    int* arr;
    int size;
    int qfront;
    int rear;
    
    public:
    //  Initialising the constructor
    Queue(int size){
        this -> size = size;
        arr = new int[size];
        qfront = 0;
        rear = 0;
    }
    bool isEmpty(){
        if (rear == qfront){
            return true;
        }else {
            return false;
        }
    }
    void enqueue(int data){
        if (rear > size-1){
            cout << "Queue overflow" << endl;
            return;
        }
        else {
            arr[rear] = data;
            rear++;
        }
    }
    int dequeue(){
        if (qfront == rear){
            cout << "Queue UnderFlow" << endl;
            return -1;
        }
        else {
            int frontEl = arr[qfront];
            qfront++;
            if (qfront == rear){
                qfront = 0;
                rear = 0;
            }
            return frontEl;
        }
    }
    int front(){
        if (qfront == rear){
            return -1;
        }
        else {
            return arr[qfront];
        }
    }
    
};
class CircularQueue{
    int* arr;
    int size;
    int qfront;
    int rear;
    
    public:
    //  Initialising the constructor
    CircularQueue(int size){
        this -> size = size;
        arr = new int[size];
        qfront = -1;
        rear = -1;
    }
    bool enqueue(int data){
        if ((rear == (qfront-1)%(size-1)) || 
        (qfront == 0 && rear == size-1)){
            cout << "Queue is full";
            return false; 
        }
        else if (qfront == -1){ // first element to push
            qfront = rear = 0;
        }
        else if (rear == size-1 && qfront != 0){
            rear = 0;
        }
        else {
            rear++;
        }
        arr[rear] = data;
        return true; 
    }
    int dequeue(){
        if (qfront == -1){ // to check queue is empty
            cout << "Queue UnderFlow so: ";
            return -1;
        }
        int frontEl = arr[qfront];
        qfront++;
        if (qfront == rear){ // if single element is present
            qfront = rear = -1;
        }
        else if (qfront == size-1){
            qfront = 0;  // to maintain cyclic nature
        }
        else {
            qfront++;
        }
        return frontEl;
    }
};
class DeQueue{
    int* arr;
    int size;
    int front;
    int rear;
    
    public:
    //  Initialising the constructor
    DeQueue(int size){
        this -> size = size;
        arr = new int[size];
        front = -1;
        rear = -1;
    }
    bool push_front(int data){
        if ((rear == (front-1)%(size-1)) || 
        (front == 0 && rear == size-1)){
            cout << "Queue is full";
            return false; 
        }
        else if (front == -1){ // first element to push
            front = rear = 0;
        }
        else if (front == 0 && rear != size-1){ // to maitain cyclic nature
            front = size-1;
        }
        else {
            front--;
        }
        arr[front] = data;
        return true; 
    }
    bool push_back(int data){
        if (isFull()){
            cout << "Queue is full";
            return false; 
        }
        else if (front == -1){ // first element to push
            front = rear = 0;
        }
        else if (rear != size-1 && front != 0){
            rear = 0;
        }
        else {
            rear++;
        }
        arr[rear] = data;
        return true; 
    }
    int pop_front(){
        if (front == -1){ // to check queue is empty
            cout << "Queue is empty so: ";
            return -1;
        }
        int frontEl = arr[front];
        if (front == rear){ // if single element is present
            front = rear = -1;
        }
        else if (front == size-1){
            front = 0;  // to maintain cyclic nature
        }
        else { // normal flow
            front++;
        }
        return frontEl;
    }
    int pop_back(){
        if (isEmpty()){ // to check queue is empty
            cout << "Queue UnderFlow so: ";
            return -1;
        }
        int rearEl = arr[rear];
        if (front == rear){ // if single element is present
            front = rear = -1;
        }
        else if (rear == 0){
            rear = size-1;  // to maintain cyclic nature
        }
        else {
            rear--;
        }
        return rearEl;
    }
    int getFront(){
        if (isEmpty()){
            return -1;
        }
        return arr[front];
    }
    int getRear(){
        if (isEmpty()){
            return -1;
        }
        return arr[rear];
    }
    bool isEmpty(){
        if (front == -1){
            return true;
        }else {
            return false;
        }
    }
    bool isFull(){
        if ((front != 0 && rear == (front-1)&(size-1)) || (front == 0 && rear == size-1)){
            return true;
        }
        return false;
    }
};
class QueueLL{
    public:
        Node* front;
        Node* rear;

        Queue() : front(nullptr), rear(nullptr) {}

        void push(int x) {
            Node* temp = new Node(x);
            temp->next = nullptr;              // new tail has no next
            if (rear == nullptr) {             // empty queue
                front = rear = temp;
            } else {
                rear->next = temp;             // link old tail to new node
                rear = temp;                   // move rear
            }
        }

        int pop() {
            if (front == nullptr) {
                cout << "Queue UnderFlow" << endl;
                return -1;
            }
            Node* node = front;
            int val = node->data;
            front = front->next;               // advance front
            if (front == nullptr) rear = nullptr; // queue became empty
            delete node;                       // free memory
            return val;
        }

        void printQueue() {
            if (front == nullptr) {
                cout << "Queue UnderFlow" << endl;
                return;
            }
            for (Node* t = front; t != nullptr; t = t->next) {
                cout << t->data << " ";
            }
            cout << endl;
        }

        ~Queue() { while (front) pop(); }      // optional: clean up
};

// Lecture 61
void printQueue(queue<int> q){
    while (!q.empty()){
        cout << q.front() << ", ";
        q.pop();
    }
}
void reverseQueue(queue<int> q){
    /* stack<int> s;
    while (!q.empty()){
        s.push(q.front());
        q.pop();
    }
    while (!s.empty()){
        q.push(s.top());
        s.pop();
    }   */

    if (q.empty()){
        return;
    }
    int first = q.front();
    q.pop();
    reverseQueue(q);
    q.push(first);
}

void printFirstNegatveInteger(long long int arr[], long long int windowSize, long long int size){
    deque<long long int> d;
    vector<long long> ans;
    // process first window of k size
    for (int i = 0; i < windowSize; i++){
        if (arr[i] < 0)
            d.push_back(i);
    }
    // store answer of first k sized window    
    if (d,size() > 0){
        ans.push_back(A[d.front()]);
    }else {
        ans.push_back(0);
    }
    // process for remaining window
    for(int i= windowSize; i < size; i++){
        // removal of element
        if (!d.empty() &&  i-d.front() >= windowSize ){
            d.pop_front();
        }
        // Addition
        if (A[i] < 0){
            d.push_back(i);
        }
        if (d,size() > 0){
            ans.push_back(A[d.front()]);
        }else {
            ans.push_back(0);
        }
    }
}
void reverseFirstKElements(queue<int> q, int reverseNum){
    stack<int> s;
    // push first k elements into stack
    for (int i = 0; i < reverseNum; i++){
        s.push(q.front());
        q.pop();
    }
    // fetch from stack and push into q
    while (!s.empty()){
        q.push(s.top());
        s.pop();
    }
    // Fetch first n-k elements from q and push back
    for (int i = 0; i < q.size()-reverseNum; i++){
        int head = q.front();
        q.pop();
        q.push(head);
    }
    while(!q.empty()){
        cout << q.front() << ", ";
        q.pop();
    }
}
string firstNonRepeatingChar(string s){
    unordered_map<char, int> count;
    queue<int> q;
    string ans = "";
    for (int i = 0; i < s.length(); i++){
        char ch = s[i];
        // count increase karo;
        count[ch]++;
        // q me push karo
        q.push(ch);
        while(!q.empty()){
            if (count[q.front()] > 1){
                // this shold be the repeating character so we need to pop it
                q.pop();
            }
            else{
                // found non-repeating char
                ans.push_back(q.front());
                break;
            }
        }
        // Two cases for arriving here, either q is empty or breaked through while 
         if (q.empty())
             ans.push_back('#');
    }
    return ans;
}

struct petrolPump{
    int petrol;
    int distance;
};
int tour(petrolPump p[], int size){
    int deficit = 0;
    int balance = 0;
    int start = 0;
    // travesing given array
    for (int i = 0; i < n; i++) {
        balance += p[i].petrol - p[i].distance;
        if (balance < 0){
            deficit += balance;
            start = i + 1;
            balance = 0;
        }
    }
    if (deficit + balance >= 0){
        return start;
    }
    else{
        return -1;
    }
}

void interleaveQuQ(queue<int> d, int size){
    queue<int> t;
    for(int i = 0; i < size/2; i++){
        t.push(d.front());
        d.pop();
    }
    while (!t.empty()){
        int val = t.front();
        t.pop();
        d.push(val);
        
        int val2 = d.front();
        d.pop();
        d.push(val2);
    }
}
void interleaveQuS(queue<int> d, int size){
    stack<int> s;
    for(int i = 0; i < size/2; i++){
        s.push(d.front());
        d.pop();
    }
    while (!s.empty()){
        int val = s.top();
        s.pop();
        d.push(val);
    }
    for(int i = 0; i < size/2; i++){
        d.push(d.front());
        d.pop();
    }
    for(int i = 0; i < size/2; i++){
        s.push(d.front());
        d.pop();
    }
    while (!s.empty()){
        int val = s.top();
        s.pop();
        d.push(val);
        
        d.push(d.front());
        d.pop();
    }
}

class KQueue{
    public: 
        int size;
        int no_queue;
        int *arr;
        int *front;
        int *rear;
        int freespot;
        int *next;
        
    public: 
        KQueue(int size, int no_queue){
            this -> size = size;
            this -> no_queue = no_queue;
            front = new int[no_queue];
            rear = new int[no_queue];
            for(int i = 0; i < no_queue; i++){
                front[i] = -1;
                rear[i] = -1;
            }
            next = new int[size];
            for(int i = 0; i < size; i++){
                next[i] = i+1;
            }
            next[size-1] = -1;
            arr = new int[size];
            freespot = 0;
        }
        
        void enqueue(int data, int qn){
            // overflow 
            if (freespot == -1){
                cout << "No Empty space available" << endl;
                return;
            }
            // find first free index
            int index = freespot;
            // update freespot
            freespot = next[index];
            // check whether first element
            if (front[qn-1] == -1){
                front[qn-1] = index;
            }
            else {
                // link new element to prev element
                next[rear[qn-1]] = index;
            }
            // update next
            next[index] = -1;
            // update rear
            rear[qn-1] = index;
            // push element
            arr[index] = data;
        }
        
        int dequeue(int qn){
            // underflow
            if (front[qn-1] == -1){
                cout << "Queue UnderFlow" << endl;
                return -1;
            }
            // find index to pop
            int index = front[qn-1];
            // front ko aage badhao
            front[qn-1] = next[index];
            // freeslowts ko manage karo
            next[index] = freespot;
            freespot = index;
            return arr[index];
        }
};

void sumOfMaxMinKsize(int arr[], int size, int k){ // TC: O(n)
    deque<int> maxi(k);
    deque<int> mini(k);
    
    // Addition of first k size window
    for (int i = 0; i < k; i++){
        while (!maxi.empty() && arr[maxi.back()] <= arr[i]){
            maxi.pop_back();
        }
        while (!mini.empty() && arr[mini.back()] >= arr[i]){
            mini.pop_back();
        }
        maxi.push_back(i);
        mini.push_back(i);
    }
    
    int ans = 0;
    // adding max and min of first window
    ans += arr[maxi.front()] + arr[mini.front()];

    // remaining windows ko process karenge
    for(int i = k; i < size; i++){
        // traversing next window
        // removal of front element
        while(!maxi.empty() && i - maxi.front() >= k){
            maxi.pop_front();
        }
        while (!mini.empty() && i - mini.front() >= k){
            mini.pop_front();
        }
        
        // addition
        while (!maxi.empty() && arr[maxi.back()] <= arr[i]){
            maxi.pop_back();
        }
        while (!mini.empty() && arr[mini.back()] >= arr[i]){
            mini.pop_back();
        }
        maxi.push_back(i);
        mini.push_back(i);
        
        // addition of k sized window in each iteration
        ans += arr[maxi.front()] + arr[mini.front()];
    }
    cout << ans;
}

int main() {
    deque<int> d;

    KQueue q(10, 3);
    q.enqueue(10,1);
    q.enqueue(15,1);
    q.enqueue(20,2);
    q.enqueue(25,1);
    q.enqueue(30,2);

    q.dequeue(1);
    q.dequeue(2);
    q.dequeue(1);
    q.dequeue(1);
    q.dequeue(2);

    int size = 7;
    int arr[size] = {2,5,-1,7,-3,-1,-2};
    sumOfMaxMinKsize(arr, size, 4);

    
    return 0;
}