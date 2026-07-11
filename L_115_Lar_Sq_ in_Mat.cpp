#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int maxSquare(vector<vector<int>>& mat, int row, int col, int &maxi) {
    // Base Case: If we go out of matrix boundaries
    if (row >= mat.size() || col >= mat[0].size())
        return 0;

    // Recursive calls for three directions
    int right = maxSquare(mat, row, col + 1, maxi);
    int diagonal = maxSquare(mat, row + 1, col + 1, maxi);
    int down = maxSquare(mat, row + 1, col, maxi);

    // If the current cell is 1, it can form a square
    if (mat[row][col] == 1) {
        // The size of square formed at (i, j) depends on the minimum 
        // of the squares formed in the three directions
        int ans = 1 + min(right, min(diagonal, down));
        
        // Update the global maximum size found so far
        maxi = max(maxi, ans);
        return ans;
    } 
    else {
        // If current cell is 0, no square can start here
        return 0;
    }
}

int solveMem(vector<vector<int>>& mat, int row, int col, int &maxi, vector<vector<int>>& dp) {
    // Base Case
    if (row >= mat.size() || col >= mat[0].size())
        return 0;

    // Step 3: Check if answer is already present
    if (dp[row][col] != -1)
        return dp[row][col];

    int right = solveMem(mat, row, col + 1, maxi, dp);
    int diagonal = solveMem(mat, row + 1, col + 1, maxi, dp);
    int down = solveMem(mat, row + 1, col, maxi, dp);

    if (mat[row][col] == 1) {
        // Step 2: Store result in DP table before returning
        dp[row][col] = 1 + min(right, min(diagonal, down));
        maxi = max(maxi, dp[row][col]);
        return dp[row][col];
    } 
    else {
        return dp[row][col] = 0;
    }
}

int solveTab(vector<vector<int>>& mat, int &maxi) {
    int rows = mat.size();
    int cols = mat[0].size();
    
    // Step 1: Initialize DP table with size (n+1) x (m+1) to handle boundaries
    vector<vector<int>> dp(rows + 1, vector<int>(cols + 1, 0));

    // Step 2: Iterate from the bottom-right corner to the top-left
    for (int row = rows - 1; row >= 0; row--) {
        for (int col = cols - 1; col >= 0; col--) {
            // Directions relative to current cell (row, col)
            int right = dp[row][col + 1];
            int diagonal = dp[row + 1][col + 1];
            int down = dp[row + 1][col];

            if (mat[row][col] == 1) {
                // Step 3: Fill the current cell's value based on neighbors
                dp[row][col] = 1 + min(right, min(diagonal, down));
                maxi = max(maxi, dp[row][col]);
            } 
            else
                dp[row][col] = 0;
        }
    }
    return dp[0][0];
}

int solve2Vec(int n, int m, vector<vector<int>> mat) {
    // curr represents the row we are currently filling
    // next represents the row below it (already processed)
    vector<int> curr(m + 1, 0);
    vector<int> next(m + 1, 0);
    int maxi = 0;

    for (int row = n - 1; row >= 0; row--) {
        for (int col = m - 1; col >= 0; col--) {
            // dp[row] => curr
            int right = curr[col + 1];
            // dp[row+1][col+1] => next[col+1]
            int diagonal = next[col + 1];
            // Instead of dp[row+1][col], we use next[col]
            int down = next[col];

            if (mat[row][col] == 1) {
                curr[col] = 1 + min(right, min(diagonal, down));
                maxi = max(maxi, curr[col]);
            } 
            else 
                curr[col] = 0;
        }
        // Move current row data to 'next' row before moving up to the next row
        next = curr;
    }
    return maxi;
}

int solve1Vec(int n, int m, vector<vector<int>> mat) {
    // Only one array needed
    vector<int> dp(m + 1, 0);
    int maxi = 0;
    int diagonal = 0; // To store the dp[row+1][col+1] value

    for (int row = n - 1; row >= 0; row--) {
        // Reset diagonal for each new row (equivalent to dp[row+1][m])
        diagonal = 0; 
        for (int col = m - 1; col >= 0; col--) {
            int temp = dp[col]; // Store current value (acts as 'next' row for the next step)

            if (mat[row][col] == 1) {
                // dp[col+1] is 'right'
                // diagonal is 'diagonal'
                // dp[col] (old value) is 'down'
                dp[col] = 1 + min(dp[col + 1], min(diagonal, dp[col]));
                maxi = max(maxi, dp[col]);
            } 
            else
                dp[col] = 0;
            
            // The current 'old' value becomes the 'diagonal' for the next column to the left
            diagonal = temp; 
        }
    }
    return maxi;
}

int main(){
    vector<vector<int>> mat = {{1,1}, {1,1}};
    int row = 2, col = 2, maxi = 0;
    vector<vector<int>> dp(row, vector<int> (col, -1));
    cout << maxSquare1Vec(row, col, mat);
}
