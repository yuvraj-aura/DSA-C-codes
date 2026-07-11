#include <iostream>
using namespace std;
struct node{
    int data;
    node* left;
    node* right;
    node(int val) : data(val), left(NULL), right(NULL){}
};
void inorder(node* root, vector<int> &inord){
    if (root == NULL)  return;

    inorder(root-> left, inord);
    inord.push_back(root -> data);
    inorder(root ->right, inord);
}
bool twoSuminBST(node* root, int target){
    vector<int> inord;
    inorder(root, inord);
    // using 2 pointer approach to check pair exists
    int i = 0, j = inord.size()-1;
    while (i < j){
        int sum = inord[i] + inord[j];
        if (sum == target) return true;
        else if(sum > target) j--;
        else i++;
    }
}
node* flatten(node* root){
    vector<int> inord;
    inorder(root, inord);
    node* newRoot = new node(inord[0]);
    node* cur = newRoot;
    for (int i = 1; i < inord.size(); i++){
        node* temp = new node(inord[i]);
        cur -> left = NULL;
        cur -> right = temp;
        cur = temp;
    }
    cur -> left = NULL;
    cur ->  right = NULL;
    return newRoot;
}
node* inorderToBST(int start, int end, vector<int> &inord){
    if (start > end) return NULL;

    int mid = (start + end)/2;
    node* root = new node(inord[mid]);
    root -> left = inorderToBST(start, mid-1, inord);
    root -> right = inorderToBST(mid+1, end, inord);
    return root;
}
node* preorderToBST(vector<int> &preorder, int mini, int maxi, int &i){
    if (i >= preorder.size()) return NULL;

    if (preorder[i] < mini || preorder[i] > maxi) return NULL;
    node* root = new node[preorder[i++]];
    root -> left = preorderToBST(preorder, mini, root->data, i);
    root -> right = preorderToBST(preorder, root->data, maxi, i);
    return root;    
}

//L-72
vector<int> mergerArray(vector<int> a, vector<int> b){
    int i = 0, j = 0 k = 0;
    vector<int> ans(a.size()+b.size());
    while(i < a.size() && j < b.size()){
        if (a[i] < b[j]){
            ans[k++] = a[i++];
        }else{
            ans[k++] = b[j++];
        }
    }
    while(i < a.size()){
        ans[k++] = a[i++];
    }
    while(j < b.size()){
        ans[k++] = b[j++];
    }
    return ans;
}
void convertIntoSortedDLL(node* root, node* &head){
    if (root == NULL)  return NULL;
    // This fn takes SC: O(h)
    convertIntoSortedDLL(root->right, head);
    root ->right = head;
    if (head != NULL)
        head -> left = root;

    head = root;
    convertIntoSortedDLL(root-> left, head);
}
void mergeTwoSortedLL(node* head1, node* head2){
    node* head = NULL;
    node* tail = NULL;
    // TC: O(m+n) and SC: O(1)
    while(head1 != NULL && head2 != NULL){
        if (head1->data < head2->data){
            if (head == NULL){
                head = head1;
                tail = head1;
                head1 = head1 -> right;
            }
            else{
                tail -> right = head1;
                head1 -> left = tail;
                tail = head1;
                head1 = head1 -> right;
            }
        }
        else{
            if (head == NULL){
                head = head2;
                tail = head2;
                head2 = head2 -> right;
            }
            else{
                tail -> right = head2;
                head2 -> left = tail;
                tail = head2;
                head2 = head2 -> right;
            }
        }
    }

    // merging remaining ll into final
    while(head1 != NULL){
        tail -> right = head1;
        head1 -> left = tail;
        tail = head1;
        head1 = head1 -> right;
    }
    while(head2 != NULL){
        tail -> right = head2;
        head2 -> left = tail;
        tail = head2;
        head2 = head2 -> right;
    }
    return head;
}
int countNodes(node* head){
    int cnt = 0;  // TC: O(m+n) SC: O(1)
    node* temp = head;
    while(temp != NULL){
        cnt++;
        temp = temp -> right;
    }
    return cnt;
}
node* sortedLLIntoBST(node* head, int len){
    if (len <= 0 || head == NULL) return NULL;

    node* left = sortedLLIntoBST(head, len/2);
    node* root = head;
    root -> left = left;
    head = head -> right;
    root -> right = sortedLLIntoBST(head, len-(len/2)-1);
    return root;
}

class{
    int maxi, maxi, size;
    bool isBST;
};
info largestBST(node* root, int &maxLen){ // TC: O(n)
    if (root == NULL) 
        return {INT16_MIN, INT32_MAX, true, 0};

    info left = largestBST(root -> left, maxLen);
    info right = largestBST(root -> right, maxLen);

    info curNode;
    curNode.size = right.size + left.size + 1;
    curNode.maxi = max(root -> data, right.maxi);
    curNode.mini = min(root -> data, left.mini);

    // checking the three cond in last step
    if (left.isBST && right.isBST && (left.maxi < root -> data && root -> data < right.mini)){
        curNode.isBST = true;
    }else{
        curNode.isBST = false;
    }

    // answer ko update
    if (curNode.isBST){
        maxLen = max(maxLen, curNode.size);
    }
    return curNode;
}


int main(){
    node* root = NULL;
    vector<int> inord;
    inorder(root, inord);
    root = inorderToBST(0, inord.size()-1,  inord);

    int i = 0, mini = INT16_MIN, maxi = INT32_MAX;
    node* newRoot = preorderToBST(preorder, mini, maxi, i);

    // l-72 Method-1
    vector<int> bst1, bst2; // storing inorder
    inorder(root1, bst1); // TC & SC: O(m)
    inorder(root2, bst2); // TC & SC: O(n) 
    vector<int> ans = mergerArray(bst1, bst2); // merging 2 arr
    int s = 0, e = ans.size()-1;
    root = inorderToBST(s, e, ans); // inorder to bst

    // Method-2
    // Step-1 convert bst into DLL using in-place
    node* head1 = NULL;
    convertIntoSortedDLL(root1, head1);
    head1-> left = NULL;
    node* head2 = NULL;
    convertIntoSortedDLL(root2, head2);
    head2-> left = NULL;

    // Step-2 merge sorted LL
    node* head = mergeTwoSortedLL(head1, head2);
    node* ans = sortedLLIntoBST(head, countNodes(head));

    // L-73
    int maxLen = 0;
    info temp = largestBST(root, maxLen);
    cout << tem
    return 0;
}
