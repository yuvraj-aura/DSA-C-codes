#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int maxSumRec(vector<int>& nums, int index){
    if (index == 0)
        return nums[index];
    if (index < 0)
        return 0;
    int inc = maxSumRec(nums, index-2) + nums[index];
    int exc = maxSumRec(nums, index-1) + 0;
    return max(inc, exc);
}
int maxSumMem(vector<int>& nums, int index, vector<int>& dp){
    if (index == 0)
        return nums[index];
    if (index < 0)
        return 0;
        
    if (dp[index] != -1)
        return dp[index];
    int inc = maxSumMem(nums, index-2, dp) + nums[index];
    int exc = maxSumMem(nums, index-1, dp) + 0;
    dp[index] = max(inc, exc);
    return dp[index];
}
int maxSumTab(vector<int>& nums){
    int n = nums.size();
    vector<int> dp(n, 0);
    dp[0] = nums[0];
    
    for (int i = 1; i < nums.size(); i++){
        int inc = dp[i-2] + nums[i];
        int exc = dp[i-1] + 0;
        dp[i] = max(inc, exc);
    }
    return dp[n-1];
}
int maxSumSpaceOPt(vector<int>& nums){
    int n = nums.size();
    int prev2 = 0;
    int prev1 = nums[0];
    for (int i = 1; i < nums.size(); i++){
        int inc = prev2 + nums[i];
        int exc = prev1 + 0;
        int ans = max(inc, exc);
        prev2 = prev1;
        prev1 = ans;
    }
    return prev1;
}
int main(){
    vector<int> nums = {9,9,8,2};
    
    int n = nums.size();
    vector<int> dp(n+1, -1);
    cout << maxSumSpaceOPt(nums);
    
}
