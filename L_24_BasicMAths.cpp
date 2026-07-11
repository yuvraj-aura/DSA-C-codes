#include <iostream>
#include<vector>
#include <cstring> // For memset
#include <cmath>
#include<algorithm>
using namespace std;
void sieve_Of_Eratosthenes( int n ){
    int count = 0;
    vector <bool> prime (n+1, true);
    prime[0] =prime[1] = false;
    for (int i = 2; i < n; i++){
        if (prime[i]){
            count++;

            for (int j = 2*i; j < n; j+=i){
                prime[j] = false;
            }
        }
    }
    cout << count;
}

int gcd(int a, int b){
    int ans= -1;
    for (int i = 1; i <= min(a,b); i++){
        if ((a % i == 0) && (b % i == 0)){
            ans = i;
        }
    }
    return ans;
}
int euclidGCD(int a, int b) {
    if (a == 0){ return b;}
    if (b == 0) { return a;}
    while (a != b)
    {
        if (a > b){
            a =a -b;
        } else {
            b= b-a;
        }
    }
    return a;
}

int modularExponentiation(int num, int power, int modulo) {
    int result = 1;
    while (power > 0){
        if (power & 1) {  // odd power
            result = (1LL * result * (num % modulo)) % modulo;
        }
        num = (1LL * (num % modulo) * (num % modulo) ) % modulo;
        power = power >> 1  ;
    }
    return result;
}

void pigeonholeSort(vector<int>& arr) {
    int min_val = arr[0];
    int max_val = arr[0];
    for (int x : arr) {
        if (x < min_val) min_val = x;
        if (x > max_val) max_val = x;
    }
    int range = max_val - min_val + 1;
    vector<vector<int>> holes(range);
    for (int x : arr) {
    // Placing elements into pigeonholes
        holes[x - min_val].push_back(x); 
    }
    int index = 0;
    for (int i = 0; i < range; ++i) {
        for (int x : holes[i]) {
    // Collecting elements from pigeonholes
            arr[index++] = x; 
        }
    }
}

// C++ program to find nth catalan number
int findCatalan(int n, int mod = 1000000007) {
     vector<long long> dp(n + 1);
    dp[0] = dp[1] = 1;

    for (int i = 2; i <= n; ++i) {
        dp[i] = 0;
        for (int j = 0; j < i; ++j) {
            dp[i] = (dp[i] + dp[j] * dp[i - j - 1] % mod) % mod;
        }
    }
    return dp[n];
}

// Function to find primes up to a limit using simple sieve
vector<int> simpleSieve(int limit) {
    std::vector<bool> isPrime(limit + 1, true);
    isPrime[0] = isPrime[1] = false;
    for (int p = 2; p * p <= limit; ++p) {
        if (isPrime[p]) {
            for (int i = p * p; i <= limit; i += p)
                isPrime[i] = false;
        }
    }
    vector<int> primes;
    for (int p = 2; p <= limit; ++p) {
        if (isPrime[p]) {
            primes.push_back(p);
        }
    }
    return primes;
}
void segmentedSieve(long long L, long long R) {
    if (L < 2) L = 2; // Primes start from 2
    // Step 1: Pre-compute primes up to sqrt(R)
    long long limit = sqrt(R);
    vector<bool> isPrimeSmall(limit + 1, true);
    isPrimeSmall[0] = isPrimeSmall[1] = false;
    for (long long p = 2; p * p <= limit; ++p) {
        if (isPrimeSmall[p]) {
            for (long long i = p * p; i <= limit; i += p)
                isPrimeSmall[i] = false;
        }
    }
    vector<long long> primes;
    for (long long p = 2; p <= limit; ++p) {
        if (isPrimeSmall[p]) {
            primes.push_back(p);
        }
    }
    // Step 2: Initialize segmented sieve array
    vector<bool> isPrimeSegment(R - L + 1, true);
    // Step 3: Mark multiples in the segment
    for (long long p : primes) {
        long long start_multiple = max(p * p, (L + p - 1) / p * p);
        for (long long i = start_multiple; i <= R; i += p) {
            isPrimeSegment[i - L] = false;
        }
    }
    // Step 4: Identify and print primes in the segment
    for (long long i = 0; i <= (R - L); ++i) {
        if (isPrimeSegment[i]) {
            cout << (L + i) << " ";
        }
    }
    cout << endl;
}

int factorial (int n, int mod = 1000000007){
    int fact = 1;
    for (int i = 1; i <= n; i++){
        fact = (1LL * fact  * i) % mod;
    }
    return fact;
}

int main(){
    int n,p,m;
    cout<< "Enter a number: ";
    cin >> n ;
    // cout << factorial(n);
    // vector<int> arr = {8, 3, 2, 7, 4, 6, 8};
    // pigeonholeSort(arr);
    // for (int x : arr) {
    //     cout << x << " ";
    // }
    cout << endl; // Output: 2 3 4 6 7 8 8
    int res = factorial(n);
    cout << res;
    return 0;
}
