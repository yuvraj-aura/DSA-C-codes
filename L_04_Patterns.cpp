#include <iostream>
#include <bitset>
using namespace std;
int main(){
    // int n;
    // cout << "Enter the binary representation of a number: ";
    // cin >> n;
    // int count = 0;
    // while (n != 0){
    //     if (n&1){
    //         count++;
    //     }
    //     n = n>>1; // Right shift to get the next bit
    // }
    // cout << count << endl;

    for (int i = 0; i < n; i++){  //1      1 
        // for numbers            //12    21
        int k = 0;                //123  321
        for (; k < i+1; k++){     //12344321
            cout << k+1;
        }
        // for spaces
        for (int j = 0; j < n-i-1; j++){
            cout << " ";
        }
        // for spaces
        for (int j = 0; j < n-i-1; j++){
            cout << " ";
        }
        // for numbers
        for (int j = k; j > 0; j--){
            cout << j;
        }
        cout << endl;
    }

    // Conversion of negative integer to binary
    int n;
    cout << "Enter a number: ";
    cin >> n;
    int ans = 0,  i = 0;
    cout << bitset<32>(n) << endl;
    
}
