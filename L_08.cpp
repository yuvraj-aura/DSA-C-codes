#include<iostream>
using namespace std;
int nthFibo(int n){
    int a = 0, b = 1, c;
    if ( n == 1 )return 0;
    else if ( n == 2 )return 1;
    else {
        for (int i = 1; i < n-1; i++){
            c = a + b;
            a = b;
            b = c;
        }
        return c;
    }
}
int Total1bit(int a){
    int count = 0;
    while (a > 0){
        if ( a & 1){
            count++;
        }
        a = a >> 1;
    }
    return count;
}
int main () {
    // int num1, num2;
    // char operation;
    // cout << "Enter 1st number: ";
    // cin >> num1;
    // cout << "Enter 2nd number: ";
    // cin >> num2;
    // cout << "Enter the operation: " << endl;
    // cin >> operation;
    // switch (operation) {
    //     case '+': cout << num1 <<" " << operation << " " << num2 << " = " << num1 + num2;
    //              break;
    //     case '-': cout << num1 <<" " << operation << " " << num2 << " = " << num1 - num2;
    //              break;
    //     case '*': cout << num1 <<" " << operation << " " << num2 << " = " << num1 * num2;
    //              break;
    //     case '/': cout << num1 <<" " << operation << " " << num2 << " = " << num1 / num2;
    //              break;
    //     case '%': cout << num1 <<" " << operation << " " << num2 << " = " << num1 % num2;
    //              break;
    //     default : "Wrong operation";
    // }

    // // SwitchCase 
    int total_amount, R100notes = 0, R50notes = 0, R20notes = 0, R1notes = 0;
    cout << "Enter the total amount: " << endl;
    cin >> total_amount;
    int total = total_amount;
    int num = 1;
    switch (num) {
        case 1: R100notes = total_amount / 100;
                total_amount %= 100;
        case 2: R50notes = total_amount / 50;
                total_amount %= 50;
        case 3: R20notes = total_amount / 20;
                total_amount %= 20;
        case 4: R1notes = total_amount;
    }
    cout << total << " requires " << R100notes << " 100 Rs notes, " << R50notes << " 50 Rs notes, " << R20notes << " 20 Rs notes, " << total_amount << " 1 Rs notes.";
    
    // Homework Question 2       
    int a,b;
    cout << "Enter 1st number: ";
    cin >> a;
    cout << "Enter 2nd number: ";
    cin >> b;
    int ans = Total1bit(a) + Total1bit(b);
    cout << "Total 1 bits in " << a << " and " << b << " is: " << ans << endl;

    // Homework Question 3  - to get the nth fibonacci seq
    // int index;
    // cout << "Enter the index of the fibonacci Seq: ";
    // cin >> index;
    // int fibo = nthFibo(index);
    // cout << fibo << " is at " << index << "th index in Fibonacci sequence.";
}