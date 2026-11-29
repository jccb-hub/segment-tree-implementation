#ifndef SEGMENT_TREE_H
#define SEGMENT_TREE_H

#include <vector>

class SegmentTree {
    private:
        int n;
        std::vector<int> tree;

        int merge(int leftVal, int rightVal);
        void build(std::vector<int>& a, int v, int tl, int tr);
        int sum(int v, int tl, int tr, int l, int r) const;
        void update(int v, int tl, int tr, int pos, int newVal);
    public:
        SegmentTree(std::vector<int> a);
        
        int sumQuery(int l, int r) const;
        void setValue(int pos, int newVal);
};

#endif
