#include <iostream>
using namespace std;

// building tree from inorder and preorder
void createMapping(int in[], map<int, int> &nodeToIndex, int size){
    for(int i = 0; i < size; i++){
        nodeToIndex[in[i]] = i;
    }
}
node* solve(int in[], int pre[], int index, int inorderStart, int inorderEnd, int size, map<int, int> &nodeToIndex){
    if (index >= size || inorderStart > inorderEnd){
        return NULL;
    }
    int element = pre[index++];
    node* root = new node(element);
    // finds element's index in inorder
    int position = nodeToIndex[element];
    // recursive calls
    root -> left = solve(in, pre, index, inorderStart, position-1, size, nodeToIndex);
    root -> right = solve(int, pre, index, position+1, inorderEnd,size, nodeToIndex);
    return root;
}
node* buildBinTree(int in[], int pre[], int n){
    int preOrderIndex = 0;
    map<int, int> nodeToindex;
    // created nodes to index mapping
    createMapping(in, nodeToIndex, n);
    node* ans = solve(in, pre, preOrderIndex, 0, n-1,n);
    return ans;
}

// building tree from inorder and postorder
void createMapping(int in[], map<int, int> &nodeToIndex, int size){
    for(int i = 0; i < size; i++){
        nodeToIndex[in[i]] = i;
    }
}
node* solve(int in[], int post[], int index, int inorderStart, int inorderEnd, int size, map<int, int> &nodeToIndex){
    if (index < 0 || inorderStart > inorderEnd){
        return NULL;
    }
    int element = post[index--];
    node* root = new node(element);
    // finds element's index in inorder
    int position = nodeToIndex[element];
    // recursive calls 
    // in case of postorder and inorder, we first build the right subtree
    root -> right = solve(int, post, index, position+1, inorderEnd, size, nodeToIndex);
    root -> left = solve(in, post, index, inorderStart, position-1, size, nodeToIndex);
    
    return root;
}
node* buildBinTree(int in[], int post[], int n){
    int postOrderIndex = n-1;
    map<int, int> nodeToindex;
    // created nodes to index mapping
    createMapping(in, nodeToIndex, n);
    node* ans = solve(in, post, postOrderIndex, 0, n-1,n);
    return ans;
}

// L-67
class Solution{
    public:
    // create mapping 
    // returning target node
    node* createParentMapping(node* root, int target, map<node*, node*> &nodeToParent){
        node* res = NULL;
        queue<node*> d;
        d.push(root);
        nodeToParent[root] = NULL;
        while (!d.empty()){
            node* front = d.front();
            d.pop();
            if (front -> data == target){
                res = front;
            }
            if (front -> left){
                nodeToParent[front -> left] = front;
                d.push(front -> left);
            }
            if (front -> right){
                nodeToParent[front -> right] = front;
                d.push(front -> right);
            }
        }
        return res;
    }
    void burnTree(node* root, map<node*, node*> &nodeToParent){
        map<node*, bool> visited;
        queue<node*> d;
        d.push(root);
        visited[root] = true;
        int time = 0;
        while (!d.empty()){
            bool flag = 0;
            int size = d.size();
            for (int i = 0; i < size; i++){
                // process the neighbouring nodes
                node* front = d.front();
                d.pop();
                if (front -> left && !visited[front -> left]){
                    flag = 1;
                    d.push(front -> left);
                    visited[front -> left] = 1;
                }
                if (front -> right && !visited[front -> right]){
                    flag = 1;
                    d.push(front -> right);
                    visited(front -> right) = 1;
                }
                // for checking its parent
                if (nodeToParent[front] && !visited[nodeToParent[front]]){
                    flag = 1;
                    d.push(nodeToParent[front]);
                    visited[nodeToParent[front]] = 1;
                }
            }
            if (flag == 1) time++; 
        }    
        return time;     
    }

    int minTime(node* root, int target){
        // algo: 
        // step 1: create nodeToParent mapping
        // step 2: find the target node
        // step 3: burn the tree in min time
        map<node*, node*> nodeToParent;
        node* targetNode = createParentMapping(root, target, nodeToParent);
        int ans = burnTree(targetNode, nodeToParent);
        return ans;
    }
};

// L-68
// Morris traversal for flattening a Bt to LL
class Morris{
    public: // SC: O(1)
    vector<int> morrisTraversal(node* root){
        vector<int> res;
        node* cur = root;

        while (cur != NULL){
            // If its left child not exists
            if (cur -> left == NULL){
                res.push_back(cur -> data);
                cur = cur -> right;
            }
            else{
                node* pred = cur -> left;
                // to find current node's predecessor
                while (pred -> right != NULL && prev->right != cur){
                    pred = pred -> right;
                }
                if (pred -> right == NULL) {
                    pred -> right = cur;
                    cur = cur -> left;
                } 
                else{
                    // reverting changes (removing temp pointer to cur node)
                    pred -> right = NULL;
                    res.push_back(cur -> data);
                    cur = cur -> right;
                }
            }
        }
        return res;
    }
    void flattenBT (node* root){
        node* cur = root;
        while (cur != NULL){
            if (cur -> left){
                node* pred = cur -> left;
                while (pred -> right){
                    pred = pred -> right;
                }

                pred -> right = cur -> right;
                cur -> right = cur -> left;
                cur -> left = NULL;
            }
            cur = cur -> right;
        }
        // left part NULL
        // cur = root;
        // while (cur != NULL){
        //     cur -> left = NULL;
        //     cur = cur -> right;
        // }
    }
};

int main(){
    node* root = NULL;
    root = buildTree(root);
    Solution s;
    // 1 2 4 -1 -1 5 7 -1 -1 8 -1 -1 3 -1 6 -1 9 -1 10 -1 -1
    cout << endl << endl << "Min Time is: " << s.minTime(root, 8);

    return 0;
}
