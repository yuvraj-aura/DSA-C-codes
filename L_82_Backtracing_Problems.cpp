bool isSafe(int newx, int newy, vector<vector<bool>>& visited, vector<vector<int>>& arr){
    if ((newx >= 0 && newx < size) && (newy >= 0 && newy < size) && (visited[newx][newy] != 1) && (arr[newx][newy] == 1)){
        return true;
    }
    else    
        return false;
}
void solve(int x, int y, vector<vector<int> >&arr, int size, vector<string>& ans, vector<vector<bool> >& visited, string path){
    // base case
    if (x == size-1 && y == size-1){
        ans.push_back(path);
        return;
    }

    // Movements
    visited[x][y] = 1;
    // Down
    if (isSafe(x+1, y, visited, arr, n)){        
        solve(x+1, y, arr, size, ans, visited, path + 'D');
    }

    // left
    if (isSafe(x, y-1, visited, arr, n)){
        solve(x, y-1, arr, size, ans, visited, path + 'L');
    }

    // right
    if (isSafe(x, y+1, visited, arr, n)){
        solve(x, y+1, arr, size, ans, visited, path + 'R');
    }

    // up
    if (isSafe(x-1, y, visited, arr, n)){
        solve(x-1, y, arr, size, ans, visited, path + 'U');
    }
    visited[x][y] = 0;
}
vector<string> searchMaze(vector<vector<int> >& arr, int size){
    vector<string> ans;
    vector<vector<bool> > visited(n, vector<bool> (n, 0));
    string path = "";
    if (arr[0][0] == 0)
        return ans;
    
    solve(0, 0, arr, size, ans, visited, path);
    return ans;
}
 

// L-83
void addSolution(vector<vector<int>>& ans, vector<vector<int>>& board, int size){
    vector<int> temp;
    for (int i = 0; i < size; i++){
        for (int j = 0; j < size; j++){
            temp.push_back(board[i][j]);
        }
    }
    ans.push_back(temp);
}
bool isSafe(int row, int col, vector<vector<int>>& board, int size){
    int x = row; 
    int y = col;
    // check for same row
    while (y >= 0){
        if (board[x][y] == 1)
            return false;
        y--;
    }

    x = row;
    y = col;
    // check for upper left diagonal
    while (x >= 0 && y>= 0){
        if (board[x][y] == 1)
            return false;
        y--;
        x--;
    }

    x = row;
    y = col;
    // check for bottom left diagonal
    while (x < size && y>= 0){
        if (board[x][y] == 1)
            return false;
        y--;
        x++;
    }
    return true;
}
void solve(int col, vector<vector<int> >& ans, vector<vector<int>>& board, int size){
    // base case
    if (col == size){
        addSolution( ans, board, size);
        return;
    }

    // solve 1 case and rest recursion will handle
    for (int row = 0; row < size; row++){
        if (isSafe(row, col, board, size)){
            // if placing queen is safe
            board[row][col] = 1;
            solve(col+1, ans, board, size);
            // backtrack me remove queen 
            board[row][col] = 0;
        }
    }
}
vector<vector<int>> nQueens(int size){
    vector<vector<int>> board(size, vector<int>(size,0));
    vector<vector<int>> ans;
    solve(0, ans, board, size);
    return ans;
}


void addSolution(vector<vector<int>> &ans, vector<vector<int>> &board, int size) {
    vector<int> temp;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            temp.push_back(board[i][j]);
        }
    }
    ans.push_back(temp);
}
void solve(int col, vector<vector<int>> &board, vector<vector<int>> &ans, unordered_map<int, bool> &rowCheck, unordered_map<int, bool> &upperDiag, unordered_map<int, bool> &lowerDiag, int size) {
    // base case
    if (col == size) {
        addSolution(ans, board, size);
        return;
    }

    for (int row = 0; row < size; row++) {
        if (rowCheck[row] == false &&
            upperDiag[size - 1 + col - row] == false &&
            lowerDiag[row + col] == false) {

            // place queen
            board[row][col] = 1;
            rowCheck[row] = true;
            upperDiag[size - 1 + col - row] = true;
            lowerDiag[row + col] = true;

            solve(col + 1, board, ans, rowCheck, upperDiag, lowerDiag, size);

            // backtrack
            board[row][col] = 0;
            rowCheck[row] = false;
            upperDiag[size - 1 + col - row] = false;
            lowerDiag[row + col] = false;
        }
    }
}
vector<vector<int>> nQueens(int size) {
    vector<vector<int>> board(size, vector<int>(size, 0));
    vector<vector<int>> ans;
    unordered_map<int, bool> rowCheck;
    unordered_map<int, bool> upperDiag;
    unordered_map<int, bool> lowerDiag;
    solve(0, board, ans, rowCheck, upperDiag, lowerDiag, size);
    return ans;
}


// L-84
bool isSafe(int row, int col, vector<vector<int>>& board, int value){
    for (int i = 0; i < board.size(); i++){
        // row check
        if (board[row][i] == value)
            return false;
        
        // col check
        if (board[i][col] == value)
            return false;

        // 3*3 matrix check
        if (board[3*(row/3) + i/3][3*(col/3) + i%3] == value)
            return false;
    }
    return true;
}
bool solve(vector<vector<int>>& board){
    int size = board[0].size();

    for (int row = 0; row < size; row++){
        for (int col = 0; col < size; col++){
            // cell empty
            if (board[row][col] == 0){
                for (int val = 1; val <= 9; val++){
                    if (isSafe(row, col, board, val)){
                        board[row][col] = val;
                        // recursive call
                        bool aageSolutionPossible = solve(board);
                        if (aageSolutionPossible)
                            true;
                        else{
                            // backtrack
                            board[row][col] = 0;
                        }
                    }
                }
                
            }
            return false;
        }
    }
    return true;
}
void solveSudoku(vector<vector<int>>& sudoku){
    solve(sudoku);
}