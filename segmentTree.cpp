#include "segmentTree.h"

long long SegmentTree::merge(long long leftVal, long long rightVal) const {
    return leftVal + rightVal;
}

void SegmentTree::build(const std::vector<long long>& a, std::size_t v, std::size_t tl, std::size_t tr) {
    if (tl == tr) {
        tree[v] = a[tl];
        return;
    }
    std::size_t tm = (tl + tr) / 2;
    build(a, v * 2 + 1, tl, tm);
    build(a, v * 2 + 2, tm + 1, tr);
    tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2]);
}

long long SegmentTree::sum(std::size_t v, std::size_t tl, std::size_t tr, std::size_t l, std::size_t r) const {
    if (r < tl || tr < l) return 0;
    if (l <= tl && tr <= r) return tree[v];
    std::size_t tm = (tl + tr) / 2;
    return sum(v * 2 + 1, tl, tm, l, r) + sum(v * 2 + 2, tm + 1, tr, l, r);
}

void SegmentTree::update(std::size_t v, std::size_t tl, std::size_t tr, std::size_t pos, long long newVal) {
    if (tl == tr) {
        tree[v] = newVal;
        return;
    }
    std::size_t tm = (tl + tr) / 2;
    if (pos <= tm) update(v * 2 + 1, tl, tm, pos, newVal);
    else update(v * 2 + 2, tm + 1, tr, pos, newVal);
    tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2]);
}

SegmentTree::SegmentTree(const std::vector<long long>& a) {
    n = a.size();
    if (n == 0) return;
    tree.assign(4 * n, 0);
    build(a, 0, 0, n - 1);
}

long long SegmentTree::sumQuery(std::size_t l, std::size_t r) const {
    if (l > r) return 0;
    return sum(0, 0, n - 1, l, r);
}

void SegmentTree::setValue(std::size_t pos, long long newVal) {
    if (pos >= n) return;
    update(0, 0, n - 1, pos, newVal);
}
