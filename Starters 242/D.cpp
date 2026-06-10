// HARE RAM HARE KRISHNA

#include <bits/stdc++.h>
using namespace std;
#define int long long
const double PI = 3.14159265358979323846;
#define INF (int)1e18
#define f first
#define s second
#define pb(a) push_back(a)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define Ankur_Dwivedi()                   \
    {                                     \
        ios_base::sync_with_stdio(false); \
        cin.tie(0);                       \
        cout.tie(0);                      \
    }

#define couty cout << "YES" << endl
#define coutn cout << "NO" << endl
#define cout(a) cout << a << endl

#define ain(i, arr, n)          \
    ;                           \
    for (int i = 0; i < n; i++) \
    {                           \
        cin >> arr[i];          \
    }
#define aout(i, arr, n)         \
    ;                           \
    for (int i = 0; i < n; i++) \
    {                           \
        cout << arr[i] << " ";  \
    }

using namespace std;

int gcd(int a, int b)
{
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

string binary(int x)
{
    string s = "";
    for (int i = 31; i >= 0; i--)
    {
        int a = ((x >> i) & 1);
        if (a == 1)
        {
            s += '1';
        }
        else
        {
            s += '0';
        }
    }
    return s;
}

const int MAXN = 10000000;
std::bitset<MAXN + 1> is_prime;

void SieveOfEratosthenes()
{
    is_prime.set();
    is_prime[0] = is_prime[1] = 0;

    for (int p = 2; p * p <= MAXN; p++)
    {
        if (is_prime[p])
        {
            for (int i = p * p; i <= MAXN; i += p)
            {
                is_prime[i] = 0;
            }
        }
    }
}

class SegmentTree
{
public:
    vector<int> tree, lazy;
    int n;
    SegmentTree(int n)
    {
        this->n = n;
        tree.resize(4 * n + 1, 0);
        lazy.resize(4 * n + 1, -1);
    }

    void push(int ind, int l, int r)
    {
        if (lazy[ind] != -1)
        {
            int mid = l + (r - l) / 2;
            tree[2 * ind] = lazy[ind] * (mid - l + 1);
            lazy[2 * ind] = lazy[ind];

            tree[2 * ind + 1] = lazy[ind] * (r - mid);
            lazy[2 * ind + 1] = lazy[ind];

            lazy[ind] = -1;
        }
    }

    void update(int ind, int l, int r, int val, int l1, int r1)
    {
        if (l1 > r || r1 < l)
            return;
        if (l1 <= l && r <= r1)
        {
            tree[ind] = (r - l + 1) * val;
            lazy[ind] = val;
            return;
        }
        push(ind, l, r);
        int mid = l + (r - l) / 2;
        update(2 * ind, l, mid, val, l1, r1);
        update(2 * ind + 1, mid + 1, r, val, l1, r1);
        tree[ind] = tree[2 * ind] + tree[2 * ind + 1];
    }

    int count(int ind, int l, int r, int &ct)
    {
        if (l == r)
        {
            return ct;
        }
        push(ind, l, r);
        int mid = l + (r - l) / 2;

        if (tree[2 * ind + 1] < (r - mid))
        {
            ct += tree[2 * ind];
            return count(2 * ind + 1, mid + 1, r, ct);
        }
        else
        {
            return count(2 * ind, l, mid, ct);
        }
    }

    int query()
    {
        int ct1 = tree[1];
        if (ct1 == 0 || ct1 == n)
            return 1;
        int ct = 0;
        return count(1, 1, n, ct) + 1;
    }
};

void solve()
{
    int n, q;
    cin >> n >> q;
    SegmentTree st(n);

    for (int i = 0; i < q; i++)
    {
        int val, l, r;
        cin >> val;
        if (val == 0 || val == 1)
        {
            cin >> l >> r;
            st.update(1, 1, n, val, l, r);
        }
        else
        {
            int ct1 = st.tree[1];
            if (ct1 != 0 && ct1 != n)
            {
                st.update(1, 1, n, 0, 1, n - ct1);
                st.update(1, 1, n, 1, n - ct1 + 1, n);
            }
        }
        int ans = st.query();
        cout(ans);
    }
}

int32_t main()
{
    Ankur_Dwivedi();
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}