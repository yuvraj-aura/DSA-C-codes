#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;  // this is the pointer to the next node
    // Parameterized Constructor for starting the linked list and ending it on NULL
    Node(int data) {
        this->data = data;
        this->next = NULL;
    }
    // Destructor to free the memory
    ~Node(){
        int value = this -> data;
        if (this -> next != NULL){  // memory free
            delete next;
            this -> next  = NULL;
        }
        cout << "The memory is now free for the data " << value << endl;
    }
};

// void insertAtHead(Node* &head, int data) {
//     Node* temp = new Node(data);
//     temp->next = head;
//     head = temp;
// }

void insertAtTail(Node* &tail, int data) {
    Node* temp = new Node(data);
    tail->next = temp;
    tail = temp;
}

// void insertAtPosition(Node* &head, Node* &tail, int position, int data) {
//     if (position == 1) {  // Insert at the head if position is 1
//         insertAtHead(head, data);
//         return;
//     }
//     Node* temp = head;
//     int count = 1;
//     while (count < position - 1 && temp != NULL) {
//         temp = temp->next;
//         count++;
//     }
//     if (temp == NULL) {
//         cout << "Position out of range!" << endl;
//         return;
//     }
//     // Creating a new node for the data
//     Node* nodeToInsert = new Node(data);
//     nodeToInsert->next = temp->next;
//     temp->next = nodeToInsert;
//     // Update the tail if insertion is at the end of the list
//     if (nodeToInsert->next == NULL) {
//         tail = nodeToInsert;
//     }
// }

// void printSingle(Node* head) {
//     Node* temp = head;
//     while (temp != NULL) {
//         cout << temp->data << " ";
//         temp = temp->next;
//     }
//     cout << endl;
// }

// void deletingNode(Node* &head, Node* &tail, int position){
//     if (position == 1){
//         Node* temp = head;
//         head = head -> next;
//         // starting node memory free 
//         temp -> next = NULL;
//         delete temp;
//     } else {
//         // Deleting any middle node
//         Node* curr = head;
//         Node* prev = NULL;
//         int counter = 1;
//         while (counter < position){
//             prev = curr;
//             curr = curr -> next;
//             counter++;
//         }
//         prev -> next = curr-> next;
//         curr -> next = NULL;
//         delete curr;
//         if (prev -> next == NULL){
//             tail = prev;
//         }
//     }
// }



// Doubly linked list
class doubleNode{
    public: 
    int data;
    doubleNode* prev;
    doubleNode* next;

    // Constructor
    doubleNode(int data){
        this -> data = data;
        this -> prev = NULL;
        this -> next = NULL;
    }
    // Destructor
    ~doubleNode(){
        int value = this -> data;
        if(next != NULL){
            delete next;
            next = NULL;
        }
        cout << "The memory is now free for the data " << value << endl;
    }
};
void printDouble(doubleNode* head){
    doubleNode* temp = head;
    while (temp != NULL){
        cout << temp -> data << ", ";
        temp = temp -> next;
    }cout << endl;    
}
void getLenth(doubleNode* head){
    doubleNode* temp = head;
    int len = 0;
    while (temp != NULL){
        len++;
        temp = temp -> next;
    }cout << "Length is: " << len << endl;     
}
void insertAtHeadDouble(doubleNode* &head, int data){
    if (head == NULL){
        doubleNode* temp = new doubleNode(data);
        head = temp;
    }else{
        doubleNode* temp = new doubleNode(data);
        temp -> next = head;
        head -> prev = temp;
        head = temp;
    }
    
}
void insertAtTailDouble(doubleNode* &tail, int data){
    if (tail == NULL){
        doubleNode* temp = new doubleNode(data);
        tail = temp;
    }else{
        doubleNode* temp = new doubleNode(data);
        tail -> next = temp;
        temp -> prev = tail;
        tail = temp;
    }
}
void insertAtPositionDoble(doubleNode* &head, doubleNode* &tail, int position, int data) {
    if (position == 1) {  // Insert at the head if position is 1
        insertAtHeadDouble(head, data);
        return;
    }
    doubleNode* temp = head;
    int count = 1;
    while (count < position - 1 && temp != NULL) {
        temp = temp->next;
        count++;
    }
    if (temp == NULL) {
        cout << "Position out of range!" << endl;
        return;
    }
    // Creating a new node for the data
    doubleNode* nodeToInsert = new doubleNode(data);
    nodeToInsert -> next = temp -> next;
    temp ->  next -> prev = nodeToInsert;
    temp -> next = nodeToInsert;
    nodeToInsert -> prev = temp;
    // Update the tail if insertion is at the end of the list
    if (nodeToInsert->next == NULL) {
        tail = nodeToInsert;
    }
}
void deletingdoubleNode(doubleNode* &head, doubleNode* &tail, int position){
    if (position == 1){
        doubleNode* temp = head;
        temp -> next -> prev= NULL;
        head = temp -> next;
        // starting node memory free
        temp -> next = NULL;
        delete temp;
    } else {
        // Deleting any middle or last node
        doubleNode* curr = head;
        doubleNode* prev = NULL;
        int counter = 1;
        while (counter < position){
            prev = curr;
            curr = curr -> next;
            counter++;
        }
        curr -> prev = NULL;
        prev -> next = curr -> next;
        curr -> next = NULL;
        delete curr;
        if (prev -> next == NULL){
            tail = prev;
        }
    }
}

