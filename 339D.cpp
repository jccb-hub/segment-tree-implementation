#include <bits/stdc++.h>

class SegmentTree {
    private:
        int n;
        int exp;
        std::vector<int> tree;

        int merge(int leftVal, int rightVal, bool isOr) {
            if (isOr) return leftVal | rightVal;
            else return leftVal ^ rightVal;
        }
        void build(std::vector<int>& a, int v, int tl, int tr, bool isOr) {
            if (tl == tr) {
                tree[v] = a[tl];
                return;
            }
            int tm = (tl + tr) / 2;
            build(a, v * 2 + 1, tl, tm, !isOr);
            build(a, v * 2 + 2, tm + 1, tr, !isOr);
            tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2], isOr);
        }
        void update(int v, int tl, int tr, int pos, int newVal, bool isOr) {
            if (tl == tr) {
                tree[v] = newVal;
                return;
            }
            int tm = (tl + tr) / 2;
            if (pos <= tm) update(v * 2 + 1, tl, tm, pos, newVal, !isOr);
            else update(v * 2 + 2, tm + 1, tr, pos, newVal, !isOr);
            tree[v] = merge(tree[v * 2 + 1], tree[v * 2 + 2], isOr);
        }
    public:
        SegmentTree(std::vector<int> a, int exponent) {
            n = a.size();
            exp = exponent;
            if (n == 0) return;
            tree.assign(4 * n, 0);
            build(a, 0, 0, n - 1, exp % 2 == 1);
        }

        int query() {
            return tree[0];
        }

        void setValue(int pos, int newVal) {
            if (pos < 0 || pos >= n) return;
            update(0, 0, n - 1, pos, newVal, exp % 2 == 1);
        }
};

void solve() {
    int n, m;
    std::cin >> n >> m;
    int sz = (1 << n);
    std::vector<int> a(sz);
    for (int i = 0; i < sz; i++) std::cin >> a[i];
    SegmentTree st(a, n);
    while (m--) {
        int p, b;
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
