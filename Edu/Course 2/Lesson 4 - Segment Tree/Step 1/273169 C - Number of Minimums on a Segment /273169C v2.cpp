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
        ll val = INT_MAX, ct = 1; // neutral: sum/gcd: 0, min: INF, max: -INF
        Node() {}
        Node(ll v) { // leaf value (add fields for multi-value)
            val = v;
        }
    };

    Node merge(const Node& a, const Node& b) {
        Node res;
        if(a.val < b.val)   res = a;
        else if (a.val > b.val) res = b;
        else {
            res.val = a.val;
            res.ct = a.ct + b.ct;
        }
        return res;
    }

    int n;
    vector<Node> tree;

    SegTree(int n = 0) : n(n), tree(2 * n) {}
    SegTree(auto& arr) { build(arr); }

    void build(auto& arr) {
        n = arr.size();
        tree.assign(2 * n, Node());
        for (int i = 0; i < n; i++) tree[n + i] = Node(arr[i]);
        for (int i = n - 1; i > 0; --i) tree[i] = merge(tree[i << 1], tree[i << 1 | 1]);
    }

    void update(int p, const Node& val) {
        for (tree[p += n] = val; p > 1; p >>= 1) {
            tree[p >> 1] = merge(tree[p & ~1], tree[p | 1]);
        }
    }

    void add(int p, const Node& val) {
        update(p, merge(tree[p + n], val));
    }

    // inclusive [l, r]
    Node query(int l, int r) {
        Node resL, resR;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) resL = merge(resL, tree[l++]);
            if (r & 1) resR = merge(tree[--r], resR);
        }
        return merge(resL, resR);
    }
};

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int>v(n);
    for(auto &i : v)   cin >> i;
    SegTree st(v);

    while(m--) {
        int op;
        cin >> op;
        if(op == 1) {
            int x, val;
            cin >> x >> val;
            st.update(x, val);
        } else {
            int l, r;
            cin >> l >> r;
            auto res = st.query(l, r - 1);
            cout << res.val << " " << res.ct << endl;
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