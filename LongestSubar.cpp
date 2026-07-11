#include <bits/stdc++.h>
using namespace std;
void longestSubarr(int arr[],  int n, int k){
    int max_length = 0;
    for (int i = 0; i < n; i++){
        int sum = 0;
        for (int j = i; j < n; j++){
            sum += arr[j];
            if (sum == k){
                max_length = max(max_length, j-i+1);
                break;
            }
            
        }
    }
    cout << max_length;
}
int main() {
    int n;
    cin >> n;
    int arr[n];
    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }
    longestSubarr(arr, n, 0);
}
