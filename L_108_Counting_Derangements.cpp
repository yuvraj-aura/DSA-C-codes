#include <iostream>
#include <algorithm>
#include <vector>
#include <climits>
using namespace std;
#define mod 1000000007


long long int countDerangements(int n) {    
    if (n == 1) return 0;
    if (n == 2) return 1;

    return ( ((n - 1) % mod) * ( (countDerangements(n - 1) % mod) + (countDerangements(n - 2) % mod) ) );
}
long long int solveMemo(int n, vector<long long>& dp) {
    if (n == 1) return 0;
    if (n == 2) return 1;

    if (dp[n] != -1)
        return dp[n];

    long long firstPart = (n - 1) % mod;
    long long secondPart = (solveMemo(n - 1, dp) % mod + 
    solveMemo(n - 2, dp) % mod) % mod;
    
    return dp[n] = (firstPart * secondPart) % mod;
}
long long solveTab(int n) {
    vector<long long> dp(n + 1, 0);
    dp[1] = 0;
    dp[2] = 1;

    // Fill the table iteratively
    for (int i = 3; i <= n; i++) {
        long long first = (i - 1) % mod;
        long long second = (dp[i - 1] % mod + dp[i - 2] % mod) % mod;
        dp[i] = (first * second) % mod;
    }
    return dp[n];
}
long long solveOptimized(int n) {
    long long prev2 = 0; // Represents f(1)
    long long prev1 = 1; // Represents f(2)

    for (int i = 3; i <= n; i++) {
        long long first = (i - 1) % mod;
        long long second = (prev1 + prev2) % mod;
        long long curr = (first * second) % mod;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}
int main() {
    int n = 4;
    vector<long long int> dp(n+1, -1);
    cout << "Total derangements for " << n << " is: " << solveTab(n) << endl;
    return 0;
}
