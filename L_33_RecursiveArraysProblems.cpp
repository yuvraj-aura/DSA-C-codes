#include <iostream>
using namespace std;
void printArray(int arr[], int size){
    cout << "Array is of size: " << size << " and its elements are: " << endl;
    for (int i = 0; i < size; i++){
        cout << arr[i] << " ";
    } cout << endl << endl;
    
}
int isSorted(int arr[], int size){
    if (size == 0 || size == 1){
        return 1;
    }
    if (arr[0] > arr[1]){
        return 0;
    }else{
        return isSorted(arr+1, size-1);
    }
}
int returnSum(int arr[], int size, int sum){
    if (size == 0){
        return sum;
    }
    sum += arr[0];
    return returnSum(arr+1, size-1, sum);
}
int linearSearch(int arr[], int size, int key){
    if (size == 0){
        return 0;
    }
    if (arr[0] == key){ return 1; }
    else{ return linearSearch(arr+1, size-1, key); }
}
int binarySearch(int arr[], int start, int end, int key){
    if(start > end)
        return 0;
    int mid = start + (end-start)/2;
    if (arr[mid] == key)
        return  1;
    else if (arr[mid] > key){
        return binarySearch(arr, start, mid-1, key);
    } else {
        return binarySearch(arr, mid+1, end, key);
    }
}
int firstOcc(int arr[], int start, int end, int key){
    int mid = start + (end-start)/2;
    int ans = -1;
    if (start > end) 
        return ans;
    if (arr[mid] == key){
        ans = mid;
        return firstOcc(arr, start, mid-1, key);
    }
    else if (arr[mid] > key) {
        return firstOcc(arr, start, mid-1, key);
    } else {
        return firstOcc(arr, mid+1, end, key);
    }
}
int lastOcc(int arr[], int start, int end){}
int peakInAMountain(int arr[], int start, int end){}
int pivotElement(int arr[], int start, int end){}
int searchInSortedRotatedArray(int arr[], int start, int end){}
int integerPartSQRT(int arr[], int start, int end){}
int morePrecisedSQRT(int arr[], int start, int end){}



int main(){
    int size, arr[50];
    cout << "Enter the size of the array: ";
    cin >> size;
    cout << "Enter elements for array: ";
    for (int i = 0; i < size; i++){
        cin >> arr[i];
    }
    cout << firstOcc(arr, 0,size-1, 5);
    return 0;
}
