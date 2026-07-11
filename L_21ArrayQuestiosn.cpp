#include <iostream>
using namespace std;
void printArray(int array[], int size){
    for (int i = 0; i < size; i++){
        cout << array[i] << ", ";
    }}
void rotate(int array[], int size, int rotation){
    int tempArr[10];
    for (int i = 0; i < size; i++){
        tempArr[ ( i + rotation ) % size] = array[i];
    }
    array = tempArr;
}
void SortedArray(int array[], int size){
    int count = 0;
    for (int i = 1; i < size; i++) {
        if (array[i-1]> array[i]){
            count++;
        }
        if( array[size-1] > array[0]) count++;
    }
    if (count <= 1) { cout << "Array is sorted";}    
    else { cout << "Array is not sorted";}    
}
void sumOfArrays(int a[], int size, int b[], int size2){
    int i = size - 1, j = size2 - 1, carry = 0;
    int k = max(size, size2);
    int result[20]; // safer, bigger size

    while (i >= 0 || j >= 0 || carry != 0) {
        int val1 = (i >= 0) ? a[i--] : 0;
        int val2 = (j >= 0) ? b[j--] : 0;
        int sum = val1 + val2 + carry;
        carry = sum / 10;
        result[k--] = sum % 10;
    }printArray(result, max(size,size2)+1);
}
int main(){
    int num[10], size, num2[10], size2;
    cout << "Enter the size of the array: ";
    cin >> size;
    cout << "Enter " << size << " elements for the array: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    cout << "Enter the size of the array2: ";
    cin >> size2;
    cout << "Enter " << size2 << " elements for the array: ";
    for (int i = 0; i < size2; i++){
        cin >> num[i];
    }
    // rotate(num, size, 2);
    // SortedArray(num, size);
    sumOfArrays(num, size, num2, size2);
    return 0;
}
