#include <iostream>
using namespace std;
int pivotElement(int array[], int size){
    int start = 0, end = size - 1;
    int mid = start + ((end - start)/2);
    while (start < end){
        if (array[mid] >= array[0]){
            start = mid + 1;
        } else {
            end = mid;
        }
        mid = start + ((end - start)/2);
    }
    return end;
}
int binarySearch(int array[], int start, int end, int target){
    int mid = start + (end - start)/2;
    while (start <= end){
        if (array[mid] == target){
            return mid;
        } 
        if (target > array[mid]){
            start = mid + 1;
        } else {
            end = mid - 1;
        }
        mid = start + (end - start)/2;
    }
    return -1;
}
int searchSortedRotatedArray(int array[], int size, int target){
    int pivot = pivotElement(array, size);
    if ((array[pivot] <= target) &&  target <= array[size - 1]){ // for searching in the right half
        return binarySearch(array, pivot, size - 1, target);
    } else {
        return binarySearch(array, 0, pivot - 1, target);
    }
}
long long int squareRoot(int n){
    int start = 0, end = n;
    long long int ans = -1;
    long long int mid = start + (end - start)/2;
    while (start <= end){
        if (mid*mid == n){
            return mid;
        } 
        if (mid*mid > n){
            end = mid - 1;
        } else {
            ans = mid;
            start = mid + 1;
        }
        mid = start + (end - start)/2;
    }
    return ans;
}
double morePrecision (int n, int precision, int tempSol){
    double factor = 1;
    double ans = tempSol;
    for (int i = 0; i < precision; i++){
        factor = factor / 10;
        for (double j = ans; j*j < n; j+=factor){
            ans = j;
        }   
    }
    return ans;
}
int main(){
    int size, num[50] = {0};
    cout << "Enter the number: ";
    cin >> size;
    cout << "Enter the elements of the array: ";
    for (int i = 0; i < size; i++){
        cin >> num[i];
    }
    // cout << "Pivot Element in the array is at index: " << pivotElement(num, size) << endl;
    cout << "Target Element in the array is at index: " << searchSortedRotatedArray(num, size, 3) << endl;
    // int tempSol = squareRoot(size);
    // cout << "More Precisely Square Root is: " << morePrecision(size, 3, tempSol) << endl;
    return 0;
}
