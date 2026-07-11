#include <iostream>
#include <queue>
using namespace std;

struct node {
    int data;
    node* left;
    node* right;
    node(int val) : data(val), left(NULL), right(NULL) {}
};

// Creating a class for tree
// class node{
//     public: 
//         int data;
//         node* left;
//         node* right;
//     node(int data){
//         this -> data = data;
//         this -> left = NULL; 
//         this -> right = NULL;
//     }
// };
node* buildTree(node* root){
    cout << "Enter a data for node: ";
    int data;
    cin >> data;
    root = new node (data);
    if (data == -1){
        return NULL;
    }
    cout << "Enter data for inserting in left of " << data << endl;
    root -> left = buildTree(root -> left);
    cout << "Enter data for inserting in right of " << data << endl;
    root -> right = buildTree(root -> right);
    return root;
}

void levelOrderTraversal(node* root){
    queue<node*> d;
    d.push(root);
    d.push(NULL);
    while(!d.empty()){
        node* temp = d.front();
        d.pop();
        // purana level complete traverse kar lia
        if (temp == NULL){
            cout << endl;
            if (!d.empty()){
                // queue still has some child nodes
                d.push(NULL);
            }
        }
        else{
            cout << temp -> data << " ";
            if (temp -> left){
                d.push(temp -> left);
            }
            if (temp -> right){
                d.push(temp -> right);
            }
        }   
    } 
}
void reverseLevelOrder(node* root) {
    if (!root) return;
    queue<node*> q;
    stack<node*> st;

    q.push(root);
    while (!q.empty()) {
        node* curr = q.front();
        q.pop();
        st.push(curr);
        // Push right first so left is processed last (for correct reverse order)
        if (curr->right) q.push(curr->right);
        if (curr->left) q.push(curr->left);
    }

    while (!st.empty()) {
        cout << st.top()->data << " ";
        st.pop();
    }
}

void inorder(node* root){
    if (root == NULL)
        return;
    
    inorder(root -> left);
    cout << root -> data << " ";
    inorder(root -> right);
}
void inorderIterative(Node* root) {
    stack<Node*> st;
    Node* curr = root;
    while (curr != NULL || !st.empty()) {
        // Go to leftmost node
        while (curr != NULL) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
}

void preorder(node* root){
    if (root == NULL)
        return;

    cout << root -> data << " ";
    preorder(root -> left);
    preorder(root -> right);
}
void preorderIterative(Node* root) {
    if (!root) return;
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* curr = st.top();
        st.pop();
        cout << curr->data << " ";
        // Push right first so left is processed first
        if (curr->right) st.push(curr->right);
        if (curr->left) st.push(curr->left);
    }
}

void postorder(node* root){
    if (root == NULL)
        return;

    postorder(root -> left);
    postorder(root -> right);
    cout << root -> data << " ";
}
void postorderIterative(Node* root) {
    if (!root) return;
    stack<Node*> s1, s2;
    s1.push(root);
    while (!s1.empty()) {
        Node* curr = s1.top();
        s1.pop();
        s2.push(curr);

        if (curr->left) s1.push(curr->left);
        if (curr->right) s1.push(curr->right);
    }
    while (!s2.empty()) {
        cout << s2.top()->data << " ";
        s2.pop();
    }
}

// Build a BT from given level order traversal
void buildTreefromLevelOrder(node* &root){
    queue<node*> d;
    
    cout << "Enter data for root: " << endl;
    int data;
    cin >> data;
    root = new node(data);
    d.push(root);
    
    while(!d.empty()){
        node* temp = d.front();
        d.pop();
        cout << "Enter left node for " << temp -> data << endl;
        int leftData;
        cin >> leftData;
        if (leftData != -1){
            temp -> left = new node(leftData);
            d.push(temp -> left);
        }
        
        cout << "Enter right node for " << temp -> data << endl;
        int rightData;
        cin >> rightData;
        if (rightData != -1){
            temp -> right = new node(rightData);
            d.push(temp -> right);
        }
        
    }
}

// count leaf node
void inorder(node* root, int count){
    if (root == NULL){
        return;
    }
    inorder(root -> left, count);
    if (root -> left == NULL && root -> right == NULL){
        count++;
    }
    inorder(root -> right, count);
}
void noOfLeafNodes(node* root){ // O(N)
    int cnt = 0;
    inorder(root, cnt);
    cout << cnt;
}


int main() {
    node* root = NULL;
    
    root = buildTree(root);
    
    levelOrderTraversal(root); // 1 3 7 -1 -1 11 -1 -1 5 17 -1 -1 -1

    inorder(root);
    preorder(root);
    postorder(root);

    buildTreefromLevelOrder(root); // 1 3 5 7 11 17 -1 -1 -1 -1 -1 -1 -1
    return 0;
}