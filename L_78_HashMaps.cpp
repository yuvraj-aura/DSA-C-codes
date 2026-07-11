#include<unordered_map>
#include<map>

int maxFreq(vector<int>& arr){
    unordered_map<int, int> count;
    int maxFreq = 0, maxAns = 0;

    for (int i = 0; i < arr.size(); i++){
        count[arr[i]]++;
        maxFreq = max(maxFreq, count[arr[i]]);
    }
    for (int i = 0; i < arr.size(); i++){
        if (maxFreq == count[arr[i]]){
            maxAns = arr[i];
            break;
        }
    }
    return maxAns;
}