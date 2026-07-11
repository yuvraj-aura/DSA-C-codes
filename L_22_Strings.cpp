#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;

int getlength(char name[]){
    int length = 0;
    while (name[length] != '\0'){
        length++;
    }   
    return length;
}
void reverseString(char word[], int length){
    int start = 0, end = length - 1;
    while (start < end) {
        swap(word[start++], word[end--]);
    }
}
char toLowerCase(char ch){
    if (ch >= 'A' && ch <='Z'){
        return ch + 32;
    } else{ return ch;}
}
bool checkPalindrome(char word[], int length){
    // int isPalindrome = 1;
    for (int i = 0; i < length/2; i++){
        if (toLowerCase(word[i]) != toLowerCase(word[length-i-1])) 
            return 0;
    }
    return 1;
}
void checkPhrasePalindrome(char word[], int length){
    char alphanumeric[100];
    int i = 0, j=0;
    //  Faltu character hatane ke lie
    while (word[i] != '\0'){
        if ( (toLowerCase( word[i] ) >= 'a' && toLowerCase( word[i] ) <= 'z') || ( word[i] >= '0' && word[i] <= '9')){
            alphanumeric[j++]= toLowerCase(word[i]);
        }
        i++;
    }
    alphanumeric[j] = '\0'; // Null character to terminate the string
    cout << alphanumeric;
    if (checkPalindrome(alphanumeric, j)){
        cout << "Palindrome";
    } else {cout << "not a palindrome";}    
}
// void reverseWordsinSentences(char sentence[]){
//     int i = 0;
//     char reversedSen[100];
//     while (sentence[i] != '\0'){
//         int j = 0;
//         char tempWord[100];
//         while (sentence[i] != ' ' && sentence[i] != '\0'){
//                 tempWord[j++] = sentence[i];
//                 i++;
//             }
//             tempWord[j] = '\0';
//             reverseString(tempWord, j);
//             // You can now use tempWord as the reversed word
//         tempWord[j] = '\0';
//         reversedSen[i] = tempWord;
//         // You can process tempWord here (e.g., reverse it or print it)
//         if (sentence[i] == ' ') {
//             i++;
//         }
// }
int maxCount(int countchar[], int size){
    int maxiIndex = 0;
    for (int i = 0; i < size; i++){
        if (countchar[i] > countchar[maxiIndex]){
            maxiIndex = i;
        }
    }
    return maxiIndex;
}
void printIntegerArray(int arr[], int size){
    for (int i = 0; i < size; i++){
        cout << arr[i] << ", ";
    }    
}
void maxOccurrence(char word[], int length){
    int arr[26] = {0};
    // Creating an arr to count the occ of each ch
    for (int i = 0; i < length; i++){
        char ch = word[i];
        int number = 0;
        if (ch >= 'a' && ch <= 'z'){
            number = ch - 'a';
        } else {
            number = ch - 'A';
        }
        arr[number]++;
    }
    int maxi = -1, ans = 0;
    for (int i = 0; i < 26; i++){
        if (arr[i] > maxi){
            ans = i;
            maxi  = arr[i];
        }
    }
    char finalAns = 'a' + ans;
    cout << "Most Occurrence is of word: " << finalAns;
}
void replaceSpaces(string &STR){
    int i = 0;
    string tempSTR = "";
    while (i < STR.length()){
        if (STR[i] == ' '){
            tempSTR += "@40";
        } else {
            tempSTR += STR[i];
        }
        i++;
    }
    cout << tempSTR;
}
void removeOccurrences(string word, string substr){
    int i = 0;
    while (word.length() != 0 && word.find(substr) < word.length()){
        word.erase(word.find(substr), substr.length());
    }
    cout << word;    
}

bool checkEquality(int a[26], int b[26]){
    for (int i = 0; i<26 ; i++){
        if (a[i] != b[i]){ return 0;}
    }
    return 1;
}
bool checkPermutation( string s1, string s2){
    int charCountArray[26] = {0}; // character count array for string s1
    for (int i = 0; i < s1.length(); i++){
        int index = s1[i]-'a';
        charCountArray[index]++;
    }
    // traversiing the second string in window of size s1.length() and then compare
    int i = 0;
    int windowSize = s1.length();
    int charCountArray2[26] = {0}; // character count array for string s2
    // running the first window
    while (i < windowSize && i < s2.length()){
        int index= s2[i] - 'a';
        charCountArray2[index]++;
        i++;
    }
    if (checkEquality(charCountArray, charCountArray2)){
        return 1; 
    }
    // Agli window process karo 
    while (i < s2.length()){
        char newChar = s2[i];
        int index = newChar - 'a';
        charCountArray2[index]++;
        // remove the count of the first character of the previous window 
        char oldChar = s2[i-windowSize];
        int oldIndex = oldChar - 'a';
        charCountArray2[oldIndex]++;
        i++;
        if (checkEquality(charCountArray, charCountArray2)){
            return 1;
        }
    }
    return 0;
}

int countCharacter(vector <char> &chars){
    int i = 0, n = chars.size();
    int ansIndex = 0; 
    while (i < n){
        int j = i+1;
        while (j<n  && chars[j] == chars[i]){
            j++;
        } 
// yaha tab aaoge 1) ya to vector pura traverse ho 
//chuka hoga 2) ya to diff char encounter ho gya hoga
        // old char ko store karlo
        chars[ansIndex++] = chars[i];
        int count = j-i;
        if (count > 1){
            string countStr = to_string(count);
            for (char ch: countStr){
                chars[ansIndex++] = ch;
            }
        }
        i = j;
    }
    return ansIndex; // returns the new size of the vector
}

void removeDuplates(string s1){
    int len = s1.length();
    int i = 0;
    while (i < len)
    {
        if (s1[i] == s1[i+1]) {
            s1.erase(s1.find(s1[i]), 2);
            i=0;
        } else{ i++;}
    }
    cout << s1;
}

int main(){
    string name, substr;
    vector <char> chars;
    char ch;
    cout << "Enter the sentence: ";
    // getline(cin, chars);
    while (cin.get(ch) && !isspace(ch)) {
        chars.push_back(ch); // Add the character to the vector
    }
    // cout << "Enter the substring to remove: ";
    // getline(cin, substr);
    countCharacter(chars);
    return 0;

    
}


