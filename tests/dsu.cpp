#include "../Data_Structures/DSU/dsu_union_by_size_path_compression.cpp"
int main(){ DSU d(6); d.union_set(1,2); d.union_set(3,4); d.union_set(2,3);
 assert(d.same_group(1,4)); assert(!d.same_group(1,5)); d.union_set(5,6);
 assert(d.same_group(5,6)); assert(!d.same_group(4,6)); printf("DSU ok\n"); }
