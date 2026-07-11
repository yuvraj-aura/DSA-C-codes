#include <iostream>
using namespace std;
int fibonacci(int n){
    if (n >= 0){
        if (n == 0 || n == 1) return n;
        return fibonacci(n-1) + fibonacci(n-2);
    }
}
int countstairs(int n){
    if (n < 0) return 0;
    if (n == 0) return 1;
    else {
        return countstairs(n-1) + countstairs(n-2);
    }
}
void sayDigits(int n){
    string countings[10] = {"Zero","One","Two","Three","Four","Five","Six","Seven","Eight","Nine"};
    if (n==0) return;
    sayDigits(n/10);
    cout << countings[n%10] << " ";
}

int main(){
    int n;
    cout << "Enter the value of n: ";
    cin >> n;
    cout << fibonacci(n);
    cout << endl;
    return 0;
}
