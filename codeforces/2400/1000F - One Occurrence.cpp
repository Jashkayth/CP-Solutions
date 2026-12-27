
#include<iostream>
#include<vector>
#include<algorithm>
#include<unordered_map>
#include<unordered_set>
#include<map>
#include<iomanip>
#include<stack>
#include<math.h>
#include<set>
#include<queue>
#include<climits>
#include<bitset>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
// #define int long long
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
const int N=500*1000+13;
const int P=800;
int B,cnt[N],val[N],bl[(N+P-1)/P],tot=0;
struct query
{
    int l,r,idx;
    bool operator<(const query &other) const
    {
        if(l/B!=other.l/B)
        {
            return l/B<other.l/B;
        }
        if((l/B)&1)
        {
            return r<other.r;
        }
        return r>other.r;
    }
};
inline void add(int x)
{
    cnt[x]++;
    if(cnt[x]==1)
    {
        val[x]++;
        bl[x/P]++;
        tot++;
    }
    else if(cnt[x]==2)
    {
        val[x]--;
        bl[x/P]--;
        tot--;
    }
}
inline void remove(int x)
{
    cnt[x]--;
    if(cnt[x]==1)
    {
        val[x]++;
        bl[x/P]++;
        tot++;
    }
    else if(cnt[x]==0)
    {
        val[x]--;
        bl[x/P]--;
        tot--;
    }
}
inline int get()
{
    if(tot==0)
    {
        return 0;
    }
    for(int i=0;i<(N+P-1)/P;i++)
    {
        if(bl[i]>0)
        {
            for(int j=i*P;j<min(N,(i+1)*P);j++)
            {
                if(val[j])
                {
                    return j;
                }
            }
        }
    }
    return 0;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int n,m;
    cin>>n;
    vector<int>arr(n);
    for(int i=0;i<n;i++)
    {
        cin>>arr[i];
    }
    cin>>m;
    B=P;
    vector<query>Queries(m);
    for(int i=0;i<m;i++)
    {
        int l,r;
        cin>>l>>r;
        l--;r--;
        Queries[i]={l,r,i};
    }
    sort(Queries.begin(),Queries.end());
    vector<int>res(m,0);
    int curr_l=0,curr_r=-1;
    for(int i=0;i<m;i++)
    {
        int l=Queries[i].l;
        int r=Queries[i].r;
        while(curr_r<r)
        {
            curr_r++;
            add(arr[curr_r]);
        }
        while(curr_r>r)
        {
            remove(arr[curr_r]);
            curr_r--;
        }
        while(curr_l>l)
        {
            curr_l--;
            add(arr[curr_l]);
        }
        while(curr_l<l)
        {
            remove(arr[curr_l]);
            curr_l++;
        }
        res[Queries[i].idx]=get();
    }
    for(int i=0;i<m;i++)
    {
        cout<<res[i]<<'\n';
    }
}
