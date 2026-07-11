#include <iostream>
#include <stack>
#include <vector>
using  namespace std;

// void reverse(string str){
//     stack <char> s;
//     for (int i = 0; i < str.length() ; i++){
//         char ch = str[i];
//         s.push(ch);
//     }
//     string ans = "";
//     while (!s.empty()){
//         char ch = s.top();
//         ans.push_back(ch);
//         s.pop();
//     }
//     cout << ans ;
// }
// void solve(stack<int> &inputStack, int count, int N){
//     if (count == N/2){
//         inputStack.pop();
//         return;
//     }
//     int num = inputStack.top();
//     inputStack.pop();
//     solve(inputStack, count+1, N);
//     inputStack.push(num);
// }
// void deleteMiddle(stack<int> &inputStack, int N){
//     int count = 0;
//     solve(inputStack, count, N);
//     // printStack(inputStack);
// }
// bool balancedParenthesisChecker(string st){
//     stack <char> brackets;
//     for (int i = 0; i < st.length(); i++){
//         if (st[i] == '(' || st[i] == '{' || st[i] == '['){
//             brackets.push(st[i]);
//         } else{
//             if (brackets.top() == '(' && st[i] == ')' ||
//                 brackets.top() == '{' && st[i] == '}' || 
//                 brackets.top() == '[' && st[i] == ']'){
//                 brackets.pop();
//             }else {
//                 return 0;
//             }
//         }
//     }
//     return 1;
// }
// void insertAtBottom(stack<int> &myStack, int x){
//     if (myStack.empty()) {
//         myStack.push(x);
//         return;
//     }
//     else {
//         int num = myStack.top();
//         myStack.pop();
//         insertAtBottom(myStack, x);
//         myStack.push(num);
//     }
// }
// void reverseStack(stack<int> &inputStack){
//     if  (inputStack.empty()){
//         return;
//     }
//     int num = inputStack.top();
//     inputStack.pop();
//     reverseStack(inputStack);
//     insertAtBottom(inputStack, num);
// }
// void sortedInsertion(stack<int> &stack, int element){
//     if  (stack.empty() || (!stack.empty() && (stack.top() < element))){
//         stack.push(element);
//         return;
//     }
//     int num = stack.top();
//     stack.pop();
//     sortedInsertion(stack, element);
//     stack.push(num);
// }
// void sortStack(stack<int> &inputStack){
//     if  (inputStack.empty()){
//         return;
//     }
//     int num = inputStack.top();
//     inputStack.pop();
//     sortStack(inputStack);
//     sortedInsertion(inputStack, num);
// }
// bool findRedundactBrackets(string &s){
//     stack <char> st;
//     for(int i = 0; i < s.length(); i++){
//         if (s[i] == '(' || s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/'){
//             st.push(s[i]);
//         }
//         else {
//             if (s[i] == ')'){
//                 bool isRedundant = true;
//                 while (st.top() != '('){
//                     char top = st.top();
//                     if (top == '+' || top == '-' || top == '*' || top == '/'){
//                         isRedundant = false;
//                     }
//                     st.pop();
//                 }
//                 if (isRedundant)
//                     return 1;                
//                 st.pop();
//             }
//         }
//     }
//     return 0;
// }
// int findMinimumCost(string s){
//     stack<char> st;
//     if (s.length() % 2 == 1){
//         return -1;
//     }
//     for (int i = 0; i < s.length(); i++){
//         if (s[i] == '{'){
//             st.push(s[i]);
//         }else {
//             if (!st.empty() && st.top() == '{'){
//                 st.pop();
//             }else{ 
//                 st.push(s[i]);
//         }
//     }
//     int closeBrackets = 0, openBrackets = 0;
//     while (!st.empty()){
//         if (st.top() == '{'){
//             openBrackets++;
//         }else {
//             closeBrackets++;
//         }
//         st.pop();
//     }
//     int ans = (closeBrackets + 1)/2 + (openBrackets + 1)/2;
//     return ans;
//     }
// }

