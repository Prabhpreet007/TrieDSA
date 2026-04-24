// You are building an autocomplete system for a search bar. You have a dictionary of words. 
// When the user types a prefix, you need to return the top k most frequent suggestions that start with that prefix. 
// If multiple words have the same frequency, return them in lexicographical order.

#include <bits/stdc++.h>
using namespace std;

class TrieNode
{
public:
    char ch;
    TrieNode *children[26];
    bool isTerminal;
    int freq;

    TrieNode(char ch)
    {
        this->ch = ch;
        for (int i = 0; i < 26; i++)
        {
            children[i] = nullptr;
        }
        isTerminal = false;
        freq = 0;
    }
};

void insertWord(TrieNode *root, string str)
{

    // cout<<str<<endl;

    if (str.size() == 0)
    {
        root->isTerminal = true;
        root->freq++;
        return;
    }

    char ch = str[0];
    int ind = ch - 'a';
    TrieNode *nextNode;
    if (root->children[ind] != nullptr)
    {
        nextNode = root->children[ind];
    }
    else
    {
        nextNode = new TrieNode(ch);
        root->children[ind] = nextNode;
    }
    insertWord(nextNode, str.substr(1));
    // next node bhejni next call me
}

bool searchWord(TrieNode *root, string word)
{
    if (word.length() == 0)
    {
        return root->isTerminal == true;
    }

    char ch = word[0];
    int ind = ch - 'a';

    TrieNode *nextNode;
    if (root->children[ind] != nullptr)
    {
        nextNode = root->children[ind];
    }
    else
    {
        return false;
    }

    return searchWord(nextNode, word.substr(1));
}

void findNextWords(TrieNode *root, string prefix, vector<pair<string, int>> &ans, string curr)
{
    if (root->isTerminal == true)
    {
        ans.push_back({prefix + curr, root->freq});
    }

    TrieNode *nextNode;
    for (char ch = 'a'; ch <= 'z'; ch++)
    {
        int ind = ch - 'a';
        if (root->children[ind] != nullptr)
        {
            curr += ch;
            nextNode = root->children[ind];
            findNextWords(nextNode, prefix, ans, curr);
            curr.pop_back();
        }
    }
}

vector<pair<string, int>> searchWordsWithPrefix(TrieNode *root, string prefix, string pre)
{

    if (prefix.length() == 0)
    {
        vector<pair<string, int>> v;
        // cout<<"hello 2"<<endl;
        findNextWords(root, pre, v, "");
        return v;
    }

    char ch = prefix[0];
    int ind = ch - 'a';

    TrieNode *nextNode;
    if (root->children[ind] != nullptr)
    {
        nextNode = root->children[ind];
        return searchWordsWithPrefix(nextNode, prefix.substr(1), pre);
    }
    else
    {
        return {};
    }
}

static bool comp(pair<string, int> a, pair<string, int> b)
{
    if (a.second == b.second)
    {
        return a.first < b.first;
    }
    else
    {
        return a.second > b.second;
    }
}

void findTopK(vector<pair<string, int>> &ans, int k)
{
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;

    for (auto i : ans)
    {
        pq.push({i.second, i.first});
        if (pq.size() > k)
        {
            pq.pop();
        }
    }

    vector<pair<int, string>> v;

    while (!pq.empty())
    {
        v.push_back(pq.top());
        pq.pop();
    }

    reverse(v.begin(), v.end());

    for (auto i : v)
    {
        cout << i.second << "  freq = " << i.first << endl;
    }
}

int main()
{

    TrieNode *root = new TrieNode('-');
    insertWord(root, "prabh");
    insertWord(root, "prabhuji");

    insertWord(root, "prabh");
    insertWord(root, "prabhuji");

    insertWord(root, "prabh");
    insertWord(root, "prabhuji");

    insertWord(root, "prabh");

    insertWord(root, "prabx");
    insertWord(root, "prabx");
    insertWord(root, "prabx");

    insertWord(root, "apple");
    insertWord(root, "app");

    if (searchWord(root, "application"))
    {
        cout << "Milgya word" << endl;
    }
    else
    {
        cout << "Not present" << endl;
    }

    vector<pair<string, int>> ans = searchWordsWithPrefix(root, "pr", "pr");
    int k = 2;
    findTopK(ans, k);

    return 0;
}