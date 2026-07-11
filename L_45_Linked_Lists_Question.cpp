#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;
class Node{
    public:
    int data;
    Node* next;
    Node* random;
    Node(int data){
        this -> data = data;
        this -> next = NULL;
        this -> random = NULL;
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
void print(Node*& head){
    Node* temp = head;
    while (temp!= NULL){
        cout << temp -> data << ", ";
        temp = temp -> next;
    } cout << endl;
}
void insertAtTail(Node* &head, Node* &tail, int data) {
    Node* temp1 = new Node(data);
    if (head == NULL)
        head = temp1;
    if (tail == NULL){
        tail = temp1;
    }
    tail -> next = temp1;
    tail = temp1;
}

// Lecture 45

// Node* reverse(Node* &head){//TC: O(n) & SC: O(1)
//     if (head == NULL || head -> next == NULL){
//         return head;
//     }
//     Node* cur = head;
//     Node* prev = NULL;
//     while (cur != NULL){
//         Node* forw = cur -> next;
//         cur -> next = prev;
//         prev = cur;
//         cur = forw;
//     }
//     return prev;
// }

// void reverseRecursive2(Node* &head, Node* prev, Node* curr){
//     if (curr == NULL){
//         head = prev;
//         return;
//     }
//     reverseRecursive(head, curr, curr->next);
//     curr -> next = prev;
// }

// Node* reverseRecursive3(Node* head){
//     if (head == NULL || head -> next == NULL){
//         return head;
//     }
//     Node* chotahead = reverseRecursive3(head->next);
//     head -> next -> next = head;
//     head -> next = NULL;
//     return chotahead;
// }  // All recursive sol have// TC: O(n) & SC: O(n) because of stack 

// void reverseRecursively2(Node* head){
//     Node* curr = head;
//     Node* prev = NULL;
//     // reverseRecursive(head, prev, curr);
//     Node* ans = reverseRecursive3(head);
//     print(ans);
// }

// int getLength(Node* head){
//     int len = 0;
//     while (head != NULL){
//         len++;
//         head = head -> next;
//     }
//     return len;
//     delete head;
// }
// void middleElement(Node* head){
//     Node* temp = head;
//     int len = getLength(head);
//     int ct = 0;
//     while (ct < len/2){
//         temp = temp -> next;
//         ct++;
//     }
//     cout << temp -> data;
// }

Node* getMiddle(Node* head){
    if (head == NULL || head -> next == NULL){
        return head;
    }
    if (head -> next -> next == NULL){
        return head -> next;
    }
    Node* slow = head; 
    Node* fast = head -> next;
    while (fast != NULL){
        fast = fast -> next;
        if (fast != NULL){
            fast = fast -> next;
        }
        slow = slow -> next;
    }
    return slow;
}

// For double linked list
// class doubleNode{
//     public:
//     int data;
//     doubleNode* prev;
//     doubleNode* next;

//     doubleNode(int data){
//         this -> data = data;
//         this -> prev = NULL;
//         this -> next = NULL;
//     }
// };
// void print(doubleNode*& head){
//     doubleNode* temp = head;
//     while (temp!= NULL){
//         cout << temp -> data << ", ";
//         temp = temp -> next;
//     } cout << endl;
// }
// void insertAtTailinDouble(doubleNode* &tail, int data){
//     if (tail == NULL){
//         doubleNode* temp = new doubleNode(data);
//         tail = temp;
//     } else {
//         doubleNode* temp = new doubleNode(data);
//         temp -> prev = tail;
//         tail -> next = temp;
//         tail = temp;
//     }
// }
// void reverse(doubleNode* head){
//     if (head == NULL || head ->next == NULL){
//         cout << "List is empty or has 1 element" << endl;
//         return;
//     }
//     doubleNode* cur = head;
//     doubleNode* back = NULL;
//     while (cur != NULL){
//         doubleNode* forw = cur -> next;
//         cur -> next = back;
//         cur -> prev = forw;
//         back = cur;
//         cur = forw;
//     }
//     print(back);
// }
// void reverseRecursive2(doubleNode* &head, doubleNode* back, doubleNode* curr){
//     if (curr == NULL){
//         head = back;
//         return;
//     }
//     reverseRecursive2(head, curr, curr -> next);
//     // doubleNode* forw = curr -> next;
//     curr -> prev = curr -> next;
//     curr -> next = back;
// }
// void reverseRecursively(doubleNode* head){
//     doubleNode* cur = head;
//     doubleNode* back = NULL;
//     reverseRecursive2(head, back, cur);
//     // doubleNode* ans = reverseRecursive3(head);
//     print(head);
// }


// Lecture 46

// Node* KReverse(Node* head, int k){    
//     if (head == NULL){
//         return NULL;
//     }
//     Node* curr = head;
//     Node* back = NULL;
//     Node* next = NULL;
//     int cnt = 0;
//     while (curr != NULL && cnt < k){
//         next = curr-> next;
//         curr -> next = back;
//         back = curr;
//         curr = next;
//         cnt++;
//     }
//     // Step 2: Recursive call for next k nodes
//     if (curr != NULL){
//         head -> next = KReverse(next, k);
//     }
//     return back;   
// }

// bool isCircular(Node* head){ // TC:  O(N) and SC: O(1)
//     if (head == NULL) {
//         return true;
//     }
//     Node* temp = head;
//     while (temp != NULL && temp != head){
//         temp = temp -> next;
//     }
//     if (temp == head){
//         return true;
//     }
//     return false;   
// }

// lecture 47

// bool detectLoop(Node* head){
//     if (head == NULL){
//         return false;
//     } //TC: O(N) and SC: O(N)
//     Node* temp = head;
//     map <Node*, bool> visited;
//     while (temp != NULL){
//         // confirms the cycle is present
//         if (visited[temp] == true){
//             return 1; 
//         }
//         visited[temp] = true;
//         temp = temp -> next;
//     }
//     return false;
// }

// Node* floydDetection(Node* head){
//     if (head == NULL)
//         return NULL;
//     Node* slow = head;
//     Node* fast = head;
//     while ( (slow != NULL) && (fast != NULL) ){
//         fast = fast -> next;
//         if (fast != NULL){
//             fast = fast -> next;
//         }
//         slow = slow -> next;
//         if (slow == fast)
//             return slow;
//     }
//     return NULL;
// }

// Node* FloydStartingNodE(Node* head){
//     if (head == NULL){
//         return NULL;
//     }
//     Node* meet = floydDetection(head);
//     if (meet == NULL)
//         return NULL;
//     Node* slow = head;
//     while ( (slow != meet) ){
//         slow = slow -> next;
//         meet = meet -> next;
//     }
//     return slow;
// }

// Node* removeLoop(Node* head){
//     if (head == NULL){
//         return NULL;
//     }
//     Node* startOfLoop = FloydStartingNodE(head);
//     if (startOfLoop == NULL)
//         return head;       
//     Node* temp = startOfLoop;
//     while (temp -> next != startOfLoop){
//         temp = temp -> next;
//     }
//     temp -> next = NULL;
// }

// lecture 48

// void removeDuplicatesSorted(Node* &head){
//     if (head ==NULL){
//         return;
//     } 
//     Node* cur = head;
//     // while (cur -> data != cur -> next -> data){
//     //         cur = cur -> next;
//     // }
//     // while (cur -> data == cur -> next -> data){
//     //         cur -> next = cur -> next -> next;
//     // }
//     while (cur != NULL){  // TC: O(N) and SC: O(1) 
//         if (cur-> next != NULL && cur -> data == cur -> next -> data ){
//             Node* next_next = cur -> next -> next;
//             Node* nodeToDelete = cur -> next;
//             delete nodeToDelete;
//             cur -> next = next_next;
//         } else {
//             cur = cur -> next;
//         }
//     }    
//     deleteLinkedList(head);
// }

// void removeDuplicatesUnSorted(Node* &head){
//     Node* cur = head;
//     Node* prev = NULL;
//     map<int,bool> visited;
//     while (cur != NULL){
//         if (visited[cur -> data] == true){
//             Node* nextNode = cur -> next;
//             delete cur;
//             prev -> next = nextNode;
//             cur = nextNode;
//         }else {
//             visited[cur -> data] = true;
//             prev = cur;
//             cur = cur-> next;
//         }
//     }
//     deleteLinkedList(head);
// }
/*
void removeDuplicatesUnSorted2(Node* &head){
    Node* cur = head; 
    Node* aagekepeeche = NULL;
    while (cur != NULL){
        aagekepeeche = cur;
        Node* aage = cur -> next;
        while (aage != NULL){
            if (cur -> data == aage -> data){
                Node* nextNode = aage -> next;
                aagekepeeche -> next = nextNode;
                delete aage;
                aage  = nextNode;
            } else {
                aagekepeeche = aage;
                aage = aage -> next;
            }
        }
        cur = cur -> next;
    }
    deleteLinkedList(head);
}
void sortLL(Node* &head){
    if (head == NULL || head -> next == NULL){
        return;
    }
    Node* cur = head;
    Node* aage = NULL;
    while (cur != NULL){
        aage = cur -> next;
        while (aage != NULL){
            if (cur -> data > aage -> data){
                swap(cur -> data,aage -> data);
            }
            aage = aage -> next;
        }
        cur = cur -> next;
    }
    deleteLinkedList(head);
}
void removeDuplicatesUnSorted3(Node* &head){
    sortLL(head);
    if (head == NULL){
        return;
    }
    Node* cur =  head;
    while (cur != NULL){
        if (cur-> next != NULL && cur -> data == cur -> next -> data ){
            Node* next_nextNode = cur -> next -> next;
            Node* nodetoDelete = cur -> next;
            delete nodetoDelete;
            cur -> next = next_nextNode;
        }else {
            cur = cur -> next;
        }
    }
    deleteLinkedList(head);
}
void divideintotwo(Node* head){}
*/

/*
// lecture 49

void sort012(Node* head){
    Node* temp = head;
    int zeroCount = 0, oneCount = 0, twoCount = 0;
    while (temp != NULL){
        if (temp -> data == 0){ zeroCount++; } 
        else if (temp -> data == 1){ oneCount++; } 
        else if (temp -> data == 2){ twoCount++; } 
        temp = temp -> next;
    }
    temp = head;
    while (temp != NULL){
        if (zeroCount != 0){
            temp -> data = 0;
            zeroCount--;
        }
        else if (oneCount != 0){
            temp -> data = 1;
            oneCount--;
        }
        else if (twoCount != 0){
            temp -> data = 2;
            twoCount--;
        }
        temp = temp -> next;
    }
    print(head);
    deleteLinkedList(head);
}
void sort012_2(Node* head){
    Node* zeroHead = new Node(-1);
    Node* zeroTail = zeroHead;
    Node* oneHead = new Node(-1);
    Node* oneTail = oneHead;
    Node* twoHead = new Node(-1);
    Node* twoTail = twoHead;
    Node* cur = head;
    // creating separate lists 
    while (cur != NULL){
        int value = cur->data;
        if (value == 0){
            insertAtTail(zeroTail, cur-> data);
        }
        else if (value == 1){
            insertAtTail(oneTail, cur-> data);
        }
        else if (value == 2){
            insertAtTail(twoTail, cur-> data);
        }
        cur = cur -> next;
    }
    // merging three sublists
    if (oneHead -> next != NULL){
        zeroTail -> next = oneHead -> next;
    } else{ 
        zeroTail -> next = twoHead -> next;
    }
    oneTail -> next = twoHead -> next;
    twoTail -> next = NULL;

    // Head ka setup
    head = zeroHead -> next;
    // deleting dummy nodes
    delete zeroHead;
    delete oneHead;
    delete twoHead;
    print(head);
    deleteLinkedList(head);
}
*/
Node* mergeTwoSortedLL(Node* head1, Node*  head2){
    if (head1 == NULL) {
        return head2;
    }
    if (head2 == NULL) {
        return head1;
    }
    Node* mergedList = new Node(-1);
    Node* head3 = mergedList;
    Node* tail3 = mergedList;
    Node* temp1 = head1;
    Node* temp2 = head2;
    while ((temp1 != NULL) && (temp2 != NULL)){
        if (temp1 -> data < temp2 -> data){
            insertAtTail(head3, tail3, temp1 -> data);
            temp1 = temp1 -> next;
        } else {
            insertAtTail(head3, tail3, temp2 -> data);
            temp2 = temp2 -> next;
        }
    }
    // if any LL is still having data
    while (temp1 != NULL){
        insertAtTail(head3, tail3, temp1->data);
        temp1 = temp1 -> next;
    }
    while (temp2 != NULL){
        insertAtTail(head3, tail3, temp2->data);
        temp2 = temp2 -> next;
    }
    mergedList = mergedList -> next;
    delete head1;
    delete head2;
    delete mergedList;
    delete head3;
    delete tail3;
    delete temp1;
    delete temp2;
}
/*
Node* solve(Node* first, Node* second){
    if (first -> next == NULL ){
        first -> next = second;
        return first;
    }
    Node* cur1 = first;
    Node* next1 = cur1 -> next;
    Node* cur2 = second;
    Node* next2 = cur2 -> next;
    while (next1 != NULL && cur2 != NULL){
        if ((cur1 -> data <= cur2 -> data) && (cur2 -> data <= next1 -> data)){
            cur1 -> next = cur2;
            next2 = cur2 -> next;
            cur2 -> next = next1;
            // Updating the pointers 
            cur1 = cur2;
            cur2 = next2;
        } 
        else {
            cur1 = next1;
            next1 = next1 -> next;
            if (next1 == NULL){
                cur1 -> next = cur2;
                return first;
            }
        }
    }
    return first;    
    delete first;
    delete second;
    delete cur1;
    delete next1;
    delete cur2;
    delete next2;
}
void mergeTwoSortedLL2(Node* head1, Node*  head2){
    if (head1 == NULL) {
        print(head2);
        return;
    }
    if (head2 == NULL) {
        print(head1);
        return;
    }
    if (head1 ->  data <= head2 -> data){
        solve(head1, head2);
    } else{
        solve(head2, head1);
    }
    print(head1);
    delete head1;
    delete head2;
}

// lecture 50
bool checkPalindrome(vector<int> arr){
    int start = 0, end = arr.size()-1;
    while (start <= end){
        if (arr[start] != arr[end]){
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}
void isPalindrome(Node* head2){
    vector<int> arr;
    Node* temp = head2;
    while (temp != NULL){
        arr.push_back(temp -> data);
        temp = temp -> next;
    }
    if (checkPalindrome(arr)){
        cout << "Palindrome" << endl;
    } else {
        cout << "Not a Palindrome" << endl;
    }
    delete temp;
}

Node* getMid(Node* head){
    Node* slow = head;
    Node* fast = head -> next;
    while (fast != NULL && fast -> next != NULL){
        fast = fast -> next -> next;
        slow = slow -> next;
    }
    return slow;
    delete slow;
    delete fast;
}
bool isPalindromic(Node* head){
    if (head -> next == NULL){
        return 1;
    }
    // Step 1: find middle
    Node* middle = getMid(head);
    // Step 2: Reverse the LL
    Node* temp = middle -> next;
    middle -> next = reverse1(temp);
    // Step 3: Compare from starting and from middle nodes
    Node* head1 = head;
    Node* head2 = middle -> next;
    while (head2 != NULL){
        if (head1 -> data != head2 -> data){
            return 0;
        }
        head1 = head1 -> next;
        head2 = head2 -> next;
    }
    // Step 4: Reverse LL again after middle
    temp = middle -> next;
    middle -> next = reverse1(temp);
    delete middle;
    delete temp;
    delete head1;
    delete head2;
    return true;
}
*/
// lecture 51

// Node* add(Node* first, Node* second){
//     Node* ansHead = NULL;
//     Node* ansTail = NULL;
//     int carry = 0;
//     while (first != NULL && second != NULL){
//         int sum = first->data + second->data + carry;
//         int digit = sum/10;
//         insertAtTail(ansTail, digit);
//         carry = sum % 10;
//         first = first -> next;
//         second = second -> next;
//     }
//     while (first != NULL){
//         int sum = first->data + carry;
//         int digit = sum/10;
//         insertAtTail(ansTail, digit);
//         carry = sum % 10;
//         first = first -> next;
//     }
//     while (second != NULL){
//         int sum = second->data + carry;
//         int digit = sum/10;
//         insertAtTail(ansTail, digit);
//         carry = sum % 10;
//         second = second -> next;
//     }
//     while (carry != 0){
//         int sum = carry;
//         int digit = sum/10;
//         insertAtTail(ansTail, digit);
//         carry = sum % 10;
//     }
//     delete first;
//     delete second;
//     delete ansHead;
//     delete ansTail;
//     return ansHead;
// }

// void addtwoNumbersLL(Node* head1, Node* head2){
//     Node* dummyNode = new Node(-1);
//     Node* ansHead = dummyNode;
//     Node* ansTail = dummyNode;
//     Node* temp1 = reverse1(head1);
//     Node* temp2 = reverse1(head2);
//     int carry = 0;
//     while (temp1 != NULL || temp2 != NULL || carry != 0){
//         int val1 = 0;
//         if (temp1 != NULL) {
//             val1 = temp1 -> data;
//         }
//         int val2 = 0;
//         if (temp2 != NULL) {
//             val2 = temp2 -> data;
//         }
//         int sum = val1 + val2 + carry;
//         int digit = sum%10;
//         insertAtTail(ansTail, digit);
//         carry = sum/10;
//         if (temp1 != NULL)
//             temp1 = temp1 -> next;
//         if (temp2 != NULL)
//             temp2 = temp2 -> next;
//     }
//     Node* finalans = reverse1(ansHead);
//     print(finalans);
//     delete ansHead;
//     delete ansTail;
//     delete temp1;
//     delete temp2;
// }

// void add2Numbers(Node* head1, Node* head2){
//     Node* first = reverse1(head1);
//     Node* second = reverse1(head2);
//     Node* ans = add(first, second);
//     Node* finalAns = reverse1(ans);
//     print(finalAns);
//     delete first;
//     delete second;
//     delete ans;
//     delete finalAns;
// }


// lecture 52

// void copyList(Node* head){
//     // Step 1: Creating a cline list
//     Node* cloneHead = NULL;
//     Node* cloneTail = NULL;
//     Node* temp = head;
//     while (temp != NULL){
//         insertAtTail(cloneHead, cloneTail, temp -> data);
//         temp = temp -> next;
//     }
//     // Step 2: mapping from old to new
//     unordered_map < Node* , Node* > oldToNewNode;
//     Node* originalNode = head;
//     Node* cloneNode = cloneHead;
//     while (originalNode!=NULL){
//         oldToNewNode[originalNode] = cloneNode;
//         originalNode = originalNode -> next;
//         cloneNode = cloneNode -> next;
//     }
//     // Step 3: Pointing the random of orig into clone
//     originalNode = head;
//     cloneNode = cloneHead;
//     while (cloneNode != head){
//         cloneNode -> random = oldToNewNode[originalNode -> random];
//         originalNode = originalNode -> next;
//         cloneNode = cloneNode -> next;
//     }
//     // return cloneHead;
//     delete cloneHead;
//     delete cloneTail;
//     delete temp;
//     delete originalNode;
//     delete cloneNode;
// } 

// void copyList2(Node* head){
//     // Step 1: Cloning orig list
//     Node* cloneHead = NULL;
//     Node* cloneTail = NULL;
//     Node* temp = head;
//     while (temp != NULL){
//         insertAtTail(cloneHead, cloneTail, temp -> data);
//         temp = temp -> next;
//     }
//     // Step 2: to add clonenode in b/w orig node
//     Node* originalNode = head;
//     Node* cloneNode = cloneHead;
//     while (originalNode!=NULL && cloneNode != NULL){
//         Node* next = originalNode -> next;
//         originalNode -> next = cloneNode;
//         originalNode = next;
//         next  = cloneNode -> next;
//         cloneNode -> next = originalNode;
//         cloneNode = next;
//     }
//     // Step 3: random pointer copy
//     temp = head;
//     while (temp != NULL){
//         if (temp -> next != NULL){
//             temp -> next -> random = temp -> random ? temp -> random -> next : temp -> random
//         }
//         temp = temp -> next -> next;
//     }
//     // Step 4: revert changes done in step 2
//     originalNode = head;
//     cloneNode = cloneHead;
//     while (originalNode!=NULL && cloneNode != NULL){
//         originalNode -> next = cloneNode -> next;
//         originalNode = originalNode -> next;
//         if (originalNode != NULL){
//             cloneNode -> next = originalNode -> next;
//          }
//         cloneNode = cloneNode -> next;
//     }
//     // Step 5: return ans
//     // return cloneHead;
//     delete cloneHead;
//     delete cloneTail;
//     delete temp;
//     delete originalNode;
//     delete cloneNode;
//     delete next;
// }

// Function to delete the entire linked list
void deleteLinkedList(Node*& head) {
    Node* current = head;
    Node* nextNode = nullptr;
    // Traverse through the linked list
    while (current != nullptr) {
        nextNode = current->next; // Save the next node
        delete current;           // Delete the current node
        current = nextNode;       // Move to the next node
    }
    // After deleting all nodes, set head to NULL
    head = nullptr;
}

// lecture 53
Node* mergeSortLL(Node* head){
    if (head == NULL || head -> next == NULL){
        return head;
    }
    // breaking LL into 2 halves
    Node* mid = getMiddle(head);
    Node* left = head;
    Node* right = NULL;
    if (mid != NULL && mid->next != NULL) {
        right = mid->next;
    } 
    if (mid != NULL) {
        mid->next = NULL;
    }
    left = mergeSortLL(left);
    right = mergeSortLL(right);
    Node* result = mergeTwoSortedLL(left, right);
    return result;
    delete head;
    delete mid;
    delete left;
    delete right;
    delete result;
}

int main(){
    Node* node1 = new Node(3);
    Node* head = node1;
    Node* tail = node1;
    insertAtTail(head, tail, 4);
    insertAtTail(head, tail, 5);
    insertAtTail(head, tail, 6);
    insertAtTail(head, tail, 7);
    insertAtTail(head, tail, 8);
    insertAtTail(head, tail, 9);
    print(head);

    Node* finalAns = mergeSortLL(head);
    print(finalAns);
    
    deleteLinkedList(head);
    return 0;
}
