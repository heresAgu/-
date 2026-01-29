//使用快速幂 ， 逆元实现
#include<bits/stdc++.h>
using namespace std;
using ll = long long ;
const ll Mod = 1000000007;
const int MAXN = 300001;
ll sqinv[MAXN];
ll sqfac[MAXN];



//快速幂
ll pow(ll a , ll n , ll mod)
{
    ll res = 1;
    while(n > 0)
    {
        if((n&1) == 1) 
        res = res * a % mod;
        a= (a* a)% mod;
        n>>= 1;
    }
    return res ;
    
    
}
//阶乘公式递推      
void buildfac(ll a[] , ll mod)
{
    a[1] = 1;
    for(int i = 2 ; i <= MAXN ; i++)
    {
        a[i] = (a[i - 1] * i) % mod;
    }
    // for(int i = 2 ; i<=MAXN ; i++)
    // {
    //     a[i] = pow(a[i] , mod -2 , mod);   //一个一个求阶乘i的逆元 太慢！！！
    // } 
    
}


// 求阶乘逆元递推逆元 
// 阶乘逆元递推
void buildinv(ll fac[], ll inv[], ll mod)
{
    // 计算最大值的逆元
    inv[MAXN - 1] = pow(fac[MAXN - 1], mod - 2, mod);
    
    // 递推计算其他逆元
    for(int i = MAXN - 2; i >= 0; i--)
    {
        inv[i] = inv[i + 1] * (i + 1) % mod;
        // cout<<inv[i]<<"\n";
    }
}



// 求 a/b %mod 
ll inv(ll a , ll b , ll mod)   
{
    //求逆元
    ll temp = pow(b , mod-2 , mod);
    return ((a%mod * temp)%mod); 
}

ll zuheshu(ll n , ll m , ll mod)  //Cnm % mod
{
    ll res = ((sqfac[m] * sqinv[m - n] )% mod * sqinv[n])%mod ;
    return res ;

}








int main()
{
    ios::sync_with_stdio(0) , cin.tie(0) , cout.tie(0); 
    
    buildfac(sqfac ,  Mod );   // i的阶乘
    buildinv(sqfac, sqinv ,  Mod);    // i的逆元
    
    // for(int i = 1 ; i <= n ; i++)
    // {
    //     cout<<sqinv[i]<<"\n";
    // }
    // for(int i = 2 ; i < 20 ; i++)
    // {
    //     cout<< sqfac[i] << " " << sqinv[i] << endl;

    // } 
    
    int n , m  ;
    cin>>n >> m  ; 
    
    ll ans = zuheshu(n , m  , Mod);
    cout<< ans <<"\n";

    
    
    return 0 ;

}