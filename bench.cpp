#include <iostream>
#include <ratio>
#include <vector>
#include <chrono>
#include <cstdlib>
#include "segmentTree.h"

void updatePrefixSum(std::vector<int>& a, std::vector<int>& pref, int pos, int newValue) {
    a[pos] = newValue;
    pref[0] = 0;
    for (int k = 1; k <= a.size(); k++) {
        pref[k] = pref[k - 1] + a[k - 1];
    }
}

int queryPrefixSum(const std::vector<int>& pref, int l, int r) {
    return pref[r + 1] - pref[l];
}

auto prefixSumTime(int n, int ops) {
    std::vector<int> a(n, 0);
    std::vector<int> pref(n + 1, 0);
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < ops; i++) {
        if (i % 2 == 0) {
            int pos = rand() % n;
            int newValue = (i % 100) + 1;
            updatePrefixSum(a, pref, pos, newValue);
        } else {
            int l = rand() % n;
            int r = rand() % n;
            int imaginaryQuery = queryPrefixSum(pref, l, r);
        }
    }
    auto end = std::chrono::steady_clock::now();
    return end - start;
}

auto segmentTreeTime(int n, int ops) {
    std::vector<int> a(n, 0);
    SegmentTree st(a);
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < ops; i++) {
        if (i % 2 == 0) {
            int pos = rand() % n;
            int newValue = (i % 100) + 1;
            st.setValue(pos, newValue);
        } else {
            int l = rand() % n;
            int r = rand() % n;
            int imaginaryQuery = st.sumQuery(l, r);
        }
    }
    auto end = std::chrono::steady_clock::now();
    return end - start;
}

int main() {
    int ops = 20000;
    std::vector<int> sizes = {1000, 5000, 20000, 100000};

    std::cout << "n\tPrefix Sum (ms)\tSegment Tree (ms)\n";
    for (int n : sizes) {
        srand(2026);
        double timePrefixSum = std::chrono::duration<double, std::milli>(prefixSumTime(n, ops)).count();

        srand(2026);
        double timeSegmentTree = std::chrono::duration<double, std::milli>(segmentTreeTime(n, ops)).count();

        std::cout << n << "\t" << timePrefixSum << "\t\t" << timeSegmentTree << "\n";
    }

    return 0;
}