// // Lecture 56
// vector<int> nextSmaller(vector<int> &arr, int n){
//     stack<int> smaller;
//     smaller.push(-1);
//     vector<int> ans(n);
//     for (int i = n-1; i>=0 ; i--){
//         while(smaller.top() >= arr[i]){
//                 smaller.pop();
//             }
//         // ans is stack ka top 
//         ans[i] = smaller.top();
//         smaller.push(arr[i]);
//     }
//     return ans;
// }
// vector<int> previousSmaller(vector<int> &arr, int n){
//     stack<int> smaller;
//     smaller.push(-1); // for left most element
//     vector<int> ans(n);
//     for (int i = 0; i < n ; i++){
//         while(smaller.top() >= arr[i]){
//                 smaller.pop();
//         }
//         // ans is stack ka top 
//         ans[i] = smaller.top();
//         smaller.push(arr[i]);
//     }
//     return ans;
// }
// vector<int> nextSmallerElement(vector<int> arr, int n){
//     stack<int> s;
//     s.push(-1);
//     vector<int> ans(n);
//     for (int i = n-1; i>=0 ; i--){
//         while(s.top() != -1 && arr[s.top()]  >= arr[i]){
//                 s.pop();
//             }
//         // ans is stack ka top 
//         ans[i] = s.top();
//         s.push(i);
//     }
//     return ans;
// }
// vector<int> prevSmallerElement(vector<int> arr, int n){
//     stack<int> s;
//     s.push(-1);
//     vector<int> ans(n);
//     for (int i = 0; i < n ; i++){
//         while(s.top() != -1 && arr[s.top()]  >= arr[i]){
//                 s.pop();
//             }
//         // ans is stack ka top 
//         ans[i] = s.top();
//         s.push(i);
//     }
//     return ans;
// }
// int largestRectangularArea(vector<int> &heights){
//     int n = heights.size();
//     vector<int> next(n);
//     next = nextSmallerElement(heights, n);
//     vector<int> prev(n);
//     prev = prevSmallerElement(heights, n);
//     int area = -1;
//     for(int i = 0; i < n ; i++){
//         int l = heights[i];
//         // when all are of equal height
//         if (next[i] == -1){
//             next[i] = n;
//         }
//         int b = next[i] - prev[i] - 1;
//         int newarea = l*b;
//         area = max(area, newarea);
//     }
//     return area;
// }


// Lecture 57
bool knows(vector<vector<int>> &M, int n, int a, int b){
    if (M[a][b] == 1){
        return true;
    }else {
        return false;
    }
}
int celebrity(vector<vector<int>> &M, int n){
    stack <int> s;
    for (int i = 0; i < n; i++){
        s.push(i); // pushing the row num
    }
    while (s.size() > 1){
        int a = s.top();
        s.pop();
        int b = s.top();
        s.pop();
        if (knows(M,n,a,b)){
            s.push(b);
        }else {
            s.push(a);
        }
    }
    // Step3: single element in stack is potential celebrity
    int candidate = s.top();
    int zeroCount = 0;
    for (int i = 0; i < n; i++){
        if (M[candidate][i] == 0){
            zeroCount++;
        }
    }
    if (zeroCount != n){
        return -1;
    }
    // for checking column
    int oneCount = 0;
    for (int i = 0; i < n; i++){
        if (M[i][candidate] == 1){
            oneCount++;
        }
    }
    if (oneCount != n-1){
        return -1;
    } 
    return candidate;
}
vector<int> nextSmallerElement(int* arr, int n){
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);
    for (int i = n-1; i>=0 ; i--){
        while(s.top() != -1 && arr[s.top()]  >= arr[i]){
                s.pop();
            }
        // ans is stack ka top 
        ans[i] = s.top();
        s.push(i);
    }
    return ans;
}
vector<int> prevSmallerElement(int* arr, int n){
    stack<int> s;
    s.push(-1);
    vector<int> ans(n);
    for (int i = 0; i < n ; i++){
        while(s.top() != -1 && arr[s.top()]  >= arr[i]){
                s.pop();
            }
        // ans is stack ka top 
        ans[i] = s.top();
        s.push(i);
    }
    return ans;
}
int largestRectangularArea(int heights[], int n){
    vector<int> next(n);
    next = nextSmallerElement(heights, n);
    vector<int> prev(n);
    prev = prevSmallerElement(heights, n);
    int area = -1;
    for(int i = 0; i < n ; i++){
        int l = heights[i];
        // when all are of equal height
        if (next[i] == -1){
            next[i] = n;
        }
        int b = next[i] - prev[i] - 1;
        int newarea = l*b;
        area = max(area, newarea);
    }
    return area;
}
int maxArea(int M[4][4], int n, int m){
    int area  = largestRectangularArea(M[0], m);
    for (int i = 1; i < n; i++){
        for (int j = 0; j < m; j++){
            if (M[i][j] != 0)
                M[i][j] = M[i][j] + M[i-1][j];
            else
                M[i][j] = 0;
        }
        area = max(area, largestRectangularArea(M[i], m));
    }
    return area;
}

