// Trie over lowercase letters: insert + count how many strings have a prefix
// Every node keeps `prefix` (strings passing through it) and `end` (strings
// ending there), so a prefix count is a single walk of the prefix.
// Complexity: O(|s|) per insert, O(|s|) per prefix query.
// Source: Notion note "Trie and Binary Trie"

#include <bits/stdc++.h>
using namespace std;

struct Trie{
    struct node{
        node* ch[26]; // pointer for 26 char all is 0 init
        int prefix , end;
        // end represent how many appers as end 
        node(){
            prefix = end = 0;
            memset(ch , 0 , sizeof ch);
        }
    };
    node* root = new node();
    // insert like linked list
    void insert(string &s){
        node * cur = root;
        // firs detect char go from char to char
        int cnt = 0;
        for(auto &c : s){
            cnt++;
            int idx = c - 'a';
            // if not created creat it
            if(cur->ch[idx] == 0){
                // creat node
                cur->ch[idx] = new node();
            }
            cur = cur->ch[idx];
            cur->prefix++; // number of appers
        }
        cur->end++;
    }
    // count number of apperance of string as prefix
    int count(string &s){
        node * cur = root;
        for(auto &c : s){
            int idx = c - 'a';
            if(cur->ch[idx] == 0){
                return -1;
            }
            cur = cur->ch[idx];
        }
        // nor cur is the last char
        return cur->prefix;
    }
};
