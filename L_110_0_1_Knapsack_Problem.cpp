#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int solveMem(vector<int>& weight, vector<int>& value, int index, int capacity, vector<vector<int>>& dp) {
    // BASE CASE
    if(index == 0) {
        if(weight[0] <= capacity)
            return value[0];
        else
            return 0;
    }

    // Step 3: Check if answer already exists in the 2D table
    if(dp[index][capacity] != -1)
        return dp[index][capacity];

    // INCLUDE
    int include = 0;
    if(weight[index] <= capacity)
        include = value[index] + solveMem(weight, value, index - 1, capacity - weight[index], dp);

    // EXCLUDE
    int exclude = 0 + solveMem(weight, value, index - 1, capacity, dp);
    dp[index][capacity] = max(exclude, include);
    return dp[index][capacity];
}
int solveTab(vector<int>& weight, vector<int>& value, int n, int maxWeight) {
    // Step 1: Create 2D DP table
    vector<vector<int>> dp(n, vector<int>(maxWeight + 1, 0));

    // Step 2: Analyze Base Case (index 0)
    for(int w = weight[0]; w <= maxWeight; w++) {
        if(weight[0] <= maxWeight)
            dp[0][w] = value[0];
        else
            dp[0][w] = 0;
    }

    // Step 3: Fill the rest of the table
    for(int index = 1; index < n; index++) {
        for(int w = 0; w <= maxWeight; w++) {
            int include = 0;
            if(weight[index] <= w)
                include = value[index] + dp[index - 1][w - weight[index]];

            int exclude = 0 + dp[index - 1][w];

            dp[index][w] = max(exclude, include);
        }
    }
    return dp[n - 1][maxWeight];
}

int solveSpaceOpt(vector<int>& weight, vector<int>& value, int n, int maxWeight) {
    // Step 1: Create two vectors of size maxWeight + 1
    vector<int> prev(maxWeight + 1, 0);
    vector<int> curr(maxWeight + 1, 0);

    // Step 2: Base Case (Handle the first item)
    for(int w = weight[0]; w <= maxWeight; w++) {
        if(weight[0] <= maxWeight)
            prev[w] = value[0];
        else
            prev[w] = 0;
    }
    for(int index = 1; index < n; index++) {
        for(int w = 0; w <= maxWeight; w++) {
            
        // INCLUDE: take value from the PREVIOUS row at a reduced weight
            int include = 0;
            if(weight[index] <= w)
                include = value[index] + prev[w - weight[index]];

        // EXCLUDE: take value from the PREVIOUS row at the same weight
            int exclude = 0 + prev[w];
            curr[w] = max(exclude, include);
        }
        prev = curr;
    }
    return prev[maxWeight];
}

int solveUltraSpaceOpt(vector<int>& weight, vector<int>& value, int n, int maxWeight) {
    // Step 1: Create only one row (prev) to store values
    vector<int> prev(maxWeight + 1, 0);

    // Step 2: Base Case (First Row)
    for(int w = weight[0]; w <= maxWeight; w++) {
        if(weight[0] <= maxWeight)
            prev[w] = value[0];
        else
            prev[w] = 0;
    }

    // Step 3: Fill using the same row (Backwards)
    for(int index = 1; index < n; index++) {
        // We go from right to left (maxWeight down to 0) 
        // to ensure we use values from the previous item's state
        for(int w = maxWeight; w >= 0; w--) {
            int include = 0;
            if(weight[index] <= w)
                include = value[index] + prev[w - weight[index]];

            int exclude = 0 + prev[w];
            prev[w] = max(exclude, include);
        }
    }
    return prev[maxWeight];
}

int main(){
    vector<int> weight = {1,2,4,5};
    vector<int> value = {5,4,8,6};
    int maxWeight = 5;
    int n = weight.size();
    
    // Create a 2D DP table: rows = n, columns = maxWeight + 1
    // Initialize all values with -1
    vector<vector<int>> dp(n, vector<int>(maxWeight + 1, -1));
    
    cout << solveSpaceOpt(weight, value, n - 1, maxWeight);
}
