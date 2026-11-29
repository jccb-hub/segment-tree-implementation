#include "segmentTree.h"

int SegmentTree::merge(int leftVal, int rightVal) {
    return leftVal + rightVal;
}

void SegmentTree::build(std::vector<int>& a, int v, int tl, int tr) {
    if (tl == tr) {
        tree[v] = a[tl];
        return;
    }
    int tm = (tl + tr) / 2;
    build(a, v * 2 + 1, tl, tm);
    build(a, v * 2 + 2, tm + 1, tr);
    tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2]);
}

int SegmentTree::sum(int v, int tl, int tr, int l, int r) const {
    if (r < tl || tr < l) return 0;
    if (l <= tl && tr <= r) return tree[v];
    int tm = (tl + tr) / 2;
    return sum(v * 2 + 1, tl, tm, l, r) + sum(v * 2 + 2, tm + 1, tr, l, r);
}

void SegmentTree::update(int v, int tl, int tr, int pos, int newVal) {
    if (tl == tr) {
        tree[v] = newVal;
        return;
    }
    int tm = (tl + tr) / 2;
    if (pos <= tm) update(v * 2 + 1, tl, tm, pos, newVal);
    else update(v * 2 + 2, tm + 1, tr, pos, newVal);
    tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2]);
}

SegmentTree::SegmentTree(std::vector<int> a) {
    n = a.size();
    if (n == 0) return;
    tree.assign(4 * n, 0);
    build(a, 0, 0, n - 1);
}

int SegmentTree::sumQuery(int l, int r) const {
    if (l > r) return 0;
    return sum(0, 0, n - 1, l, r);
}

void SegmentTree::setValue(int pos, int newVal) {
    if (pos < 0 || pos >= n) return;
    update(0, 0, n - 1, pos, newVal);
}
