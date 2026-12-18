// Binary Trie: insert, delete, maximum xor with a given value
// Each node has two children plus a per-branch frequency counter, so a delete
// can free a branch as soon as its counter drops to zero.
// Max xor query walks the opposite bit whenever that branch exists.
// Complexity: O(32) per operation for 32-bit values.
// Source: Notion note "Trie and Binary Trie"

#include <bits/stdc++.h>
using namespace std;

struct binary_trie{
    struct Node{
        Node *ch[2];
        int freq[2];
        Node(){
            ch[0] = ch[1] = 0;
            freq[0] = freq[1] = 0;
        }
    };
    binary_trie(){
        insert(0);
    }
    Node * root =new Node();
    void insert(int x){
        Node *cur = root;
        for(int bit = 31; bit >= 0; bit--){
            int idx = (x>>bit)&1;
            if(cur->ch[idx] == 0){
                cur->ch[idx] = new Node();
            }
            cur->freq[idx]++;
            cur = cur->ch[idx];
        }
    }
    // delete recursive
    private : void del(int x , int cur_bit , Node * cur){
        if(cur_bit == -1){
            return;
        }  
        bool idx = (x>>cur_bit)&1;
        del(x , cur_bit - 1 , cur ->ch[idx]);
        cur->freq[idx]--;
        if(cur->freq[idx] == 0){
            delete cur->ch[idx];
            cur->ch[idx] = 0;
        }
    }
    public : void dele(int x){
        del(x , 31 , root);
    }
    private :int max_xor(int x , int cur_lvl , Node * cur){
        if(cur == 0 || cur_lvl < 0) return 0;
        bool need_1 = !((x>>cur_lvl)&1);
        int res = 0;
        if(need_1){
            if(cur->ch[1]){
                res |= (1<<cur_lvl);
                res |= max_xor(x , cur_lvl - 1 , cur->ch[1]);
            }
            else{
                res |= max_xor(x , cur_lvl - 1 , cur->ch[0]);
            }
        }
        else{
            if(cur->ch[0]){
                res |= (1<<cur_lvl);
                res |= max_xor(x , cur_lvl - 1 , cur->ch[0]);
            }
            else{
                res |= max_xor(x , cur_lvl - 1 , cur->ch[1]);
            }
        }
        return res;
    }
    public :int calc_xor(int x){
        return max_xor(x , 31 , root);
    }
};
