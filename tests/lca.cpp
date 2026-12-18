#include "../Graphs/LCA/lca_binary_lifting.cpp"
int main(){ int n=7; adj.assign(n+1,{});
 auto e=[&](int u,int v){adj[u].push_back(v);adj[v].push_back(u);};
 e(1,2);e(1,3);e(2,4);e(2,5);e(3,6);e(6,7);
 pre_for_lca(1,n);
 assert(lca(4,5)==2); assert(lca(4,7)==1); assert(lca(6,7)==6); assert(lca(3,3)==3);
 printf("LCA ok\n"); }