// Circular linked list
class circularNode{
    public: 
    int data;
    circularNode* next;
    // Constructor
    circularNode(int data){
        this -> data = data;
        this -> next = NULL;
    }
    // Destructor
    ~circularNode(){
        int value = this -> data;
        if(this -> next != NULL){
            delete next;
            next = NULL;
        }
        cout << "The memory is now free for the data " << value << endl;
    }
};
void printCircular(circularNode* tail){
    circularNode* temp = tail;
    if (tail == NULL) {
        cout << "List is empty"  << endl;
        return;
    } 
    do{
        cout << tail -> data << " ";
        tail = tail -> next;
    } while (tail != temp); 
    cout << endl; 
}
void insertAfterelement(circularNode* &tail, int element, int data) {
    if (tail == NULL) {
        circularNode* newNode = new circularNode(data);
        tail = newNode;
        newNode -> next = newNode;
    } else {
        // Assuming the element is present
        circularNode* curr = tail;
        while (curr -> data != element) {
            curr = curr -> next;
        }
        
        //element found and curr representing element node
        circularNode* temp = new circularNode(data);
        temp -> next = curr -> next;
        curr ->  next = temp;
    }
}
void deletingCircularNode(circularNode* &tail, int value){
    if (tail == NULL) {
        cout << "List is empty"  << endl;
        return;
    } else {
        // assuming element is present
        circularNode* prev = tail;
        circularNode* curr = prev -> next;
        while (curr -> data != value){
            prev = curr;
            curr = curr -> next;
            if (curr == tail){
                cout << "Sorry the element is not present" << endl;
            }
        }
        prev -> next = curr -> next;
        // If single node present
        if (curr == prev){
            tail = NULL;
        }
        // For more than a one node
        if (tail == curr){
            tail = prev;
        }
        curr -> next = NULL;
        delete curr;
    }
}

int main() {
    // Creating a new node
    // Node* node1 = new Node(10);
    // // Pointing head to the first node
    // Node* head = node1;
    // // Pointing tail to the first node
    // Node* tail = node1;

    // printSingle(head);  // Should print: 10
    // insertAtTail(tail, 15);
    // printSingle(head);  // Should print: 10 15
    // insertAtTail(tail, 25);
    // printSingle(head);  // Should print: 10 15 25
    // insertAtPosition(head, tail, 3, 22);
    // printSingle(head);  // Should print: 10 15 22 25
    // cout << endl;
    // deletingNode(head, tail, 2);
    // printSingle(head);
    // cout << "Head Node: " << head -> data << endl;
    // cout << "Tail Node: " << tail -> data << endl;



    // Double linked list
    // doubleNode* node1 = new doubleNode(10);
    // doubleNode* head = node1;
    // doubleNode* tail = node1;

    // // insertAtHeadDouble(head, 11);
    // // insertAtHeadDouble(head, 13);
    // // insertAtHeadDouble(head, 16);
    // // printDouble(head);
    // insertAtTailDouble(tail, 11);
    // insertAtTailDouble(tail, 13);
    // insertAtTailDouble(tail, 16);
    // printDouble(head);
    // insertAtPositionDoble(head, tail, 3, 100);
    // printDouble(head);
    // deletingdoubleNode(head, tail, 5);
    // cout << "Head is: " << head -> data << endl;
    // cout << "Tail is: " << tail -> data << endl;

    // Circular linked list
    circularNode* node1 = NULL;
    circularNode* tail = node1;
    insertAfterelement(tail, 5,3);
    printCircular(tail); /*
    insertAfterelement(tail, 3,5);
    printCircular(tail);
    insertAfterelement(tail, 5,7);
    printCircular(tail);
    insertAfterelement(tail, 7, 9);
    printCircular(tail);
    insertAfterelement(tail, 5,8);
    printCircular(tail); */
    deletingCircularNode(tail, 3);
    printCircular(tail);
    return 0;
}
