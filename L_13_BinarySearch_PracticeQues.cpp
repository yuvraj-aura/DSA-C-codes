#include <iostream>
using namespace std;
int firstOccurence(int array[], int size, int target){
    int start = 0, end = size - 1, index = -1;
    int mid = start + (end - start)/2;
    while(start <= end){
        if (array[mid] == target){
            index = mid;
            end = mid - 1;
        }
        else if (array[mid] > target){
            end = mid - 1;
        }else {
            start = mid + 1;
        }
        mid = start + (end - start)/2;
    }
    return index;
}
int lastOccurence(int array[], int size, int target){
    int start = 0, end = size - 1, index = -1;
    int mid = start + (end - start)/2;
    while(start <= end){
        if (array[mid] == target){
            index = mid;
            start = mid + 1;
        }
        if (array[mid] > target){
            end = mid - 1;
        }else {
            start = mid + 1;
        }
        mid = start + (end - start)/2;
    }
    return index;
}
int peakInMountain(int array[], int size){
    int start = 0, end = size - 1, index= -1;
    int mid = start + ((end - start)/2);
    while (start <= mid){
        if ( (array[mid] > array[mid+1]) && (array[mid] > array[mid-1]) ){
            index = mid;
            break;
        }
        if (array[mid] < array[mid+1]){
            start = mid+1;
        }else {
            end = mid;
        }
        mid = start + (end-start)/2;
    }
    return index;
}

int main(){
    int size, num[50] = {0};
    cout << "Enter the size of the array: ";
    cin >> size;
    cout << "Enter the elements of the array: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    // cout << "First occurrence of 3 is at index: " << firstOccurence(oddarr, 11 , 5) << endl;
    // cout << "Last occurrence of 3 is at index: " << lastOccurence(oddarr, 11 , 5) << endl;
    cout << "Peak Element in the mountain is at index: " << peakInMountain(num, size) << endl;
    return 0;
}
