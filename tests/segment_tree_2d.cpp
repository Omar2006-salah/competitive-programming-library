#include "../Data_Structures/Segment_Tree_2D/point_add_range_sum_2d.cpp"
int main(){ vector<vector<int>> a={{1,2},{3,4}}; SegTree2D t(a);
 printf("full=%d (expect 10)\n", t.query(0,0,1,1));
 printf("one=%d (expect 3)\n", t.query(1,0,1,0));
 t.update(0,0,5); printf("after add 5 at (0,0): full=%d (expect 15)\n", t.query(0,0,1,1)); }
