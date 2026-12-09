#include <bits/stdc++.h>
using namespace std;
#define mid ((lx + rx) / 2)
#define LF (2 * x + 1)
#define RT (2 * x + 2)

struct Node{
    int sum;
    Node(int val = 0){
        sum = val;
    }
};

struct SegmentTree{
    int n;
    vector<Node> seg;

    void build(int nn){
        n = nn;
        seg.assign(4 * n, {});
    }

    Node Merge(Node &l, Node &r){
        Node res;
        res.sum = l.sum + r.sum;
        return res;
    }

    void set(int i, int val, int x = 0, int lx = 0, int rx = -1){
        if(rx == -1) rx = n - 1;

        if(lx == rx) {
            seg[x] = Node(val);
            return;
        }
        else if (i <= mid)
            set(i, val, LF, lx, mid);
        
        else 
            set(i, val, RT, mid + 1, rx);

        seg[x] = Merge(seg[LF], seg[RT]);
    }

    Node Query(int l, int r, int x = 0, int lx = 0, int rx = -1){
        if(rx == -1) rx = n - 1;
        if(lx > r || l > rx)
            return Node();

        else if (l <= lx && rx <= r)
            return seg[x];

        Node left = Query(l, r, LF, lx, mid);
        Node right = Query(l, r, RT, mid + 1, rx);

        return Merge(left, right);
    }
};