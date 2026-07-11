#include <iostream>
using namespace std;
struct node{
    int data;
    node* left;
    node* right;
    node(int val) : data(val), left(NULL), right(NULL){}
};

node* insertIntoBT(node* root, int value){
    if (root == NULL){
        root = new node(value);
        return root;
    }
    if (value > root -> data){
        root -> right = insertIntoBT(root -> right, value);
    }else{
        root -> left = insertIntoBT(root -> left, value);
    }
    return root;
}
void takeInput(node* &root){
    int data;
    cin >> data;
    while(data != -1){
        root = insertIntoBT(root, data);
        cin >> data;
    }
}
bool searchInBST(node* root, int target){
    // TLE
    if (root -> data == target) return true;

    if (root == NULL) return false;

    if (target > root -> data)
        return searchInBST(root -> right, target);
    else
        return searchInBST(root -> left, target);
    
    // iterative way
    node* temp = root;
    while (temp != NULL){
        if (temp -> data == target){
            return true;
        }
        if (temp -> data > target)
            temp = temp -> left;
        else
            temp = temp -> right;
    }
    return false; 
}
node* deleteFromBST(node* root, int value){
    // base case
    if (root == NULL) return root;

    if (value == root -> data){
        // 0 child
        if (root -> left == NULL && root -> right == NULL){
            delete root;
            return NULL;
        }
        // 1 child
        // left child
        if (root -> left != NULL && root -> right == NULL){
            node* temp = root -> left;
            delete root;
            return temp;
        }
        // right child
        if (root -> left == NULL && root -> right != NULL){
            node* temp = root -> right;
            delete root;
            return temp;
        }

        // 2 child
        if (root -> left != NULL && root -> right != NULL){
            int mini = minValue(root -> right) -> data;
            root -> data = mini;
            root -> right = deleteFromBST(root -> right, mini);
            return root;
        }
    }
    else if (root -> data  > value){
        root -> left = deleteFromBST(root -> left, value);
        return root;
    }
    else{
        root -> right = deleteFromBST(root -> right, value);
        return root;
    }
}


// L-70
bool validateBST(node* root, int min, int max){
    if (root == NULL) return true;

    if (root-> data >= min && root -> data <= max){
        bool left = validateBST(root-> left, min, root -> data);
        bool right = validateBST(root-> right, root -> data, max);
        return left && right;
    }
    else return false;
}
int kthSmallest(node* root, int &i, int k){  // k - kth smallest
    if (root == NULL)  return -1;
    // Left 
    int left = kthSmallest(root->left, i, k);
    if (left != -1)
        return left;
    // node
    i++;
    if(i == k) return root -> data;
    // right
    return kthSmallest(root->right, i, k);
}
int kthSmallestMT(Node* root, int k) {
    int count = 0;
    // using morris traveral
    Node* curr = root;
    while (curr != nullptr) {
        if (curr->left == nullptr) {
            count++;
            if (count == k) return curr->data;
            curr = curr->right;
        } else {
            // Find the inorder predecessor of curr
            Node* prev = curr->left;
            while (prev->right != nullptr && prev->right != curr) {
                prev = prev->right;
            }

            // Make curr the right child of its inorder predecessor
            if (prev->right == nullptr) {
                prev->right = curr;
                curr = curr->left;
            } else {
                count++;
                if (count == k) return curr->data;

                // Revert the changes made in the tree structure
                prev->right = nullptr;
                curr = curr->right;
            }
        }
    }
    return -1;
}
pair<int, int> predSucc(node* root, int key){
    // find key
    node* temp = root;
    int pred = -1, succ = -1;
    while (temp -> data != key){
        if (temp -> data > key){
            succ = temp -> data;
            temp = temp -> left;
        }
        else{
            pred = temp -> data;
            temp = temp -> right;
        }
    }
    // predecessor
    node* leftTree = temp -> left;
    while(leftTree != NULL){
        pred = leftTree -> data;
        leftTree = leftTree -> right;
    }
    // successor
    node* rightTree = temp -> right;
    while(rightTree != NULL){
        succ = rightTree -> data;
        rightTree = rightTree -> left;
    }
    return {pred, succ};
}
node* LCAinBST(node* root, node* p, node* q){
    if (root == NULL) return NULL;

    if (root -> data  < P-> data && root -> data < Q->data)
        return LCAinBST(root->right, P, Q);
    if (root -> data  > P-> data && root -> data > Q->data)
        return LCAinBST(root->left, P, Q);
    return root;

    // Iterative way
    while(root != NULL){
        if (root -> data < p -> data && root -> data < q -> data){
            root = root -> right;
        }
        else if (root -> data > p -> data && root -> data > q -> data){
            root = root -> left;
        }
        else{
            return root;
        }
    }
}

int main(){
    Node* pre = nullptr;
    Node* suc = nullptr;
    preorder(root, key, pre, suc);
    
    // L-70
    bool ans1 = validateBST(root, INT16_MIN, INT32_MAX);
    int i = 0
    int ans2 = kthSmallest(root, i, 3);
    return 0;
}
