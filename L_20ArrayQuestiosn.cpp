#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;
void printArray(int array[], int size){
    for (int i = 0; i < size; i++){
        cout << array[i] << ", ";
    }}
void reverseafterStart(int array[], int size, int startingIndex){
    int s = startingIndex, e = size-1;
    while (s <= e){
        swap(arr[s], arr[e]);
        s++;
        e--;
    }    
    cout << "Reversed Vector: ";
    printArray(array, size);    
}
void mergeSortedArrays(int array[], int size, int array2[], int size2){
    int k = 0, mergedArray[20]={0}, i = 0, j = 0;
    while (i<size && j<size2){
        if (array[i] < array2[j]){
            mergedArray[k++] = array[i++];
        } else{
            mergedArray[k++] = array2[j++];
        }
    }
    while (i < size){
        mergedArray[k++] = array[i++];
    }
    while (j < size2){
        mergedArray[k++] = array2[j++];
    }
    printArray(mergedArray, k);
}
void mergeSortedArraysInOne(int array[],int size, int array2[], int size2){
    int i = size-1, j = size2-1, k = size+size2-1;
    while (i >= 0 && j >= 0){
        if (array[i] > array2[j]){
            array[k--] = array[i--];
        } else {
            array[k--] = array2[j--];
        }
    }
    while (j >= 0){ // if some elemnents left in array2
        array[k--] = array2[j--];
    }
    printArray(array, size+size2);   
}
void moveZeroesToEnd(int array[], int size){
    int nonZeroIndex = 0;
    for (int i = 0; i < size; i++) {
        if (array[i] != 0) {
            swap(array[i], array[nonZeroIndex++]);
        }
    }printArray(array, size);
}
int main(){
    int startingIndex, num[10], size, num2[10], size2;
    cout << "Enter the size of the array: ";
    cin >> size;
    cout << "Enter " << size << " elements for the array: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    cout << "Enter the size of the array: ";
    cin >> size2;
    cout << "Enter " << size2 << " elements for the array: ";
    for (int i = 0; i < size2; i++){
        cin >> num2[i];
    }
    reverse(num, size, 3);
    
    return 0;
}
