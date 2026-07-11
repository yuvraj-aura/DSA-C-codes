#include <iostream>
using namespace std;
void reverseString(string str, int len){
    if (len== 0)
        return;
    cout << str[len-1];
    reverseString(str, len-1);
}
bool isPalindrome(string s, int start){
    if (start >= s.length()-start-1)
        return 1;
    cout << "Comparing: " << s[start] << " and " << s[s.length()-start-1] << endl;
    if (s[start] != s[s.length()-start-1]){
        return 0;
    }else {
        return isPalindrome(s, start+1);
    }
}
int power(int num, int pow){
    if (pow == 0)
        return 1;
    if (pow == 1)
        return num;
    if (pow % 2 == 0)
        return power(num, pow/2) * power(num, pow/2);
    else
        return power(num, pow/2) * power(num, pow/2) * num;
}
void bubbleSort(int arr[], int size){
    if (size == 0 || size == 1) 
        return;
    for (int i = 0; i < size-1; i++){
        if (arr[i] > arr[i+1]){
            swap(arr[i], arr[i+1]);
        }
    }
    bubbleSort(arr, size-1);
}
void printArray(int arr[], int size){
    for (int i = 0; i < size; i++){
        cout << arr[i] << " ";
    } cout << endl<< endl;
}
void selectionSort(int arr[], int size){
    if (size <= 1)
        return;
    int minIndex = 0;
    for (int i = 1; i < size; i++){
        if (arr[i] < arr[minIndex])
            minIndex = i;    
    } // The classic selection‐sort guarantees exactly one swap per pass, for a total of O(n) swaps overall. That’s more efficient if swapping is expensive (e.g., swapping large structs).
    swap(arr[0], arr[minIndex]);
    selectionSort(arr+1, size-1);
}
void insertionSort(int arr[], int size){
    if (size <= 1)
        return;
    // 1️⃣ Recursively sort first size-1 elements
    insertionSort(arr, size - 1);

    // 2️⃣ Insert the last element (key) into the sorted prefix arr[0..size-2]
    int key = arr[size - 1];
    int j = size - 2;

    // Shift elements that are greater than key to one position ahead
    while (j >= 0 && arr[j] > key) {
        arr[j + 1] = arr[j];
        --j;
    }
    // Place key in its correct location
    arr[j + 1] = key;
}

int main(){
    string str;
    int arr[10] = {0}, size;
    cout << "Enter the size: ";
    cin >> size;
    cout << "Enter the values for the array: ";
    for (int i = 0; i < size; i++){
        cin >> arr[i];
    }
    insertionSort(arr, size);
    printArray(arr, size);
    return 0;
}
