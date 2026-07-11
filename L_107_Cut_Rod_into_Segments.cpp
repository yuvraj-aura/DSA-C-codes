#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;

int solveRecursion(int n, int x, int y, int z) {
    if (n == 0) return 0;
    if (n < 0) return INT_MIN;
    // Return negative infinity for invalid cuts

    int cutX = solveRecursion(n - x, x, y, z) + 1;
    int cutY = solveRecursion(n - y, x, y, z) + 1;
    int cutZ = solveRecursion(n - z, x, y, z) + 1;

    int ans = max({cutX, cutY, cutZ});
    if (ans < 0) return 0;
    else return ans;
}

int solveMemo(int n, int x, int y, int z, vector<int>& memo) {
    if (n == 0) return 0;
    if (n < 0) return INT_MIN;
    if (memo[n] != -1) return memo[n];

    int cutX = solveMemo(n - x, x, y, z, memo);
    int cutY = solveMemo(n - y, x, y, z, memo);
    int cutZ = solveMemo(n - z, x, y, z, memo);

    int ans = max({cutX, cutY, cutZ});
    
    if (ans == INT_MIN) return memo[n] = 0;
    return memo[n] = ans + 1;
}

int solveTabulation(int n, int x, int y, int z) {
    vector<int> dp(n + 1, INT_MIN);
    dp[0] = 0; 
    for (int i = 1; i <= n; i++) {
        if (i >= x && dp[i - x] != INT_MIN) 
            dp[i] = max(dp[i], dp[i - x] + 1);
            
        if (i >= y && dp[i - y] != INT_MIN) 
            dp[i] = max(dp[i], dp[i - y] + 1);
            
        if (i >= z && dp[i - z] != INT_MIN) 
            dp[i] = max(dp[i], dp[i - z] + 1);
    }
    return (dp[n] < 0) ? 0 : dp[n];
}

int main(){
    vector<int> nums = {9,3,3,3};
    vector<int> dp(nums[0]+1, -1);
    cout << solveMemo(nums[0], nums[1], nums[2], nums[3], dp);
    
}
