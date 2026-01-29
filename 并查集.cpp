#include<bits/stdc++.h>   //并查集  运用扁平化和小挂大 算法
using namespace std;
const int N = 1e5 + 6;
int father[N];
int Size[N];
int Stack[N];

void build(int n )
{
    for(int i = 0; i < n ; i++)
    {
         father[i] = i;
         Size[i] = 1;
    }
}

int find(int a)
{
    int num = 0;
    while(a != father[a])
    {
        Stack[num++] = father[a];   //Stack储存路径上的值 注意num++！
        a = father[a];
    }
    while(num)
    {
        father[Stack[--num]] = a;
    }
    return a;
}

int find2(int a)   // find的递归写法
{
    if(a != father[a])
    {
        father[a] = find(father[a]);
    }
    return father[a];
}


bool issamefather(int a , int b)
{
    return find(a) == find(b) ;
}

void Union(int a , int b)
{
    int fa = find(a) , fb = find(b);
    if( Size[fa] > Size[fb])
    {
        father[fb] = fa;
        Size[fa] += Size[fb];
    }
    else 
    {
        father[fa] = fb;
        Size[fb] += Size[fa]; 
    }
    
}


int main()
{
    ios::sync_with_stdio(0) ,cin.tie(0) ,cout.tie(0);
    int m , n ;
    cin>> n >> m;
    build(n);
    while(m--)
    {
        int op ;
        cin>>op;
        if(op == 1)
        {
            int a , b;
            cin>>a >> b;
            if(issamefather(a , b)) cout<< "Yes"<<"\n";
            else cout<<"No"<<"\n";
        }
        else{
            int a , b;
            cin>> a>>b;
            Union( a, b);
        }
    }
    return 0;
}


/*
4 5
1 1 2
2 2 3
2 1 3
1 1 1
1 2 3

ans:
No
Yes
Yes
*/