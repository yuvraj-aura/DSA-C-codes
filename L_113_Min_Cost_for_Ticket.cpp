#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int minCoins(int n, vector<int> &days, vector<int> &cost, int index) {
    // Base Case: If we have covered all travel days
    if(index >= n) {
        return 0;
    }

    // Option 1: Buy a 1-day pass
    int option1 = cost[0] + minCoins(n, days, cost, index + 1);

    // Option 2: Buy a 7-day pass
    // Find the next day we actually need to buy a ticket for
    int i;
    for(i = index; i < n && days[i] < days[index] + 7; i++);
    int option2 = cost[1] + minCoins(n, days, cost, i);

    // Option 3: Buy a 30-day pass
    for(i = index; i < n && days[i] < days[index] + 30; i++);
    int option3 = cost[2] + minCoins(n, days, cost, i);

    return min(option1, min(option2, option3));
}

int solveMem(int n, vector<int> &days, vector<int> &cost, int index, vector<int> &dp) {
    // Base Case
    if(index >= n)
        return 0;

    // Step 3: Check if answer already exists
    if(dp[index] != -1) {
        return dp[index];
    }

    // 1-day pass
    int option1 = cost[0] + solveMem(n, days, cost, index + 1, dp);

    // 7-day pass
    int i;
    for(i = index; i < n && days[i] < days[index] + 7; i++);
    int option2 = cost[1] + solveMem(n, days, cost, i, dp);

    // 30-day pass
    for(i = index; i < n && days[i] < days[index] + 30; i++);
    int option3 = cost[2] + solveMem(n, days, cost, i, dp);
    return dp[index] = min(option1, min(option2, option3));
}
int solveTab(int n, vector<int> &days, vector<int> &cost) {
    vector<int> dp(n + 1, INT_MAX);
    // Step 2: Base Case - Cost after all days are covered is 0
    dp[n] = 0;

    // Step 3: Iterate from n-1 down to 0
    for(int k = n - 1; k >= 0; k--) {
        // Option 1: 1-day pass
        int option1 = cost[0] + dp[k + 1];

        // Option 2: 7-day pass
        int i;
        for(i = k; i < n && days[i] < days[k] + 7; i++);
        int option2 = cost[1] + dp[i];

        // Option 3: 30-day pass
        for(i = k; i < n && days[i] < days[k] + 30; i++);
        int option3 = cost[2] + dp[i];

        dp[k] = min(option1, min(option2, option3));
    }
    return dp[0];
}
int minimumCoins(int n, vector<int> days, vector<int> cost) {
    int ans = 0;

    // Queues to store pairs of {day, cost_at_that_time}
    // monthly stores trips covered by a 30-day pass
    // weekly stores trips covered by a 7-day pass
    queue<pair<int, int>> monthly;
    queue<pair<int, int>> weekly;

    for (int day : days) {
        // Step 1: Remove expired passes from the front of the queues
        while (!monthly.empty() && monthly.front().first + 30 <= day)
            monthly.pop();

        while (!weekly.empty() && weekly.front().first + 7 <= day)
            weekly.pop();

        // Step 2: Add cost for the current day's pass options
        // We push {current_day, current_total_cost + pass_price}
        weekly.push({day, ans + cost[1]});
        monthly.push({day, ans + cost[2]});

        // Step 3: Update ans with the minimum of:
        // 1. Cost of a 1-day pass today
        // 2. The cheapest valid 7-day pass in our queue
        // 3. The cheapest valid 30-day pass in our queue
        ans = min(ans + cost[0], min(weekly.front().second, monthly.front().second));
    }
    return ans;
}


int main(){
    vector<int> days = {1,3,4,5,7,8,10};
    vector<int> cost = {2,7,20};
    int n = 7;
    vector<int> dp(n + 1, -1);
    cout << minCoins(n, days, cost, 0);
}
