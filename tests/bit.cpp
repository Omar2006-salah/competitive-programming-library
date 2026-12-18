#include "../Data_Structures/Fenwick_Tree/bit_full_template.cpp"
int main(){ BIT b(10); for(int i=1;i<=10;i++) b.add(i,i);
 assert(b.get(10)==55); assert(b.get(3,5)==12); assert(b.get_idx(4)==4);
 assert(b.lower_bound(15)==5); b.set(4,100); assert(b.get_idx(4)==100);
 assert(b.get(10)==151); printf("BIT ok\n"); }
