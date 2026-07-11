#include <iostream>
#include<algorithm>
using namespace std;
bool isPossible(int arr[], int size, int studno, int mid){
    int studentCount = 1;
    int pageSum = 0;
    for (int i = 0; i < size; i++){
        if (pageSum + arr[i] <= mid){
            pageSum += arr[i];
        } else {
            studentCount++; 
            if (studentCount > studno || arr[i] > mid){
                return 0;
            }
            pageSum = arr[i];
        }
    }
    return 1;
}
int allocateBooks(int arr[], int size, int studno){
    int s = 0;
    int sum = 0;
    for (int i = 0; i < size; i++){
        sum += arr[i];
    }
    int e = sum;
    int ans = -1;
    int mid = s + (e-s)/2;
    while (s <= e){
        if (isPossible(arr, size, studno, mid)){
            ans = mid;
            e = mid - 1;
        } else {
            s = mid + 1;
        }
        mid = s + (e-s)/2;
    }
    return ans;
}
int paintersPartition (int stalls[], int size, int painterNum){
    int start = 0, sum = 0, ans = -1;
    for (int i = 0; i < size; i++){
        sum += stalls[i];
    }
    int end = sum;
    int mid = start + (end - start)/2;
    while (start <= end){
        if (isPossible(stalls, size, painterNum, mid)){
            ans = mid;
            end = mid - 1;
        } else {
            start = mid + 1;
        }
        mid = start + (end - start)/2;
    }
    return ans;    
}
int isPossibleforCows(int stalls[], int size, int cows, int mid){
    int cowsCount = 1;
    int lastCowsPos = stalls[0];
    for (int i = 0; i < size; i++){
        if (stalls[i] - lastCowsPos >= mid){
            cowsCount++;
            if (cowsCount == cows){
                return 1;
            }
            lastCowsPos = stalls[i];
        }
    }
    return 0;    
}
int aggressiveCows(int stalls[], int size, int cows){
    sort(stalls, stalls+size);
    int start = 0, end = max(stalls,stalls+size) - min(stalls, stalls+size);
    int ans = -1;
    int mid = start + (end - start)/2;
    while (start <= end){
        if (isPossibleforCows(stalls, size, cows, mid)){
            ans = mid;
            start = mid + 1;
        } else {
            end = mid - 1;
        } 
        mid = start + (end - start)/2;
    }
    return ans;
}
int main(){
    int books[50], size, studNum;
    cout << "Enter the size of the stalls: ";
    cin >> size;
    cout << "Enter " << size << " element for stalls: ";
    for (int i = 0; i < size; i++){
        cin >> books[i];
    }
    cout << "Enter the number of Painters: ";
    cin >> studNum;
    // cout << allocateBooks(books, size, studNum);
    cout << paintersPartition(books, size, studNum) << endl;
    cout << aggressiveCows(books, size, studNum);
    return 0;
}
