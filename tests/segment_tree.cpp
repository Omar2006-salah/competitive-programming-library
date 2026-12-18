#define main lib_main
#include "../Data_Structures/Segment_Tree/point_update_range_sum.cpp"
#undef main
#undef int
int main(){ std::vector<long long> a={1,2,3,4,5}; segment t(a,0);
 assert(t.get(0,4)==15); assert(t.get(1,3)==9); t.update(2,10); assert(t.get(0,4)==22); assert(t.get(2,2)==10);
 printf("segment tree ok\n"); }
