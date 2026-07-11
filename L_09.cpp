#include<iostream>
using namespace std;
int minElement(int array[], int size){
    int min = 0;
    for (int i = 0; i < size; i++){
        if (array[i] < array[min]){
            min = i;
        }   
    }
    cout << "Minimum element is: "<< array[min] << endl;
}
int maxElement(int array[], int size){
    int max = size - 1;
    for (int i = 0; i < size; i++){
        if (array[i] > array[max]){
            max = i;
        }   
    }
    cout << "Maximum element is: "<< array[max] << endl;
}
int sumOfArray(int array[], int size){
    int sum = 0;
    for (int i = 0; i < size; i++){
        sum += array[i];
    }
    cout << "Sum of all elements in the array is: " << sum << endl;
}
void linearSearch(int array[], int size, int target){
    for (int i = 0; i < size; i++){
        if (target == array[i]){
            cout << "Target element found" << endl;
            return;
        }
    }
    cout << "Target element not found" << endl;
}
void reverseArray(int num[], int size){
    for (int i = 0; i < size/2; i++){
        int temp = num[i];
        num[i] = num[size-i-1];
        num[size-i-1] = temp;
    }
    cout << "Reveresed Array is: " << endl;
    for (int i = 0; i < size; i++){
        cout << num[i] << " ";
    }   
}
int main(){
    // Finding Minimum and maximum elements
    int size;
    cout << "Enter the size of the array: ";
    cin >> size;
    int num[100];
    cout << "Enter " << size << " elements for the array: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    minElement(num, size);
    maxElement(num, size);
    // Homework Quesiton
    int sum = 0;
    sumOfArray(num, size);
    int target;
    cout << "Enter the target value: ";
    cin >> target;
    linearSearch(num, size, target);
    reverseArray(num, size);
}