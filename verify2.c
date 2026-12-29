// Independent second implementation: smallest-prime-factor sieve (not segmented
// trial division), recursive inclusion-exclusion (not subset-mask loop).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
static long NN; static long DD[9]; static int MM;
static long rec(int idx,long l,int bits){
 if(idx==MM) return bits? ((bits%2)? NN/l : -(NN/l)) : 0;
 long s=rec(idx+1,l,bits);
 long d=DD[idx],a=l,b=d; while(b){long t=a%b;a=b;b=t;}
 long mult=d/a; if(l<=NN/mult) s+=rec(idx+1,l*mult,bits+1);
 return s;
}
int main(int argc,char**argv){
 long LIM=argc>1?atol(argv[1]):10000000L;
 int *spf=malloc((LIM+1)*4); for(long i=0;i<=LIM;i++)spf[i]=i;
 for(long p=2;p*p<=LIM;p++) if(spf[p]==p) for(long m=p*p;m<=LIM;m+=p) if(spf[m]==m) spf[m]=p;
 uint64_t fnv=1469598103934665603ULL; long long exc=0,sum=0; long long jh[9]={0};
 for(long N=1;N<=LIM;N++){
  long f=1; int jb=0;
  if(N>1){ long qs[8]; int r=0; long x=N;
   while(x>1){long p=spf[x]; qs[r++]=p; while(x%p==0)x/=p;}
   f=0; NN=N;
   for(int j=1;j<=r;j++){ long P=1; for(int k=0;k<j;k++){DD[k]=2*qs[k];P*=qs[k];} DD[j]=P; MM=j+1;
     long sz=rec(0,1,0); if(sz>f){f=sz;jb=j;} }
   jh[jb]++;
   long C1=N/qs[0], C2;
   if(N%2==0)C2=N/2;
   else { long M=N/2,cop=0;
     for(int mask=0;mask<(1<<r);mask++){long d=1;int bits=0;for(int k=0;k<r;k++)if(mask>>k&1){bits++;d*=qs[k];} cop+=(bits%2)?-(M/d):(M/d);}
     C2=M-cop; }
   if(f>(C1>C2?C1:C2)) exc++;
  }
  sum+=f; uint32_t v=(uint32_t)f; for(int i=0;i<4;i++){fnv^=(v>>(8*i))&255;fnv*=1099511628211ULL;}
 }
 printf("{\"N\":%ld,\"exceptional\":%lld,\"jhist\":[%lld,%lld,%lld,%lld,%lld,%lld,%lld,%lld],\"sum_f\":%lld,\"fnv1a64\":\"%016llx\"}\n",LIM,exc,jh[1],jh[2],jh[3],jh[4],jh[5],jh[6],jh[7],jh[8],sum,(unsigned long long)fnv);
 return 0;
}
