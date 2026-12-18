#define main lib_main
#include "../Data_Structures/Lazy_Segment_Tree/range_assign_range_sum.cpp"
#undef main
int main(){ vector<int> a={1,2,3,4,5};
 segment t(a, [](const node&x,const node&y){ return node(x.value+y.value); }, 0);
 assert(t.query(0,4)==15); t.update(1,3,7); assert(t.query(0,4)==1+7+7+7+5); assert(t.query(2,2)==7);
 printf("lazy segtree ok\n"); }
