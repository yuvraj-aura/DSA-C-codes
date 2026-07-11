class TrieNode{
    public: 
        char data;
        TrieNode* children[26];
        bool isTerminal;
        
        TrieNode(char ch){
            data = ch;
            for (int i = 0; i < 26; i++){
                children[i] = NULL;
            }
            isTerminal = false;
        }
};

class Trie{
    public:
        TrieNode* root;
        Trie(){
            root = new TrieNode('\0');
        }

        void insertUtil(TrieNode* root, string word){
            // base case
            if (word.length() == 0){
                root->isTerminal = true;
                return;
            }

            // assume char in CAPS
            int index = word[0] - 'a';
            TrieNode* child;

            // present
            if (root->children[index] != NULL){
                child = root->children[index];
            }
            else{ // absent
                child = new TrieNode(word[0]);
                root->children[index] = child;
            }

            insertUtil(child, word.substr(1));
        }
        void insertWord(string word){
            insertUtil(root, word);
        }

        bool searchUtil(TrieNode* root, string word){
            // base case
            if (word.length() == 0) {
                return root->isTerminal;
            }
            int index = word[0]-'A';
            TrieNode* child;
            
            // present
            if (root->children[index] != NULL){
                child = root->children[index];
            }
            else{ // absent
                return false;
            }
            return searchUtil(child, word.substr(1));
        }
        bool searchWord(string word){
            return searchUtil(root, word);
        }

        bool isEmpty(TrieNode* node) {
            for (int i = 0; i < 26; i++) {
                if (node->children[i] != NULL)
                    return false;
            }
            return true;
        }

        bool deleteUtil(TrieNode* root, string word, int depth) {
            // Base case
            if (depth == word.length()) {
                // Word does not exist
                if (!root->isTerminal)
                    return false;

                // Unmark terminal
                root->isTerminal = false;

                // If no children, this node can be deleted
                return isEmpty(root);
            }

            int index = word[depth] - 'A';
            TrieNode* child = root->children[index];

            // Word not found
            if (child == NULL)
                return false;

            bool shouldDeleteChild = deleteUtil(child, word, depth + 1);

            // If child can be deleted
            if (shouldDeleteChild) {
                delete child;
                root->children[index] = NULL;

                // Check if current node can be deleted
                return (!root->isTerminal && isEmpty(root));
            }
            return false;
        }
        void deleteWord(string word) {
            deleteUtil(root, word, 0);
        }

        bool prefixUtil(TrieNode* root, string word){
            // base case
            if (word.length() == 0) {
                return true;
            }
            int index = word[0]-'A';
            TrieNode* child;
            
            // present
            if (root->children[index] != NULL){
                child = root->children[index];
            }
            else{ // absent
                return false;
            }
            return prefixUtil(child, word.substr(1));
        }
        bool searchwordPrefix (string prefix){
            return prefixUtil(root, prefix);
        }

        // L-80
        void lcp(string s, string& ans){
            for (int i = 0; i < s.length(); i++){
                char ch = s[i];
                if (root -> childCount == 1){
                    ans.push_back(ch);
                    // age bad jao
                    int index = ch-'a';
                    root = root->children[index];
                }
                else{
                    break;
                }
                
                if (root -> isTerminal)
                    break;
            } //  also we have to increase childcount 
        } // in insertUtil fn

        // L-81 
        void printSuggestions(TrieNode* cur, vector<string>& temp, string prefix){
            if (cur -> isTerminal){
                temp->push_back(prefix);
            }

            for (char ch = 'a'; ch <= 'z'; ch++){
                TrieNode* next = cur->children[ch-'a'];

                if (next != NULL){
                    prefix.push_back(ch);
                    printSuggestions(next, temp, prefix);
                    prefix.pop_back();

                }
            }            
        }
        vector<vector<string> > getSuggestions(string s){
            TrieNode* prev = root;
            vector<vector<string> > output;
            string prefix = "";

            for (int i = 0; i < s.length(); i++){
                char lastCh = s[i];
                prefix.push_back(lastCh);

                // check for last char
                TrieNode* cur = prev->children[lastCh - 'a'];

                // not found
                if (cur == NULL)
                    break;

                // if found
                vector<string> temp;
                printSuggestions(cur, temp, prefix);
                output.push_back(temp);
                temp.clear();
                prev = cur;
            }
            return output;
        }
    };

// L-80
string LongestCommonPrefix(vector<string>& arr, int size){
    string ans = "";
    // traversing all char of first string
    for (int i = 0; i < arr[0].length(); i++){
        char ch = arr[0][i];
        bool ismatched = true;

        // for comparing ch with rest of strings
        for (int j = 1; j < size; j++){
            // ch not matched
            if (arr[j].size() < i || ch != arr[j][i]){
                ismatched = false;
                break;
            }
        }
        if (ismatched == false)
            break;
        else
            ans.push_back(ch);        
    }
    return ans;
}
string longCommPrefix(vector<string>& arr, int size){
    Trie* t = new Trie('\0');
    
    // insert all words into trie
    for (int i = 0; i < size; i++){
        t->insertWord(arr[i]);
    }
    
    string first = arr[0];
    string ans = "";
    t->lcp(first, ans);
    return ans;
}

// L-81: Phone directory
// inserting using trie class
vector<vector<string>> phoneDirectory(vector<string>& contactList, string7 queryStr){
    // creation of Trie
    Trie* t = new Trie();

    // inserting all contacts in trie
    for (int i = 0; i < contactList.size(); i++){
        string s = contactList[i];
        t->insertWord(s);
    }
    
    // return suggestions
    return t->getSuggestions(queryStr);
}


int main(){
    Trie* t = new Trie();
    t->insertWord("ABCD");
    t->insertWord("ARM");
    t->insertWord("DO");
    t->insertWord("TIME");
    cout << "Present or not: " << t->searchWord("TIM") << endl;

    vector<string> arr = {"cod", "coding", "codingninja", "code", "coly"};
    cout << "Final ans: " << LongestCommonPrefix(arr, 4) << endl;

    vector<vector<string> > ans = phoneDirectory(arr, "coding");
}