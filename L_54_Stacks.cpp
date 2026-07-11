#include <iostream>
#include <stack>
using namespace std;

class Stack{
    public:
        int *arr;
        int top;
        int size;
    // behaviour 
    Stack(int size){
        this -> size = size;
        arr = new int[size];
        top = -1;
    }
    // Now Stack Functions Implementation
    void push(int element){
        if (size - top > 1){
            top++;
            arr[top] = element;
        }else {
            cout << "Stack OverFlow" << endl;
        }
    }
    void pop(){
        if (top >= 0){
            top--;
        } else {
            cout << "Stack UnderFlow" << endl;
        }
    }
    int peek(){
        if (top >= 0){
            return arr[top];
        } else {
            cout << "Stack is empty" << endl;
            return -1;
        }
    }
    bool isEmpty(){
        if (top == -1){
            return 1;
        }
        return 0;
    }
};

void printStack(stack<int> s) {
    stack<int> temp = s; 
    if (temp.empty()) {
        cout << "Stack is empty." << endl;
        return;
    }
    cout << "Stack elements (top to bottom): " << endl;
    while (!temp.empty()) {
        cout << temp.top() << endl;
        temp.pop();
    }
    cout << endl;
}

class TwoStackIn1Array{
    public:
        int *arr;
        int top1;
        int top2;
        int size;
        
    // behaviour 
    TwoStack(int size){
        this -> size = size;
        arr = new int[size];
        top1 = -1;
        top2 = size;
    }
    
    // Now Stack Functions Implementation
    void push1(int element){
        if (top2 - top1 > 1){
            top1++;
            arr[top1] = element;
        }else {
            cout << "Stack OverFlow" << endl;
        }
    }
    // WE are pushing the elements for Stack 2 from right
    void push2(int element){
        if (top2 - top1 > 1){
            top2--;
            arr[top2] = element;
        }else {
            cout << "Stack OverFlow" << endl;
        }
    }
    int pop1(){
        if (top1 >= 0){
            int ans = arr[top1];
            top1--;
            return ans;
        } else {
            return -1;
        }
    }
    int pop2(){
        if (top2 < size){
            int ans = arr[top2];
            top2++;
            return ans;
        } else {
            return -1;
        }
    }
};

// Stack using Linked List
class stack{
    public:
    Node* top;
    
    stack(){
        top = NULL;
    }
    
    void push(int data){
        Node* temp = new Node(data);
        if (top == NULL){
            top = temp;
            temp->next = NULL;
        }
        else {
            temp->next = top;
            top = temp;
        }
    }
    
    int pop(){
        if (top == NULL){
            return -1;
        }
        
        int val = top -> data;
        top = top->next;
        return val;
    }
    void printStack(){
    Node* temp = top;
    cout << "Stack: " << endl;
    while (temp != NULL){
        cout << temp -> data << endl;
        temp = temp->next;
    }
}
};
int main() {
    // stack <int> data;
    // data.push(5);
    // data.push(15);
    // data.push(25);
    // printStack(data);
    // data.pop();
    // cout << "Top element: " << data.top() << endl;
    // printStack(data);

    Stack s(5);
    s.push(12);
    s.push(22);
    cout << s.peek() << endl;
    s.pop();
    cout << s.peek() << endl;
    return 0;
}