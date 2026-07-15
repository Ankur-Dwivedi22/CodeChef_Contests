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
    }                           \
    cout << endl;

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

const int M = 998244353;

int power(int b, int e)
{
    b = (b % M);
    int ans = 1;
    while (e > 0)
    {
        if (e % 2 == 1)
        {
            ans = (ans * b) % M;
        }
        b = (b * b) % M;
        e /= 2;
    }

    return ans;
}

int modInverse(int n)
{
    return power(n, M - 2);
}

void solve()
{
    int n;
    cin>>n;
    vector<int> a(n), b(n);
    ain(i,a,n);
    ain(i,b,n);

    vector<int> r, bl; 
    for(int i=0; i<n; i++){
        if(b[i] == 0) r.push_back(i);
        else bl.push_back(i);
    }

    int nr = r.size(), nb = bl.size();
    vector<int> reqR(nb+1, 0);
    vector<int> reqB(nr+1, 0);

    for(int i=0; i<nr; i++){
        for(int j=0; j<nb; j++){
            if(bl[j] < r[i] && a[r[i]] < a[bl[j]]){
                reqB[i+1] = max(reqB[i+1] , j+1);
            }
        }
    }

    for(int j=0; j<nb; j++){
        for(int i=0; i<nr; i++){
            if(r[i] < bl[j] && a[r[i]] < a[bl[j]]){
                reqR[j+1] = max(reqR[j+1], i+1);
            }
        }
    }
    vector<int> dp(nb+1, 0);

    dp[0] = 1;
    for(int i=0; i<=nr; i++){
        vector<int> next_dp(nb+1, 0);
        for(int j=0; j<=nb; j++){
            if(j < nb && i >= reqR[j+1]){
                dp[j+1] = (dp[j+1] + dp[j]) % M;
            }

            if(i < nr && j >= reqB[i+1]){
                next_dp[j] = (next_dp[j] + dp[j]) % M;
            }
        }
        if(i < nr) dp = next_dp;
    }

    cout(dp[nb]);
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