#include <bits/stdc++.h>
using namespace std;
#if defined(LOCAL) && !defined(ONLINE_JUDGE)
#include "debug.h"
#else
#define dbg(...)
#endif
#define  ll  long long
#define  int long long
#define  endl  '\n'
#define  ff  first
#define  ss  second
#define  pb  push_back
#define  sz(x)  (int)(x).size()
#define  all(x)  x.begin(), x.end()
#define  Dpos(n) fixed << setprecision(n)
#define  yn(f)  f? cout<<"YES\n":cout<<"NO\n"
#define  FAST  (ios_base::sync_with_stdio(false), cin.tie(nullptr));
ll binpow(ll x,ll y,ll m=LLONG_MAX) {ll ans=1;x%=m;while(y){if(y&1)ans=(ans*x)%m;x=(x*x)%m;y>>=1;}return ans;}

// SegTree st(a); or SegTree st(n); (0-indexed)
struct SegTree {
    struct Node {
        ll val = INT_MIN; // neutral: sum/gcd: 0, min: INF, max: -INF
        Node() {}
        Node(ll v) { // leaf value (add fields for multi-value)
            val = v;
        }
    };

    Node merge(Node a, Node b) {
        Node res;
        res.val = max(a.val, b.val); // min(a,b), max(a,b), gcd(a,b)
        return res;
    }

    int n;
    vector<Node> tree;

    SegTree(int n = 0) : n(n), tree(4 * n) {}
    SegTree(auto& arr) { build(arr); }

    void build(auto& arr, int p, int l, int r) {
        if (l == r) { tree[p] = Node(arr[l]); return; }
        int mid = (l + r) / 2;
        build(arr, 2 * p, l, mid);
        build(arr, 2 * p + 1, mid + 1, r);
        tree[p] = merge(tree[2 * p], tree[2 * p + 1]);
    }
    void build(auto& arr) {
        n = arr.size();
        tree.assign(4 * n, Node());
        build(arr, 1, 0, n - 1);
    }

    void update(int pos, Node val, int p, int l, int r) {
        if (l == r) { tree[p] = val; return; }
        int mid = (l + r) / 2;
        if (pos <= mid) update(pos, val, 2 * p, l, mid);
        else            update(pos, val, 2 * p + 1, mid + 1, r);
        tree[p] = merge(tree[2 * p], tree[2 * p + 1]);
    }
    void update(int pos, Node val) { update(pos, val, 1, 0, n - 1); }

    Node query(int ql, int qr, int p, int l, int r) {
        if (ql <= l && r <= qr) return tree[p];
        int mid = (l + r) / 2;
        if (qr <= mid) return query(ql, qr, 2 * p, l, mid);
        if (ql > mid)  return query(ql, qr, 2 * p + 1, mid + 1, r);
        return merge(query(ql, qr, 2 * p, l, mid), query(ql, qr, 2 * p + 1, mid + 1, r));
    }
    // inclusive [ql, qr]
    Node query(int ql, int qr) { return query(ql, qr, 1, 0, n - 1); }

    int first(int ql, int v, int p, int l, int r) {
        if(tree[p].val < v)     return -1;
        if(r < ql)    return -1;
        if(l == r)  return l;
        int mid = (l + r) / 2;
        int res = first(ql, v, 2 * p, l, mid);
        if(res == -1) {
            res = first(ql, v, 2 * p + 1, mid + 1, r); 
        }
        return res;
    }
    int first(int v, int ql) {return first(ql, v, 1, 0, n - 1);}
};

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for(auto &i : a)    cin >> i;
    SegTree st(a);

    while(m--) {
        int op;
        cin >> op;
        if(op == 1) {
            int i, v;
            cin >> i >> v;
            st.update(i, v);
        } else {
            int x, l;
            cin >> x >> l;
            cout << st.first(x,l) << endl;
        }
    }
}

signed main()
{
    FAST;
    // freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);

    int TCS = 1;
    // cin >> TCS;
    for (int TC = 1; TC <= TCS; ++TC)
    {
        // cout<<"Case "<<TC<<": ";
        solve();
    }
}