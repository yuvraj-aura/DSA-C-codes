#include <iostream>
#include <math.h>
using namespace std;
int main(){   
    int n;                            // Reversing a number
    cout << "Enter a number: ";
    cin >> n;
    // int ans = 0, i = 0;
    // while (n != 0){
    //     int lastdig = n % 10;
    //     ans = lastdig + (ans*10);
    //     n /= 10;
    //     i++;
    // }
    // cout << "reversed number is: " << ans << endl;


    // Complement of the integer
    int m = n;
    int mask = 0;
    if (n == 0){
        return 1;
    }
    while (m != 0){
        mask  = (mask << 1) | 1;
        m = m >> 1;
    }
    int ans = (~n) & mask;
    cout << "the complement of " << n << " is: " << ans << endl;

    // Checking power of 2
    // int ans = 0, power = 2;
    // while (ans < 30){
    //     if (n == power){
    //         cout << n << " is a power of 2.";
    //         break;
    //     }
    //     power *= 2;
    //     ans++;
    // }
    return 0;
}