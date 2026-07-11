#include <iostream>
#include <queue>
#include <map>
#include <vector>
using namespace std;

int height(node* root){
    if (root == NULL){
        return 0;
    }
    int left = height(root -> left);
    int right = height(root -> right);
    return (max(left, right) + 1);
}
int diameter(node* root){
    if (root == NULL){
        return 0;
    }
    
    int opt1 = diameter(root -> left);
    int opt2 = diameter(root -> right);
    int opt3 = hieght(root -> left) + height(root -> right);
    return (max(opt1, max(opt2, opt3)));
}
pair<int, int> fastDiameter(node* root){
    if(root == NULL){
        pair<int, int> p = make_pair(0,0);
        return p;
    }
    
    pair<int, int> left = fastDiameter(root -> left);
    pair<int, int> right = fastDiameter(root -> right);
    
    int op1 = left.first;
    int op2 = right.first;
    int op3 = left.second + right.second + 1;
    pair <int, int> ans;
    ans.first = (max(op1, max(op2, op3)));
    ans.second = max(left.second, right.second) + 1;
    return ans;
}

bool isBalanced(node* root){
    if (root == NULL){
        return 0;
    }
    bool left = isBalanced(root -> left);
    bool right = isBalanced(root -> right);
    bool diff = abs (height(root -> left) - height(root -> right) <= 1) ? true : false;
    if (left &&  right && diff){
        return true;
    }else{
        return false;
    }
}
pair<bool, int>  isBalancedFast(node* root){
    if (root == NULL){
        pair<bool, int> p = make_pair(true, 0);
        return p;
    }
    pair<bool, int> left = isBalancedFast(root -> left);
    pair<bool, int> right = isBalancedFast(root -> right);
    bool leftAns = left.first;
    bool rightAns = right.first;
    bool diff = abs (left.second - right.second <= 1);
    
    pair<bool,int> ans;
    ans.second = max(left.second, right.second) + 1;
    if (leftAns &&  rightAns && diff){
        ans.first = true;
    }else{
        ans.first = false;
    }
    return ans;
}

bool identicalTrees(node* root1, node* root2){
    if (root1 == NULL && root2 == NULL){
        return true;
    }
    if (root1 == NULL && root2 != NULL || root1 != NULL && root2 == NULL){
        return false;
    }
    
    bool left = identicalTrees(root1 -> left, root2 -> left);
    bool right = identicalTrees(root1 -> right, root2 -> right);
    bool value = root1 -> data == root2 -> data;
    
    if (left && right && value){
        return true;
    } else{
        return false;
    }
}

pair<bool, int> IsSumTree(node* root){
    if (root == NULL){
        pair<bool, int> p = make_pair(true, 0);
        return p;
    }
    //  for leaves condition
    if (root -> left == NULL && root -> right == NULL){
        pair<bool, int> p = make_pair(true, root -> data);
        return p;
    }
    pair<bool, int> leftTree = IsSumTree(root -> left);
    pair<bool, int> rightTree = IsSumTree(root -> right);
    bool left = leftTree.first;
    bool right = rightTree.first;
    bool sum = (leftTree.second + rightTree.second) == root -> data;
    pair<bool, int> ans;
    if (left && right && sum){
        ans.first = true;
        ans.second = root -> data + leftTree.second + rightTree.second;
    }else{
        ans.first = false;
    }
    return ans;
}

// L -64 
vector<int> zigZagTraversal(node* root){
    vector<int> result;
    if (root == NULL){
        return result;
    }
    queue<node*> d;
    d.push(root);
    bool leftToRight = true;
    while(!d.empty()){
        int size = d.size();
        vector<int> ans(size);
        // for level processing
        for (int i = 0; i < size; i++){
            node* frontNode = d.front();
            d.pop();
            // normal or reverse insert
            int index = leftToRight ? i : size-i-1;
            ans[index] = frontNode -> data;
            
             if (frontNode -> left){
                d.push(frontNode -> left);
            }
            if (frontNode -> right){
                d.push(frontNode -> right);
            }
        }
        // direction change karni hai
        leftToRight = !leftToRight;
        for (auto i : ans){
            result.push_back(i);
        }
    }return result;
}

