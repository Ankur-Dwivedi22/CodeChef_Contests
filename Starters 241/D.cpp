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

const int N = 2e5 + 5;
const int M = 998244353;
int fact[N], inv[N];

int power(int b, int e)
{
    int res = 1;
    b %= M;
    while (e > 0)
    {
        if (e % 2 == 1)
        {
            res = (res * b) % M;
        }
        b = (b * b) % M;
        e /= 2;
    }
    return res;
}

void func()
{
    fact[0] = inv[0] = 1;
    for (int i = 1; i < N; i++)
    {
        fact[i] = (fact[i - 1] * i) % M;
    }
    inv[N - 1] = power(fact[N - 1], M - 2);
    for (int i = N - 2; i >= 1; i--)
    {
        inv[i] = (inv[i + 1] * (i + 1)) % M;
    }
}

int nCr(int n, int r)
{
    if (r < 0 || r > n)
        return 0;
    return fact[n] * inv[r] % M * inv[n - r] % M;
}

void solve()
{
    int n, k;
    cin >> n >> k;

    int ans = 0;
    for (int i = 1; i <= k; i++)
    {
        int val = (power(i, k) * 1ll * nCr(n - i - 1, n - k - 1)) % M;
        ans = (ans + val) % M;
    }

    cout(ans);
}

int32_t main()
{
    Ankur_Dwivedi();
    func();
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}