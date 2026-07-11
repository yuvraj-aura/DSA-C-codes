#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;

// int minElementRecMem(vector<int> &num, int target, vector<int> &dp){
//     if(target == 0)
//         return 0;
//     if (target < 0)
//         return INT_MAX;
        
//     // Step3: check prev calc. values
//     if (dp[target] != -1)
//         return dp[target];
        
//     int mini = INT_MAX;
//     for (int i = 0; i < num.size(); i++){
//         int ans = minElementRecMem(num, target-num[i], dp);
//         if(ans != INT_MAX)
//             mini = min(mini, 1+ans);
//     }
//     dp[target] = mini;
//     if (mini != INT_MAX)
//         return mini;
//     else
//         return -1;
// }
int minElementTab(vector<int> &num, int target){
    // 	Step1: create dp vector
	vector<int> dp(target+1, INT_MAX);
	dp[0] = 0;
	for (int i = 1; i <= target; i++){
	    // trying to solve for every amount from 1 to target(x)
	    for (int j = 0; j < num.size(); j++){
	        if ((i-num[j] >= 0) && (dp[i-num[j]] != INT_MAX)){
               dp[i] = min(dp[i], 1 + dp[i-num[j]]);
	        }
	    }
	}
    if (dp[target] != INT_MAX)
        return dp[target];
    else
        return -1;
}

int main() {
	vector<int> coins = {1,2, 3};
	int target = 7;
    // 	Step1: create dp vector
	vector<int> dp(target+1, -1);
	cout << minElementTab(coins, target);

}
