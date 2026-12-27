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
#define int long long
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
class node{
    public:
    int sum;
    int mx;
};
class segmenttree
{
public:
    int n;
    vector<node>sgt;

    segmenttree(int n_)
    {
        n=n_;
        sgt.resize(4*n);
    }
    void build(vector<int>&arr,int start,int end,int curr_node)
    {
        if(start==end)
        {
            sgt[curr_node].sum=arr[start];
            sgt[curr_node].mx=arr[start];
            return;
        }
        int mid=start+(end-start)/2;
        build(arr,start,mid,2*curr_node);
        build(arr,mid+1,end,2*curr_node+1);
        sgt[curr_node].sum=sgt[2*curr_node].sum+sgt[2*curr_node+1].sum;
        sgt[curr_node].mx=max(sgt[2*curr_node].mx,sgt[2*curr_node+1].mx);
    }
    void update(int start,int end,int curr_node,int modify_node,int new_val)
    {
        if(start>modify_node || end<modify_node)
        {
            return;
        }
        if(start==end)
        {
            sgt[curr_node].sum=new_val;
            sgt[curr_node].mx=new_val;
        }
        else
        {
            int mid=start+(end-start)/2;
            if(modify_node<=mid)
            {
                update(start,mid,curr_node*2,modify_node,new_val);
            }
            else
            {
                update(mid+1,end,curr_node*2+1,modify_node,new_val);
            }
            sgt[curr_node].sum=sgt[2*curr_node].sum+sgt[2*curr_node+1].sum;
            sgt[curr_node].mx=max(sgt[2*curr_node].mx,sgt[2*curr_node+1].mx);
        }
    }
    void mod_update(int start,int end,int curr_node,int q_left,int q_right,int x)
    {
        if(start>q_right || end<q_left || sgt[curr_node].mx<x)
        {
            return;
        }
        if(start==end)
        {
            sgt[curr_node].sum%=x;
            sgt[curr_node].mx%=x;
        }
        else
        {
            int mid=start+(end-start)/2;
            mod_update(start,mid,2*curr_node,q_left,q_right,x);
            mod_update(mid+1,end,2*curr_node+1,q_left,q_right,x);
            sgt[curr_node].sum=sgt[2*curr_node].sum+sgt[2*curr_node+1].sum;
            sgt[curr_node].mx=max(sgt[2*curr_node].mx,sgt[2*curr_node+1].mx);
        }
    }
    int query(int start,int end,int curr_node,int q_left,int q_right)
    {
        if(start>q_right || end<q_left)
        {
            return 0;
        }
        if(start>=q_left && end<=q_right)
        {
            return sgt[curr_node].sum;
        }
        int mid=start+(end-start)/2;
        int left=query(start,mid,2*curr_node,q_left,q_right);
        int right=query(mid+1,end,2*curr_node+1,q_left,q_right);
        return left+right;
    }
};
signed main()
{
    int n,m;
    cin>>n>>m;
    vector<int>arr(n);
    for(int i=0;i<n;i++)
    {
        cin>>arr[i];
    }
    segmenttree tree(n);
    tree.build(arr,0,n-1,1);
    while(m--)
    {
        int op,l,r,x;
        cin>>op;
        if(op==1)
        {
            cin>>l>>r;
            l--;
            r--;
            cout<<tree.query(0,n-1,1,l,r)<<endl;
        }
        else if(op==2)
        {
            cin>>l>>r>>x;
            l--;
            r--;
            tree.mod_update(0,n-1,1,l,r,x);
        }
        else
        {
            cin>>l>>x;
            l--;
            tree.update(0,n-1,1,l,x);
        }
    }
}