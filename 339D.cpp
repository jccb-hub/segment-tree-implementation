#include <bits/stdc++.h>

class SegmentTree {
    private:
        std::size_t n;
        int exp;
        std::vector<long long> tree;

        long long merge(long long leftVal, long long rightVal, bool isOr) const {
            if (isOr) return leftVal | rightVal;
            else return leftVal ^ rightVal;
        }
        void build(const std::vector<long long>& a, std::size_t v, std::size_t tl, std::size_t tr, bool isOr) {
            if (tl == tr) {
                tree[v] = a[tl];
                return;
            }
            std::size_t tm = (tl + tr) / 2;
            build(a, v * 2 + 1, tl, tm, !isOr);
            build(a, v * 2 + 2, tm + 1, tr, !isOr);
            tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2], isOr);
        }
        void update(std::size_t v, std::size_t tl, std::size_t tr, std::size_t pos, long long newVal, bool isOr) {
            if (tl == tr) {
                tree[v] = newVal;
                return;
            }
            std::size_t tm = (tl + tr) / 2;
            if (pos <= tm) update(v * 2 + 1, tl, tm, pos, newVal, !isOr);
            else update(v * 2 + 2, tm + 1, tr, pos, newVal, !isOr);
            tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2], isOr);
        }
    public:
        SegmentTree(const std::vector<long long>& a, int exponent) {
            n = a.size();
            exp = exponent;
            if (n == 0) return;
            tree.assign(4 * n, 0);
            build(a, 0, 0, n - 1, exp % 2 == 1);
        }

        long long query() const {
            return tree[0];
        }

        void setValue(std::size_t pos, long long newVal) {
            if (pos >= n) return;
            update(0, 0, n - 1, pos, newVal, exp % 2 == 1);
        }
};

void solve() {
    int n, m;
    std::cin >> n >> m;
    std::size_t sz = 1ULL << n;
    std::vector<long long> a(sz);
    for (std::size_t i = 0; i < sz; i++) std::cin >> a[i];
    SegmentTree st(a, n);
    while (m--) {
        std::size_t p;
        long long b;
        std::cin >> p >> b;
        st.setValue(p - 1, b);
        std::cout << st.query() << "\n";
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t = 1;
    //std::cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
