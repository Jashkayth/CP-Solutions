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
        string s;
        cin>>s;
        vector<vector<int>>dp(n,vector<int>(n,INT_MAX));
        for(int i=0;i<n;i++)
        {
            dp[i][i]=1;
        }
        for(int len=2;len<=n;len++)
        {
            for(int i=0;i+len<=n;i++)
            {
                int j=i+len-1;
                dp[i][j]=1+dp[i+1][j];
                for(int x=i+1;x<=j;x++)
                {
                    if(s[i]==s[x])
                    {
                        int mid=0;
                        if(i+1<=x-1)
                        {
                            mid=dp[i+1][x-1];
                        }
                        dp[i][j]=min(dp[i][j],mid+dp[x][j]);
                    }
                }
            }
        }
        cout<<dp[0][n-1]<<endl;
    }
}