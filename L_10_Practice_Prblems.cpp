#include <iostream>
#include<algorithm>
using namespace std;
void printArray(int arr[], int size){
    for (int i = 0; i < size; i++){
        cout << arr[i] << " ";
    } cout << endl;
}
void swapAlternative(int array[], int size){
    for (int i = 0; i < size; i+=2){
        if (i+1 < size){
            swap(array[i],array[i+1]);
        }
    } printArray(array, size);
}
void uniqueElement(int array[], int size){
    int count = 0;
    for(int i = 0; i < size; i++){
        count = count ^ array[i];
    }
    cout << "Unique Element is: " << count << endl;
}
void duplicateElement(int array[], int size){
    int dupElement = 0;
    for (int i = 0; i < size; i++){
        dupElement = dupElement ^ array[i];
    }
    for (int i = 0; i < size; i++){
        dupElement = dupElement ^ i;
    }
    cout << "Duplicate Element is: " << dupElement << endl;
}
void doubleDuplicate(int array[], int size) {}
    int doubDuplicate[10] = {0}, i, k = 0;
    for (i = 0; i < size; i++){
        for (int j = 0; j < size && j != i; j++){
            if (array[i] == array[j]){
                doubDuplicate[k] = array[i];
                k++;
            }
        }   
    }
    cout << "Duplicate Elements are: ";
    printArray(doubDuplicate, k);
}
void intersectionOfArray(int array1[], int size, int array2[], int size1){
    int i = 0, j = 0;
    while (i < size && i < size1){
        if (array1[i] == array2[j]){
            cout << array1[i] << " ";
            i++;
            j++;
        } else if ( array1[i] < array2[j]) {
            i++;
        } else {
            j++;
        }
    }
}
void pairSum (int array[], int size, int sum){
    sort(array, array + size);
    for (int i = 0; i < size; i++){
        for (int j = i+1; j < size; j++){
            int tempSum = array[i] + array[j] ;   
            if (tempSum == sum){
                cout << min(array[i], array[j]) << " " << max(array[i], array[j]) << ";  "<< endl;
            }
        }
    }
}
void tripletSum(int array[], int size, int sum){
    for (int i = 0; i < size; i++){
        for (int j = i+1; j < size; j++){
            for (int k = j+1; k < size; k++){
                int tempSum = array[i] + array[j] + array[k];   
                if (tempSum == sum){
                    cout << array[i] << " " << array[j] << " " << array[k] << ";  "<< endl;
                }
            }
        }
    }
}
void sort01(int array[], int size){
    int i = 0, j = size-1;
    while(i < j){
        if (array[i] == 0){
            i++;
        } else if ( array[j] ==1){
            j--;
        } else{
            swap(array[i], array[j]);
            i++;
            j--;
        }
    }
    printArray(array, size);  
}
void sort012(int array[], int size){
    int low = 0, mid = 0, high = size - 1;
    while (mid <= high) {
        if (array[mid] == 0) {
            swap(array[low++], array[mid++]);
        } else if (array[mid] == 1) {
            mid++;
        } else {
            swap(array[mid], array[high--]);
        }
    }
    printArray(array, size);
}
int main(){
    int num[100], size, size1, num2[100], sum;
    cout << "Enter the size of the array 1: ";
    cin >> size;
    cout << "Enter " << size << " values: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    // cout << "Enter the sum: ";
    // cin >> sum;
    // cout << "Array after alternative swaps: ";
    // swapAlternative(num, size);
    // uniqueElement(num, size);
    duplicateElement(num, size);
    // doubleDuplicate(num,size);
    // intersectionOfArray(num, size, num2, size1);
    // pairSum(num, size, sum);
    // tripletSum(num, size, sum);
    // sort01(num, size);
    // sort012(num, size);
    return 0;
}
