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
#include<numeric>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace __gnu_pbds;
#define int long long
typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update> ordered_set;
vector<int>mx,sm;
void merge_maps(map<int,int>&mp1,map<int,int>&mp2,int &best,int &tot)
{
    for(auto [c,cnt]:mp2)
    {
        int now=mp1[c]+cnt;
        mp1[c]=now;
        if(now>best)
        {
            best=now;
            tot=c;
        }
        else if(now==best)
        {
            tot+=c;
        }
    }
    mp2.clear();
}
void dfs(int node,int par,vector<map<int,int>>&mps,vector<vector<int>>&adj,vector<int>&col,vector<int>&res)
{
    int big=-1;
    for(auto v:adj[node])
    {
        if(v==par) continue;
        dfs(v,node,mps,adj,col,res);
        if(big==-1||mps[v].size()>mps[big].size())
        {
            big=v;
        }
    }
    if(big!=-1)
    {
        mps[node].swap(mps[big]);
        mx[node]=mx[big];
        sm[node]=sm[big];
    }
    for(auto v:adj[node])
    {
        if(v==par||v==big) continue;
        merge_maps(mps[node],mps[v],mx[node],sm[node]);
        mps[v].clear();
    }
    int now=++mps[node][col[node]];
    if(now>mx[node])
    {
        mx[node]=now;
        sm[node]=col[node];
    }
    else if(now==mx[node])
    {
        sm[node]+=col[node];
    }
    res[node]=sm[node];
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t=1;
    // cin>>t;
    while(t--)
    {
        int n;
        cin>>n;
        vector<int>col(n,0);
        for(int i=0;i<n;i++)
        {
            cin>>col[i];
        }
        vector<vector<int>>adj(n);
        int a,b;
        for(int i=0;i<n-1;i++)
        {
            cin>>a>>b;
            a--;b--;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        vector<map<int,int>>mps(n);
        vector<int>res(n,0);
        mx.assign(n,0);
        sm.assign(n,0);
        dfs(0,-1,mps,adj,col,res);
        for(int i=0;i<n;i++)
        {
            cout<<res[i]<<" ";
        }
        cout<<endl;
    }
}