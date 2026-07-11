#include <iostream>
#include<algorithm>
using namespace std;
int largestSumRows(int arr[], int size){
    int maxi = INT32_MIN;
    for (int i = 0; i < size; i++){
        if (arr[i] > maxi){
            maxi = i;
        }
    }
    return maxi;
}
void getSumOfRows(int arr[][3], int row, int col){
    int SumArr[3] = {0};
    for (int i = 0; i < row; i++){
        int sum = 0;
        for (int j = 0; j < col; j++){
            sum += arr[i][j];
        }
        SumArr[i] = sum;
    }
    int maxi = largestSumRows(SumArr, row);
    cout << "Largest Row: " << maxi +1 << endl;;
}
void getSumOfColumns(int arr[][3], int row, int col){
    for (int i = 0; i < row; i++){
        int sum = 0;
        for (int j = 0; j < col; j++){
            sum += arr[j][i];
        }
        cout << "Sum of column " << i+1 << ": " << sum << endl;
    }
}
void actualPrinting2Darray(int arr[][3], int row, int col){
    for (int i = 0; i < row; i++)    {
        for (int j = 0; j < col; j++){
            cout << arr[i][j] << " ";
        }
        cout << endl;
    }
}
void print2DArrayINWave(int arr[][3], int rows, int cols){
    for (int j = 0; j<cols; j++){             // TC: O(rows*cols)
        if (j % 2 == 0) {
            // Even column -> Top to Bottom
            for (int i = 0; i < rows; i++) {
                cout << arr[i][j] << " ";
            }
        } else {
            // Odd column -> Bottom to Top
            for (int i = rows - 1; i >= 0; i--) {
                cout << arr[i][j] << " ";
            }
        }
    }
}    
void print2DArrayINSpiral(int arr[][3], int row, int col){
    int startingRow = 0, startingCol = 0, total = row*col;
    int endingRow = row-1, endingCol = col-1;     // TC: O(rows*cols)
    while (startingRow <= endingRow && startingCol <= endingCol)
{
        // printing starting row
        for (int index = startingCol; /*count < total &&*/  index <= endingCol; index++){
            cout << arr[startingRow][index] << " ";
        }
        startingRow++; 

        // printing the ending column
        for (int index = startingRow; /*count < total &&*/  index <= endingRow ; index++){
            cout << arr[index][endingCol] << " ";
        }
        endingCol--;

        // printing the ending row
        if (startingRow <= endingRow) {
            for (int index = endingCol; index >= startingCol; index--){
                cout << arr[endingRow][index] << " ";
            }
            endingRow--;
        }
        // printing the starting column
        if (startingCol <= endingCol) {
            for (int index = endingRow; index >= startingRow; index--){
                cout << arr[index][startingCol] << " ";
            }
            startingCol++;
        } 
    }
}
void reverseArray(int a[], int size){
    for (int i = 0; i < size/2; i++){
        swap(a[i], a[size-1-i]);
    }
}
void rotatingArrayClockwise(int a[][3], int row, int col){
    for (int i = 0; i < row; i++){
        for (int j = i+1; j < col; j++){
            swap(a[j][i], a[i][j]);
        }
    }
    for (int i = 0; i < row; i++){
        reverseArray(a[i], col);
    }
    actualPrinting2Darray(a, row, col);
}
void searchIn2DArray(int arr[][3], int row, int col, int target){
    int start = 0, end = row*col-1;
    int mid = start + (end-start)/2;
    while (start <= end){
        int element = arr[mid/col][mid%col];
        if (element == target){
            cout << "Element found at index" << endl;
        }
        if (element < target){
            start = mid + 1;
        } else {
            end = mid-1;
        }
        mid = start + (end-start)/2;
    }
}
int searchMatrix(int a[][3], int row, int col, int target){
    int rowIndex = 0, colIndex = col-1;
    while (rowIndex < row && colIndex >= 0){
        int element = a[rowIndex][colIndex];
        if (element == target){
            return 1;
        }
        if(element < target){
            rowIndex++;
        } else {
            colIndex--;
        }
    }
    return 0;
}
int main(){
    int row, col;
    cout << "Enter the number of rows and columns: ";
    cin >> row >> col;
    int arr[3][3];
    cout << "Enter " << row*col << " elements of 2D array: ";
    for (int i = 0; i < row; i++){
        for (int j = 0; j < col; j++){
            cin >> arr[i][j];
        }
    }
    print2DArrayINSpiral(arr, row, col);
    return 0;
}
