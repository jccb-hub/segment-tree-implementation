#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <ratio>
#include <utility>
#include <vector>
#include "segmentTree.h"

void updatePrefixSum(std::vector<long long>& a, std::vector<long long>& pref, std::size_t pos, long long newValue) {
    a[pos] = newValue;
    pref[0] = 0;
    for (std::size_t k = 1; k <= a.size(); k++) {
        pref[k] = pref[k - 1] + a[k - 1];
    }
}

long long queryPrefixSum(const std::vector<long long>& pref, std::size_t l, std::size_t r) {
    return pref[r + 1] - pref[l];
}

auto prefixSumTime(std::size_t n, int ops) {
    std::vector<long long> a(n, 0);
    std::vector<long long> pref(n + 1, 0);
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < ops; i++) {
        if (i % 2 == 0) {
            std::size_t pos = static_cast<std::size_t>(std::rand()) % n;
            long long newValue = (i % 100) + 1;
            updatePrefixSum(a, pref, pos, newValue);
        } else {
            std::size_t l = static_cast<std::size_t>(std::rand()) % n;
            std::size_t r = static_cast<std::size_t>(std::rand()) % n;
            if (l > r) {
                std::swap(l, r);
            }
            long long imaginaryQuery = queryPrefixSum(pref, l, r);
        }
    }
    auto end = std::chrono::steady_clock::now();
    return end - start;
}

auto segmentTreeTime(std::size_t n, int ops) {
    std::vector<long long> a(n, 0);
    SegmentTree st(a);
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < ops; i++) {
        if (i % 2 == 0) {
            std::size_t pos = static_cast<std::size_t>(std::rand()) % n;
            long long newValue = (i % 100) + 1;
            st.setValue(pos, newValue);
        } else {
            std::size_t l = static_cast<std::size_t>(std::rand()) % n;
            std::size_t r = static_cast<std::size_t>(std::rand()) % n;
            if (l > r) {
                std::swap(l, r);
            }
            long long imaginaryQuery = st.sumQuery(l, r);
        }
    }
    auto end = std::chrono::steady_clock::now();
    return end - start;
}

int main() {
    int ops = 20000;
    std::vector<std::size_t> sizes = {1000, 5000, 20000, 100000};

    std::cout << "n\tPrefix Sum (ms)\tSegment Tree (ms)\n";
    for (std::size_t n : sizes) {
        std::srand(2026);
        double timePrefixSum = std::chrono::duration<double, std::milli>(prefixSumTime(n, ops)).count();

        std::srand(2026);
        double timeSegmentTree = std::chrono::duration<double, std::milli>(segmentTreeTime(n, ops)).count();

        std::cout << n << "\t" << timePrefixSum << "\t\t" << timeSegmentTree << "\n";
    }

    return 0;
}
