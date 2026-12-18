// Mo's algorithm with Hilbert-curve ordering (skeleton)
// Instead of sorting by (block of l, r), the queries are sorted by their
// position on a Hilbert curve over the (l, r) plane. Consecutive queries are
// then close in both coordinates, which cuts the pointer movement and is the
// usual speed-up over plain block ordering.
// add(i) and rmv(i) are empty on purpose: they are the per-problem part (a
// frequency array and a counter, a sum, whatever the query needs). Fill them
// and the Mo() loop is complete.
// Complexity: O((n + q) sqrt n) with a much smaller constant.
// Source: Notion note "Mo Algorithm"

#include <bits/stdc++.h>
using namespace std;

inline int64_t hilbertOrder(int x, int y, int pow = 21, int rotate = 0) {
	if (pow == 0) {
		return 0;
	}
	int hpow = 1 << (pow-1);
	int seg = (x < hpow) ? (
		(y < hpow) ? 0 : 3
	) : (
		(y < hpow) ? 1 : 2
	);
	seg = (seg + rotate) & 3;
	const int rotateDelta[4] = {3, 0, 0, 1};
	int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
	int nrot = (rotate + rotateDelta[seg]) & 3;
	int64_t subSquareSize = int64_t(1) << (2*pow - 2);
	int64_t ans = seg * subSquareSize;
	int64_t add = hilbertOrder(nx, ny, pow-1, nrot);
	ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
	return ans;
}
struct query{
    int l , r , idx , order;
    query(){

    }
    query(int le , int re , int ide){
        l=le;
        r=re;
        idx=ide;
        order = hilbertOrder(l,r);
    }
    bool operator <(const query &other)const{
        return order < other.order;
    };
};
void add(int i){

}
void rmv(int i){

}
void Mo(vector<query> &qss) {
    sort(qss.begin(), qss.end());

    int L = 0, R = -1;
    vector<int> ans(qss.size());

    for (int i = 0; i < (int)qss.size(); i++) {
        int l = qss[i].l;
        int r = qss[i].r;
        
        while (L > l) add(--L);
        while (R < r) add(++R);
        while (L < l) rmv(L++);
        while (R > r) rmv(R--);

        ans[qss[i].idx] = 0; // <- replace with your current answer
    }
    // output answers
    for (auto x : ans) {
        cout << x << "\n";
    }
}
