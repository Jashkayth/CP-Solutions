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
// 4 total states -> 00 , 01 , 10 , 11 
struct posn{
  int node;
  int wt;
  int till_now;
  bool operator<(const posn &p) const{
    return wt>p.wt;
  }
};
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t=1;
    // cin>>t;
    while(t--)
    {
        int n,m;
        cin>>n>>m;
        vector<vector<pair<int,int>>>adj(n);
        for(int i=0;i<m;i++)
        {
            int a,b,w;
            cin>>a>>b>>w;
            a--;b--;
            adj[a].push_back({b,w});
            adj[b].push_back({a,w});
        }
        vector<vector<int>>dist(n,vector<int>(4,LLONG_MAX));
        priority_queue<posn>pq;
        dist[0][0]=0;
        pq.push({0,0,0});
        while(!pq.empty())
        {
            auto cur=pq.top();
            pq.pop();
            int u=cur.node;
            int d=cur.wt;
            int mask=cur.till_now;
            if(d!=dist[u][mask]) 
            {
                continue;
            }
            for(auto p:adj[u])
            {
                int v=p.first;
                int w=p.second;
                for(int i=0;i<2;i++)
                {
                    if(i && (mask&1)) 
                    {
                        continue;
                    }
                    for(int j=0;j<2;j++)
                    {
                        if(j && (mask&2)) 
                        {
                            continue;
                        }
                        int new_mask=mask|i|(j<<1);
                        int new_dist=d+(1-i+j)*w;
                        if(new_dist<dist[v][new_mask])
                        {
                            dist[v][new_mask]=new_dist;
                            pq.push({v,new_dist,new_mask});
                        }
                    }
                }
            }
        }
        for(int i=1;i<n;i++)
        {
            cout<<dist[i][3]<<" ";
        }
        cout<<endl;
    }
}