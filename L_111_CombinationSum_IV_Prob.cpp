#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int findWaysMem(vector<int> &num, int tar, vector<int> &dp) {
    if (tar == 0)
        return 1;
    if (tar < 0)
        return 0;

    // Step 3: Check if answer is already stored
    if (dp[tar] != -1)
        return dp[tar];

    int ans = 0;
    for (int i = 0; i < num.size(); i++) {
        ans += findWaysMem(num, tar - num[i], dp);
    }
    // Step 2: Store result in dp array before returning
    dp[tar] = ans;
    return dp[tar];
}
int solveTab(vector<int> &num, int tar) {
    vector<int> dp(tar + 1, 0);
    // Base Case - There is 1 way to make sum 0 (by choosing nothing)
    dp[0] = 1;

    // Step 3: Iterate through all target values from 1 to tar
    for (int i = 1; i <= tar; i++) {
        // For every target 'i', try every number in the given array
        for (int j = 0; j < num.size(); j++) {
            if (i - num[j] >= 0) {
                dp[i] += dp[i - num[j]];
            }
        }
    }
    return dp[tar];
}

int main(){
    vector<int> nums = {1,2,5};
    int target = 5;
    vector<int> dp(target + 1, -1);
    cout << findWaysMem(nums, target, dp);
}
