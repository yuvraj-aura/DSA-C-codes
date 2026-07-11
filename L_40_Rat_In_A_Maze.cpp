#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
void printVectors(vector<vector<int>> maze){
    for (const auto& row : maze) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
}

bool isSafe(vector<vector<int>>& maze, int srcX, int srcY, int rows, vector<vector<int>> visited){
    if ( (srcX >= 0 && srcX < rows) && (srcY >= 0 && srcY < rows) && (maze[srcX][srcY] == 1) && (visited[srcX][srcY] == 0) )
        return true;
    else
        return false;
}

void RatIN_aMaze(vector<vector<int>>& maze, int rows, vector<string>& paths, int srcX, int srcY, vector<vector<int>> visited, string path){
    if (srcX == rows-1 && srcY == rows-1){
        paths.push_back(path);
        return;
    }
    visited[srcX][srcY] = 1;

    // Now moving Down, left, right, up
    // Down
    int newX = srcX + 1;
    int newY = srcY;
    if (isSafe(maze, newX, newY, rows, visited)){
        path.push_back('D');
        RatIN_aMaze(maze, rows, paths, newX, newY, visited, path);
        path.pop_back(); //while backtracking, remove the last character added
    }

    // Left
    newX = srcX;
    newY = srcY - 1;
    if (isSafe(maze, newX, newY, rows, visited)){
        path.push_back('L');
        RatIN_aMaze(maze, rows, paths, newX, newY, visited, path);
        path.pop_back(); //while backtracking, remove the last character added
    }

    // Right
    newX = srcX;
    newY = srcY + 1;
    if (isSafe(maze, newX, newY, rows, visited)){
        path.push_back('R');
        RatIN_aMaze(maze, rows, paths, newX, newY, visited, path);
        path.pop_back(); //while backtracking, remove the last character added
    }

    // Up
    newX = srcX - 1;
    newY = srcY;
    if (isSafe(maze, newX, newY, rows, visited)){
        path.push_back('U');
        RatIN_aMaze(maze, rows, paths, newX, newY, visited, path);
        path.pop_back(); //while backtracking, remove the last character added
    }

    // while backtracking, making place for another path
    visited[srcX][srcY] = 0;
}
vector<string> findPath(vector<vector<int>>& maze, int rows){
    vector<string> paths;
    if (maze[0][0] == 0 || maze[rows-1][rows-1] == 0)
        return paths;

    int srcX = 0, srcY = 0;
    vector<vector<int>> visited = maze;
    // Initializing visited array with 0
    for (int i = 0; i < rows; i++) {
        for(int j = 0; j< rows; j++) {
            visited[i][j] = 0;
        }
    }
    string path = "";
    RatIN_aMaze(maze, rows, paths, srcX, srcY, visited, path);
    sort(paths.begin(), paths.end());
    return paths;    
}

int main(){
    vector<vector<int>> maze;
    int rows, cols;
    cout << "Enter number of rows for a sqare maze: ";
    cin >> rows;
    cols = rows;
    maze.resize(rows, vector<int>(cols));  // ✅ Properly initialize 2D vector
    cout << "Enter " << rows*rows << " maze elements: ";
    for (int i = 0; i < rows; i++) {
        for(int j = 0; j< rows; j++) {
            cin >> maze[i][j];
        }
    }
    printVectors(maze);
    findPath(maze, rows);
    vector<string> paths = findPath(maze, rows);
    cout << "Paths are: " << endl;
    for (const auto& path: paths){
        cout << path << " ";
    }
    return 0;
}
