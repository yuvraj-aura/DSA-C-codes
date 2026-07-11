#include <iostream>
#include<algorithm>
using namespace std;
void printArray(int array[], int size){
    for (int i = 0; i < size; i++){
        cout << array[i] << ", ";
    }
}
void selectionSort(int array[], int size){
    for (int i = 0; i < size-1; i++){
        int minIndex = i;
        for (int j = i+1; j < size; j++){
            if (array[j] < array[minIndex]){
                minIndex = j;
            }
        }
        swap(array[i], array[minIndex]);
    }
    printArray(array, size);
}
void bubbleSort(int array[], int size){
    bool swapped = false;
    for (int i = 0; i < size-1; i++){
        for (int j = 0; j < size-i-1; j++){
            if (array[j] > array[j+1]){
                swap(array[j], array[j+1]);
                swapped = true;
            }
        }
        if (swapped == 0) break;
    }
    printArray(array, size);
}
void insertionSort(int arr[], int size){
    for (int i = 1; i < size; i++) {
        int temp = arr[i];
        cout <<"Temp: " << temp << endl;
        int j = i-1;
        cout << "j is: " << j << endl;
        for(; j>=0; j--) {
            if (temp < arr[j]){
                cout << "arr[" << j << "]: " << arr[j] << " " << "arr[" << j+1 << "]: " << arr[j+1] << endl;
                arr[j+1] = arr[j];
                cout << "arr[" << j << "]: " << arr[j] << " " << "arr[" << j+1 << "]: " << arr[j+1] << endl;
            }else {break;}
        }
        arr[j+1] = temp;
        cout << "arr[" << j+1 << "]: " << arr[j+1] << endl;
        cout << "Array after "<< i << "th round: ";
        printArray(arr, size);
        cout << endl;
    }
}
int main(){
    int num[10], size;
    cout << "Enter the size: ";
    cin >> size;
    cout << "Enter " << size << " elements for the array: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    selectionSort(num, size);
    cout << endl;
    bubbleSort(num, size);
    cout << endl;
    insertionSort(num, size);
    return 0;
}
