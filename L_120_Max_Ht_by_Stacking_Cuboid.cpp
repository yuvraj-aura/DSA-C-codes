#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int solve(vector<int>& v, int i, int j) {
    // Base Case: If there are less than 3 vertices, 
    // no triangle can be formed.
    if (i + 1 == j)
        return 0;
    int ans = INT_MAX;

    // Try every vertex 'k' between i and j
    for (int k = i + 1; k < j; k++) {
        // Cost = (Area of triangle i-j-k) + 
        // (cost of left part) + (cost of right part)
        int curTriangulation = v[i] * v[j] * v[k] 
                               + solve(v, i, k) 
                               + solve(v, k, j);
        
        ans = min(ans, currentTriangulation);
    }
    return ans;
}

int solveMem(vector<int>& v, int i, int j, vector<vector<int>>& dp) {
    // Base Case: If the range [i, j] cannot form a triangle (less than 3 vertices)
    if (i + 1 == j)
        return 0;

    // Step 3: If answer already exists, return it
    if (dp[i][j] != -1)
        return dp[i][j];
    int ans = INT_MAX;

    // Try every vertex 'k' between i and j to form triangle (i, j, k)
    for (int k = i + 1; k < j; k++) {
        int curTriangulation = v[i] * v[j] * v[k] 
                               + solveMem(v, i, k, dp) 
                               + solveMem(v, k, j, dp);
        
        ans = min(ans, curTriangulation);
    }
    // Step 2: Store the result in DP table before returning
    return dp[i][j] = ans;
}

int solveTab(vector<int>& v) {
    int n = v.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // Step 2: Iterate from bottom to top for 'i'
    for (int i = n - 1; i >= 0; i--) {
        // 'j' always stays to the right of 'i'
        // A triangle needs at least 3 vertices, so j starts at i+2
        for (int j = i + 2; j < n; j++) {
            
            int ans = INT_MAX;
            // Try every vertex 'k' between i and j
            for (int k = i + 1; k < j; k++) {
                int curTriangulation = v[i] * v[j] * v[k] 
                                       + dp[i][k] 
                                       + dp[k][j];
                
                ans = min(ans, curTriangulation);
            }
            dp[i][j] = ans;
        }
    }
    return dp[0][n - 1];
}

int main(){
    vector<vector<int>> mat = {{1,1}, {1,1}};
    int row = 2, col = 2, maxi = 0;
    vector<vector<int>> dp(row, vector<int> (col, -1));
    cout << maxSquare1Vec(row, col, mat);
}