void traverseLeft(node* root, vector<int> &ans){
    if ((root == NULL) || (root -> left == NULL && root -> right == NULL))
        return;
    
    ans.push_back(root -> data);
    if (root -> left)
        traverseLeft(root -> left, ans);
    else
        traverseLeft(root -> right, ans);
}
void traverseLeaf(node* root, vector<int> &ans){
    if (root == NULL)
        return;
    if (root -> left == NULL && root -> right == NULL) {
        ans.push_back(root -> data);
        return;
    } 
    traverseLeaf(root -> left, ans);
    traverseLeaf(root -> right, ans);
}
void traverseRight(node* root, vector<int> &ans){
    if ((root == NULL) || (root -> left == NULL && root -> right == NULL))
        return;
    if (root -> right)
        traverseRight(root -> right, ans);
    else
        traverseRight(root -> left, ans);
    // wapas aate samay push karo
    ans.push_back(root -> data);
    
}
vector<int> boundary(node* root){
    vector<int> ans;
    if (root == NULL){
        return ans;
    }
    ans.push_back(root -> data);
    // storting left part
    traverseLeft(root ->  left, ans);
    // traversing leaf nodes // left subtree
    traverseLeaf(root -> left, ans);
    // right subtree
    traverseLeaf(root -> right, ans);
    // storing right boundaries
    traverseRight(root -> right, ans);
    return ans;
}

vector<int> verticalOrder(node* root){
    map<int, map<int, vector<int> > > nodes;
    queue<pair<node*, pair<int, int>>> q;
    vector<int> ans;
    if (root == NULL){
        return ans;
    }
    // inserting first node ie, root, whose hd is 0 and level is 0
    q.push(make_pair(root, make_pair(0, 0)));
    while (!q.empty()){
        pair<node* , pair<int, int>> temp = q.front();
        q.pop();
        node* frontNode = temp.first;
        int horDis = temp.second.first;
        int level = temp.second.second;
        nodes[horDis][level].push_back(frontNode -> data);
        if (frontNode -> left){
            q.push(make_pair(frontNode -> left, make_pair(horDis-1, level+1)));
        }
        if (frontNode -> right){
            q.push(make_pair(frontNode -> right, make_pair(horDis+1, level+1)));
        }
    }
    for (auto i: nodes){
        for (auto j: i.second){
            for(auto k: j.second){
                ans.push_back(k);
            }
        }
    }
    return ans;
}

vector<int> topView(node* root){
    vector<int> ans;
    if (root == NULL){
        return ans;
    }
// first corresponds to hor dis and root -> data
    map<int, int> topNode;
    queue<pair <node*, int> > d;
    d.push(make_pair(root, 0));

    while(!d.empty()){
        pair<node*, int> temp = d.front();
        d.pop();
        node* frontNode = temp.first;
        int horDis = temp.second;
        // if one value is +nt for HD, then do nothing
        if (topNode.find(horDis) == topNode.end())
            topNode[horDis] = frontNode -> data;
        
        if (frontNode -> left)
            d.push(make_pair(frontNode -> left, horDis - 1));
        if (frontNode -> right)
            d.push(make_pair(frontNode -> right, horDis + 1));
    }
    // i -> <int, int> 
    for (auto i: topNode){
        ans.push_back(i.second);
    }
    return ans;
}

vector<int> bottomView(node* root){
    vector<int> ans;
    if (root == NULL){
        return ans;
    }

    map<int, int> topNode;
    queue<pair <node*, int> > d;
    d.push(make_pair(root, 0));

    while(!d.empty()){
        pair<node*, int> temp = d.front();
        d.pop();
        node* frontNode = temp.first;
        int hd = temp.second;

        // without checking condition, just place data of node
        topNode[hd] = frontNode -> data;
        
        if (frontNode -> left)
            d.push(make_pair(frontNode -> left, hd - 1));
        if (frontNode -> right)
            d.push(make_pair(frontNode -> right, hd + 1));
    }

    for (auto i: topNode){
        ans.push_back(i.second);
    }
    return ans;
}

vector<int> leftView(node* root, vector<int> &ans, int level){
    if (root == NULL)
        return ans;
    //we entered into a new level
    if (level == ans.size())
        ans.push_back(root -> data);
    leftView(root-> left, ans, level+1);
    leftView(root-> right, ans, level+1);
    return ans;
}

