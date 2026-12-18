// Custom sort: comparator functions in C++
// A comparator answers "who comes first?". Return true when a must be placed
// before b, false otherwise. Rules that matter:
//   - always use < / >, never <= or >= (that breaks the strict weak ordering
//     std::sort requires and can crash or loop);
//   - handle the tie-breaker explicitly, otherwise equal elements end up in an
//     unspecified order;
//   - the comparator must be consistent (if a<b and b<c then a<c).
//
// NOTE: the code block in the Notion note was stored without spaces, so the
// snippets below are a cleaned reconstruction of the note's comparator example,
// not the note's literal bytes.
// Source: Notion note "Custom Sort"

#include <bits/stdc++.h>
using namespace std;

struct lemm {
    int weight;
    int speed;
};

// Multi-criteria: weight ascending, then speed ascending as the tie-breaker.
bool custome(const lemm &a, const lemm &b) {
    if (a.weight != b.weight) return a.weight < b.weight;
    return a.speed < b.speed;
}

// Same thing as a lambda, and the mixed direction variant:
// weight ascending, speed descending.
void examples() {
    vector<lemm> v;

    sort(v.begin(), v.end(), custome);

    sort(v.begin(), v.end(), [](const lemm &a, const lemm &b) {
        if (a.weight != b.weight) return a.weight < b.weight;
        return a.speed > b.speed;
    });
}
