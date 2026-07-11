#include<iostream>
using namespace std;
int binarySearch(int array[], int size, int target){
    int start = 0, end = size - 1;
    int mid = start + (end - start)/2;
    while (start <= end){
        if (array[mid] == target){
            return mid;
        } 
        if (array[mid] < target) {
            start = mid + 1;
        } else {
            end = mid - 1;
        }
        mid = start + (end - start)/2;
    }
    return -1;
}
int main(){
    int numEven[6] = {2,4,8,1,53,0};
    int numOdd[5] = {1,2,4,5,8};
    int indexEven = binarySearch(numEven, 6, 53);
    int indexOdd = binarySearch(numOdd, 5, 5);
    cout << indexEven << " "  <<  indexOdd;
    return 0;
}