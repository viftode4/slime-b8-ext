#include <bits/stdc++.h>
using namespace std;
int main(){int k;cin>>k;vector<uint64_t>g(k);for(auto&x:g)cin>>x;int R;cin>>R;vector<int>sw(R);vector<uint64_t>rp(R);for(int i=0;i<R;i++)cin>>sw[i]>>rp[i];
 vector<int>piv;vector<uint64_t>r;
 for(auto x:g){for(size_t i=0;i<r.size();i++)if(x>>piv[i]&1)x^=r[i];int p=__builtin_ctzll(x);for(size_t i=0;i<r.size();i++)if(r[i]>>p&1)r[i]^=x;r.push_back(x);piv.push_back(p);}
 vector<int>np;for(int j=0;j<34;j++)if(find(piv.begin(),piv.end(),j)==piv.end())np.push_back(j);
 int m=np.size();
 vector<uint32_t>tau;for(auto x:r){uint32_t t=0;for(int i=0;i<m;i++)if(x>>np[i]&1)t|=1u<<i;tau.push_back(t);}
 auto syn=[&](uint64_t y){uint32_t s=0;for(int i=0;i<m;i++)if(y>>np[i]&1)s|=1u<<i;for(size_t i=0;i<piv.size();i++)if(y>>piv[i]&1)s^=tau[i];return s;};
 size_t N=1ull<<m;vector<uint8_t>D(N);for(size_t x=0;x<N;x++)D[x]=__builtin_popcount(x);
 for(auto t:tau){for(size_t x=0;x<N;x++){size_t y=x^t;if(x<y){uint8_t a=D[x],b=D[y];D[x]=min<int>(a,b+1);D[y]=min<int>(b,a+1);}}}
 vector<uint32_t>ss(R);for(int i=0;i<R;i++)ss[i]=syn(rp[i]);
 long hits=0,c14=0;
 for(size_t x=0;x<N;x++){if(__builtin_popcount(x)&1)continue;if(D[x]<14)continue;c14++;bool ok=true;
  for(int i=1;i<R&&ok;i++){if(D[x^ss[i]]<14-sw[i])ok=false;}
  if(ok){hits++;if(hits<=3)printf("HIT syn %zu\n",x);}}
 printf("c14 %ld hits %ld\n",c14,hits);}
