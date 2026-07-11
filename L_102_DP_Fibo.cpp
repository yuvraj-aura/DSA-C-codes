#include <iostream>
#define MOD 1000000007
using namespace std;
int nthFibo(int n, vector<int> dp){
    if (n <= 0)
        return n;
    // Step 3: checking prev calculated values
    if (dp[n] != -1)
        return dp[n];
    // step2: memoization
    dp[n] = nthFibo(n-1, dp) + nthFibo(n-2, dp);
    return dp[n];
}
int main(){
    int n;
    cin >> n;
    // Step 1: creating vector
    vector<int> fibo_dp(n+1, -1);
    cout << nthFibo(n, fibo_dp);

    // Tabulation
    vector<int> dp(n+1);
    dp[0] = 0;
    dp[1] = 1;
    for (int i = 2; i <= n; i++)
        dp[i] = dp[i-1] + dp[i-2];

    cout << dp[n];

    // Space Optimization
    int prev2 = 0;
    int prev1 = 1;
    if (n == 0)
        return prev2;
    if (n == 1)
        return prev1;
    for (int i = 2; i <= n; i++){
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    cout << prev1;
}
