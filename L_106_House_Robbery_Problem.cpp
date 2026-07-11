#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int solveRecursion(vector<int>& nums, int n) {
    if (n < 0) return 0;
    if (n == 0) return nums[0];

    // Choice 1: Rob current house + skip previous
    int rob = nums[n] + solveRecursion(nums, n - 2);
    // Choice 2: Skip current house
    int skip = solveRecursion(nums, n - 1);

    return max(rob, skip);
}

int solveMemo(vector<int>& nums, int n) {
    if (n < 0) return 0;
    if (n == 0) return nums[0];
    if (memo[n] != -1) return memo[n];

    int rob = nums[n] + solveMemo(nums, n - 2);
    int skip = solveMemo(nums, n - 1);

    return memo[n] = max(rob, skip);
}

int solveTabulation(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    vector<int> dp(n, 0);

    dp[0] = nums[0];
    if (n > 1) dp[1] = max(nums[0], nums[1]);

    for (int i = 2; i < n; i++) {
        dp[i] = max(dp[i - 1], nums[i] + dp[i - 2]);
    }

    return dp[n - 1];
}

long long int rob(vector<int>& nums) {
    int n = nums.size();

    long long int prev2 = 0; // Represents DP[i-2]
    long long int prev1 = nums[0]; // Represents DP[i-1]

    for (int currMoney : nums) {
        long long int temp = prev1;
        prev1 = max(prev1, currMoney + prev2);
        prev2 = temp;
    }
    return prev1;
}

long long int houseRobber(vector<int>& valueInHouse){
    int n = valueInHouse.size();
    if (n == 1)
        return valueInHouse[0];
    
    vector<int> first, second;
    
    for (int i = 0; i < n; i++){
        if (i != n-1)
            first.push_back(valueInHouse[i]);
        if (i != 0)
            second.push_back(valueInHouse[i]);
    }
    return max(rob(first), rob(second));
}


int main() {
    vector<int> houses = {2, 7, 9, 3, 1};
    int n = houses.size();
    vector<int> dp(n+1, -1);
    cout << "Maximum money robbed: " << rob(houses) << endl;
    return 0;
}