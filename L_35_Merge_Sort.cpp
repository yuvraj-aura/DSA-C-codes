#include <iostream>
#include<algorithm>
using namespace std;
void printArray(int arr[], int size){
    for (int index = 0; index < size; index++){
        cout << arr[index] << " ";
    } cout << endl << endl;
}
void merge(int arr[], int start, int end){
    int mid = start + (end - start) / 2;  // if copied into the original mergesort function, remove this line
    int len1 = mid - start + 1; // Size of left subarray
    int len2 = end - mid; // Size of right subarray
    int *left = new int[len1];
    int *right = new int[len2];
    // Copy data to left subarray
    for (int index = 0; index < len1; index++) {
        left[index] = arr[start + index]; 
    }  // Copy data to right subarray
    for (int index2 = 0; index2 < len2; index2++) {
        right[index2] = arr[mid + 1 + index2]; 
    } 
    int index = 0, index2 = 0, mainArrayIndex = start;
    while (index < len1 && index2 < len2) {
        if (left[index] <= right[index2]) {
            arr[mainArrayIndex++] = left[index++];
        } else {
            arr[mainArrayIndex++] = right[index2++];
        }
    }
    // copy any remaining elements from left subarray
    while (index < len1) {
        arr[mainArrayIndex++] = left[index++];
    }
    // copy any remaining elements from right  subarray
    while (index2 < len2) {
        arr[mainArrayIndex++] = right[index2++];
    }
    delete[] left; // Freeing allocated memory
    delete[] right;
}
void mergeSort(int arr[], int start, int end){
    if (start >= end) return; // Base case: if the array has one or no elements
    int mid = start + (end - start) / 2; // Find mid
    mergeSort(arr, start, mid); // Sort the left half
    mergeSort(arr, mid + 1, end); // Sort the right half

    // Merge the sorted halves
    merge(arr, start, end);
}

// Quick Sorting
int partition(int arr[], int start, int end){
    int count = 0;
    int pivot = arr[start]; // chosing the first element as pivot
    for (int i = start+1; i <= end; i++){
        if (arr[i] <= pivot) count++;
    }
    int pivotIndex = start + count;
    swap(arr[pivotIndex], arr[start]);

    // left and right pointers to partition the array
    int left = start, right = end;
    while (left < pivotIndex && right > pivotIndex){
        while (arr[left] < pivot){
            left++;
        }
        while (arr[right] > pivot){
            right--;
        }
        if (left < pivotIndex && right > pivotIndex){
            swap(arr[left++], arr[right--]);
        }        
    }
    return pivotIndex;   
}
void quickSort(int arr[], int start, int end){
    if (start >= end) return; // base case
    // parition karenege in the array
    int pivot = partition(arr, start, end);
    // recursively sorting the left and right subarrays
    quickSort(arr, start, pivot - 1);
    quickSort(arr, pivot + 1, end);
}

int main(){
    int arr[7] = {5,8,4,3,6,9,1};
    int size = 7;
    quickSort(arr, 0 , size-1);
    cout << "Array after Sorting: " << endl;
    printArray(arr, size);
    return 0;
}
