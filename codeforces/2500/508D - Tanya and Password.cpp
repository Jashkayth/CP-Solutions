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
        const int m=256*256;
        vector<vector<int>>adj(m);
        vector<int>in(m),out(m);
        for(int i=0;i<n;i++)
        {
            string s;
            cin>>s;
            int u=(s[0]-'!')*256+(s[1]-'!');
            int v=(s[1]-'!')*256+(s[2]-'!');
            adj[u].push_back(v);
            out[u]++;
            in[v]++;
        }
        int start=-1,finish=-1;
        bool ok=true;
        for(int i=0;i<m;i++)
        {
            if(out[i]-in[i]==1)
            {
                if(start!=-1)
                {
                    ok=false;
                }
                start=i;
            }
            else if(in[i]-out[i]==1)
            {
                if(finish!=-1)
                {
                    ok=false;
                }
                finish=i;
            }
            else if(in[i]!=out[i])
            {
                ok=false;
            }
        }
        if(start==-1)
        {
            if(finish!=-1)
            {
                ok=false;
            }
            for(int i=0;i<m;i++)
            {
                if(out[i])
                {
                    start=i;
                    break;
                }
            }
        }
        else if(finish==-1)
        {
            ok=false;
        }
        if(!ok||start==-1)
        {
            cout<<"NO"<<endl;
            continue;
        }
        vector<int>st,path;
        st.push_back(start);
        while(!st.empty())
        {
            int u=st.back();
            if(!adj[u].empty())
            {
                int v=adj[u].back();
                adj[u].pop_back();
                st.push_back(v);
            }
            else
            {
                path.push_back(u);
                st.pop_back();
            }
        }
        if((int)path.size()!=n+1)
        {
            cout<<"NO"<<endl;
            continue;
        }
        reverse(path.begin(),path.end());
        string ans;
        ans.push_back(path[0]/256+'!');
        ans.push_back(path[0]%256+'!');
        for(int i=1;i<path.size();i++)
        {
            ans.push_back(path[i]%256+'!');
        }
        cout<<"YES"<<endl;
        cout<<ans<<endl;
    }
}