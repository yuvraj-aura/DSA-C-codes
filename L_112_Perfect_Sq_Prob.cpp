#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int minSquaresMem(int n, vector<int>& dp) {
    // Base case: If n is 0, we need 0 squares
    if(n == 0)
        return 0;
        
    // Step 1: Check if result is already calculated
    if(dp[n] != -1)
        return dp[n];
        
    int ans = n;
    // Try every perfect square i*i that is less than or equal to n
    for(int i = 1; i * i <= n; i++) {
        ans = min(ans, 1 + minSquaresMem(n - i*i, dp));
    }
    return dp[n] = ans;
}
int solveTab(int n) {
    // Step 1: Create a DP array and initialize with a large value
    // dp[i] will store the minimum squares to sum up to i
    vector<int> dp(n + 1, INT_MAX);
    dp[0] = 0;

    // Step 3: Iterate from 1 to n to fill the table
    for (int i = 1; i <= n; i++) {
        // Try every perfect square j*j that is <= i
        for (int j = 1; j * j <= i; j++) {
            int temp = j * j;
    // If we use this square (temp), 
    // we add 1 to the result of (i - temp)
            if (dp[i - temp] != INT_MAX && (i - temp >= 0)) {
                dp[i] = min(dp[i], 1 + dp[i - temp]);
            }
        }
    }
    return dp[n];
}
int main(){
    int n = 5;
    vector<int> dp(n + 1, -1);
    cout << minSquaresMem(n, dp);
}
