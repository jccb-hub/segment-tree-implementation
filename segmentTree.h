#ifndef SEGMENT_TREE_H
#define SEGMENT_TREE_H

#include <cstddef>
#include <vector>

class SegmentTree {
    private:
        std::size_t n;
        std::vector<long long> tree;

        long long merge(long long leftVal, long long rightVal) const;
        void build(const std::vector<long long>& a, std::size_t v, std::size_t tl, std::size_t tr);
        long long sum(std::size_t v, std::size_t tl, std::size_t tr, std::size_t l, std::size_t r) const;
        void update(std::size_t v, std::size_t tl, std::size_t tr, std::size_t pos, long long newVal);

    public:
        SegmentTree(const std::vector<long long>& a);

        long long sumQuery(std::size_t l, std::size_t r) const;
        void setValue(std::size_t pos, long long newVal);
};

#endif