vector<int> rightView(node* root, vector<int> &ans, int level){
    if (root == NULL)
        return ans;
    //we entered into a new level
    if (level == ans.size())
        ans.push_back(root -> data);
    rightView(root-> right, ans, level+1);
    rightView(root-> left, ans, level+1);
    return ans;
}

// L-65
void solve(node* root, int sum, int &maxSum, int len, int &maxLen){
    if (root == NULL){
        if (len > maxLen){
            maxLen = len;
            maxSum = sum;
        }
        else if(len == maxLen){
            maxSum = max(sum, maxSum);
        }
        return;
    }
    sum = sum + root -> data;
    solve(root -> left, sum, maxSum, len+1, maxLen);
    solve(root -> right, sum, maxSum, len+1, maxLen);
}
int longestBloodline(node* root){
    int len = 0, maxLen = 0;
    int sum = 0, maxSum = INT_MIN_16;
    solve(root, sum, maxSum, len, maxLen);
}

node* lca(node* root, int n1, int n2){
    if (root == NULL){
        return NULL;
    }
    if (root -> data == n1 || root -> data == n2){
        return root;
    }
    node* leftAns = lca(root -> left, n1, n2);
    node* rightAns = lca(root -> right, n1, n2);
    if (leftAns != NULL && rightAns != NULL){
        return root;
    }
    else if(leftAns != NULL && rightAns == NULL){
        return leftAns;
    }
    else if (leftAns == NULL && rightAns != NULL){
        return rightAns;
    }
    else
        return NULL; 
}

void solve(node* root, int k, int &count, vector<int> &path){
    if (root == NULL){
        return;
    }
    path.push_back(root -> data);
    // calling left subtree
    solve(root -> left, k, count, path);
    // calling right subtree
    solve(root -> right, k, count, path);
    // check for K sum
    int size = path.size();
    int sum = 0;
    for (int i = size-1; i >= 0; i--){
        sum += path[i];
        if (sum == k){
            count++;
        }
    }
    path.pop_back();
}
int sumK(node* root, int k){
    vector<int>  path;
    int cnt = 0;
    solve(root, k, cnt, path);
    return cnt;
}

node* solve(node* root, int &k, int node){
    if (root == NULL)
        return NULL;
    if (root -> data == node)
        return root;
    
    node* leftAns = solve(root -> left, k, node);
    node* rightAns = solve(root -> left, k, node);
    // now the returning phase after reaching leaf node
    if (leftAns != NULL && rightAns = NULL){
        k--;
        if (k <= 0){
            k = INT16_MAX; // k has become so large that it can't reach this condition again before traversing ends
            return root;
        }
        return leftAns;
    }
    if (leftAns == NULL && rightAns != NULL){
        k--;
        if (k <= 0){
            k = INT16_MAX;
            return root;
        }
        return rightAns;
    }
    return NULL;
}
int kthAncestor(node* root, int k, int node){
    node* ans = solve(root, k, ans);
    if (ans == NULL || ans -> data == node)
    // right edge case means if the given node is the root node only and k > 1, then it will not be possible to backtrack the tree, as its the first node of bt
        return -1;
    else
        return ans -> data;
}

pair<int, int> solve(node* root){  
    if (root == NULL){
        pair<int, int> p = make_pair(0,0);
        return p;
    }
    pair<int, int> left = solve(root -> left);
    pair<int, int> right  = solve(root -> right);
    
    pair<int, int> res;
    // this is max sum including nodes at current level
    res.first = root -> data + left.second + right.second;
    // this is max sum excluding nodes at current level
    res.second = max(left.first, left.second) + max(right.first, right.second);

    return res;
}
int getMaxSum(node* root){
    pair<int, int> ans = solve(root);
    return max(ans.first, ans.second);
}

int main(){
    node* root = NULL;
    root = bt(root);
    cout << "Diameter is: " << fastDiameter(root);
    cout << "BT is balanced or not: " << isBalancedFast(root).first;

    vector<int> result = leftView(root, ans, 0);

    cout << endl << endl << "Number of paths: " << sumK(root, 3);
    
    return 0;
}
