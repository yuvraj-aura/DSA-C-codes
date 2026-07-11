int solve(vector<int> cost, int cur_Stair, vector<int>& dp){
    if (cur_Stair == 0)
        return cost[0];
    if (cur_Stair == 1)
        return cost[1];

    // step3: check prev calc. value
    if (dp[cur_Stair] != -1)
        return dp[cur_Stair];
    // Step2: memoization
    dp[cur_Stair] = cost[cur_Stair] + min(solve(cost, cur_Stair-1, dp), solve(cost, cur_Stair-2, dp));
    return dp[cur_Stair];
}

// Tabulatoin
int solve2(vector<int> cost, int nStairs){
    // Step1: Creation of dp
    vector<int> dp;
    // Step2: base case analyse
    dp[0] = cost[0];
    dp[1] = cost[1];

    // Step3: iterative calc. for rem steps
    for (int i = 2; i < nStairs; i++){
        dp[i] = min(dp[i-1], dp[i-2]) + cost[i];
    }
    return min(dp[nStairs-1], dp[nStairs-2]);
}
// Space Optimisation
int solve3(vector<int> cost, int nStairs){
    int prev2 = cost[0];
    int prev1 = cost[1];
    for(int i = 2; i < nStairs; i++){
        int cur = min(prev1, prev2) + cost[i];
        prev2 = prev1;
        prev1 = cur;
    }
    return min(prev1, prev2);
}
int main(){
    vector<int> cost = {10, 15, 20};
    int n = cost.size();

    // Step1: creation of dp array
    vector<int> dp(n+1, -1);
    cout << min(solve(cost, n-1, dp), solve(cost, n-2, dp));


    // For tabulation
    cout << solve2(cost, n);
}
