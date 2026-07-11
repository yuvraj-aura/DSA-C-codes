#include <iostream>
#include<vector>
using namespace std;
void printVectors(const vector<vector<int>>& sets){
    cout << "Power set (" << sets.size() << " subsets):\n";
    for (const auto& subset : sets) {
        cout << "{";      // ① opening brace
        for (size_t i = 0; i < subset.size(); ++i) {
            cout << subset[i];    // ② print element
            if (i + 1 != subset.size()) cout << ", ";   // ③ comma‑separator
        }
        cout << "}\n";    // ④ closing brace + newline
    }
    cout << endl;
}

void returnsubSets(vector <int> arr, vector <int> output, int index, vector<vector<int>> &answer){
    if (index >= arr.size()){
        answer.push_back(output);
        return;
    }    
    // excluding the current index element
    returnsubSets(arr, output, index + 1, answer);
    // including the current index element
    output.push_back(arr[index]);
    returnsubSets(arr, output, index + 1, answer);
}
void subSequences(string str, string outputString, int index, vector<string> &ans){
    if (index >= str.length()){
        if (outputString.length() > 0){
            ans.push_back(outputString);
        }
        return;
    }
    // exluding the current index character
    subSequences(str, outputString, index + 1, ans);
    // exluding the current index character
    outputString.push_back(str[index]);
    subSequences(str, outputString, index + 1, ans);
}

void phoneKeypad(string digitStr, string outputString, int index, vector<string>& ans, string mapping[]){
    if (index >= digitStr.length()){
        ans.push_back(outputString);
        return;
    }
    if (digitStr.length() == 0){
        return ans.push_back("");
    }
    int digit = digitStr[index] - '0';
    string letters = mapping[digit];
    for (int i = 0; i < letters.length(); i++){
        outputString.push_back(letters[i]);
        phoneKeypad(digitStr, outputString, index + 1, ans, mapping);
        outputString.pop_back(); // backtrack to remove the last character added
    }
    
}

void permutationOFArrays(vector<int> arr, int index, vector<vector<int>>& answer){
    if (index >= arr.size()){
        answer.push_back(arr);
        return;
    }
    for (int i = index; i < arr.size(); i++){
        swap(arr[index], arr[i]);
        permutationOFArrays(arr, index+1, answer);
        swap(arr[index], arr[i]); // backtrack to restore orig order
    }
}


int main(){
    vector <int> arr; 
    vector <int> output; 
    vector<vector<int> > answer;

    // for subsequences of string
    vector<string> ans;
    string outputString, digitsStr;
    int size;    
    cout << "Enter the size: ";
    cin >> size;
    string mapping[10] = {"", "" , "abc", "def", "ghi" ,"jkl" ,"mno" , "pqrs" ,"tuv" ,"wxyz"};
    cout << "Enter " << size<< " elements for the vector: ";
    for (int i = 0; i < size; i++){
        int value;
        cin >> value;
        arr.push_back(value);
    }
    
    // returnsubSets(arr, output, 0, answer);
    // subSequences(str, outputString, 0, ans);
    // phoneKeypad(digitsStr, outputString, 0, ans, mapping);
    permutationOFArrays(arr, 0, answer);
    printVectors(answer);
    // for (auto s: ans){
    //     cout << s << endl;
    // }

    return 0;
}