// Lecture 58
class NStacks{
    int *arr;
    int *top;
    int *next;
    int n, s;
    int freeSpot;
    
    public: 
    // Initialising your data structure
    NStacks(int noOfStacks, int sizeOfStack){
        arr = new int[sizeOfStack];
        top = new int[noOfStacks];
        next = new int[sizeOfStack];
    }
    
    // Initialising top
    for (int i = 0; i < noOfStacks ; i++){
        top[i] = -1;
    }
    // Initialising next
    for (int i = 0; i < sizeOfStack-1; i++){
        next[i] = i + 1;
    }
    next[sizeOfStack-1] = -1;
    freeSpot = 0;
    
    bool push(int element, int mthStack){
        // checking for overflow
        if (freeSpot == -1){
            return false;
        }
        int index = freeSpot;
        freeSpot = next[index];
        arr[index] = element;
        next[index] = top[mthStack-1];
        top[mthStack-1] = index;
        return true;
    }
    
    int pop(int mthStack){
        // check underflow condition
        if (top[mthStack-1] == -1)
            return -1;
            
        int index = top[mthStack-1];
        top[mthStack-1] = next[index];
        next[index] = freeSpot;
        freeSpot = index;
        return arr[index];
    }
};

// Lecture 59
class SpecialStack{
    stack<int> s;
    int mini = 2147483647;
    
    public: 
    void push(int data){
        // for first data
        if (s.empty()){
            s.push(data);
            mini = data;
        }
        else{
            if (data < mini){
                s.push(2*data - mini);
                mini = data;
            }else {
                s.push(data);
            }
        }
    }
    int pop(){
        if (s.empty()){
            return -1;
        }
        
        int cur = s.top();
        s.pop();
        
        if (cur > mini){
            return cur;
        }
        else {
            int prevMin = mini;
            int val = 2*mini-cur;
            mini = val;
            return prevMin;
        }    
        
    }
    int top(){
        if (s.empty()){
            return -1;
        }
        
        int curr = s.top();
        if (curr < mini){
            return mini;
        }
        else {
            return curr;
        }
    }
    bool isEmpty(){
        return s.empty();
    }
    int getMin(){
        if (s.empty()){
            return -1;
        }
        return mini;
    }
};


int main() {
    string st = "{{}{}}";
    // stack <int> s;
    // s.push(1);
    // s.push(2);
    // s.push(3);
    // s.push(4);
    // s.push(5);
    // reverse(st);
    // cout << endl;
    // deleteMiddle(s,4);
    vector<vector<int>> M = {{0,1,0}, {0,0,0}, {0,1,0}};
    cout << celebrity(M, 3);
    return 0;
}






//  "Give me 100 YouTube video ideas in the luxury lifestyle and billionaire success niche. Focus on topics such as: the daily routines and habits of billionaires, expensive things owned by the rich, the psychology and mindset of wealth, luxury assets like private jets, yachts, mansions, and watches, millionaire productivity tips, luxury travel, passive income strategies used by the wealthy, and how to adopt the habits of the ultra-successful. The titles should be highly clickable, optimized for virality, include curiosity or emotional triggers, and avoid sounding too generic. Mix in listicles, comparisons, deep-dives, and storytelling formats. Keep each title under 100 characters."
// "Write a detailed, engaging YouTube video script for the following video title: '[INSERT TITLE HERE]'. The niche is luxury lifestyle, billionaire habits, and expensive things owned by the ultra-rich. The script should be written for a faceless channel using voice-over, stock footage, news clips, and AI-generated visuals. Break the script into clear sections with hooks, value-packed storytelling, and strong transitions. Include narration that sounds natural and intriguing, with occasional on-screen text suggestions and visual cue descriptions in brackets—for example: [show image of Jeff Bezos’s yacht] or [display quote: 'Success leaves clues']. Keep the tone educational, aspirational, and fast-paced without being overwhelming. Aim for 6–8 minutes of content (approx. 900–1200 words)."