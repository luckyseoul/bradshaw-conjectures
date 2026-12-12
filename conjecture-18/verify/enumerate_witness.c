#include <stdio.h>
#include <stdint.h>
typedef __int128 i128; typedef long long ll;
static int isprime(ll n){ if(n<2)return 0; if(n%2==0)return n==2; for(ll d=3;d*d<=n;d+=2) if(n%d==0) return 0; return 1;}
int main(){ int P[700],np=0; for(int i=3;i<=5000;i+=2) if(isprime(i)) P[np++]=i;
 int found=0;
 for(int ia=0;ia<np&&P[ia]<=500;ia++) for(int ib=ia;ib<np&&P[ib]<=500;ib++){
  ll a=P[ia],b=P[ib],A=a*b,B=a+b; ll T2=3*A*A+A-B; if(T2%2) continue; ll T=T2/2;
  for(int iu=0;iu<np&&P[iu]<=500;iu++) for(int iv=iu;iv<np;iv++){
   ll u=P[iu],v=P[iv]; ll co=A*(u+v)-B*u*v; ll rhs=T-A*u*v; if(co==0) continue;
   if(rhs%co) continue; ll w=rhs/co; if(w<v) continue;
   i128 num=(i128)2*u*v*w-1; if(num%(3*A)) continue; ll z=(ll)(num/(3*A)); if(z<b) continue;
   if(!isprime(w)||!isprime(z)) continue;
   printf("a=%lld b=%lld z=%lld u=%lld v=%lld w=%lld n=%lld\n",a,b,z,u,v,w,(ll)(A*z)); found++; }
 } printf("found %d\n",found); }
