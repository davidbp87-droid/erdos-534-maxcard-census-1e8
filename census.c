#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
static uint64_t fnv=1469598103934665603ULL;
static void hash32(uint32_t x){for(int i=0;i<4;i++){fnv^=(x>>(8*i))&255;fnv*=1099511628211ULL;}}
int main(int argc,char**argv){
 long LIM=argc>1?atol(argv[1]):100000000L;
 long TABLE=argc>2?atol(argv[2]):10000000L;
 const long B=1000000;
 int PMAX=(int)sqrt((double)LIM)+1;
 char *comp=calloc(PMAX+1,1); int primes[100000]; int np=0;
 for(int i=2;i<=PMAX;i++) if(!comp[i]){primes[np++]=i; if((long)i*i<=PMAX) for(long j=1L*i;j<=PMAX;j+=i) comp[j]=1;}
 uint32_t *rem=malloc(B*4); uint8_t *cnt=malloc(B); uint32_t *qs=malloc((size_t)B*8*4);
 FILE *exc=fopen("exceptional.csv","w"); fprintf(exc,"N,f,C1,C2,excess,j\n");
 FILE *tab=NULL; if(TABLE>0){tab=fopen("table.csv","w"); fprintf(tab,"N,f,j\n");}
 FILE *chk=fopen("checkpoint.jsonl","w");
 long long exc_cnt=0, first_exc=-1; long long jhist[9]={0};
 long long sumf=0; long maxexc=-1; long maxexcN=-1;
 long long bestnum=0,bestden=1; long bestratioN=-1;
 long thresholds[9]; long t=10; for(int i=0;i<9;i++){thresholds[i]=t;t*=10;}
 int ti=0;
 // decade snapshots printed to stdout as JSON lines
 for(long lo=1;lo<=LIM;lo+=B){
  long hi=lo+B-1; if(hi>LIM)hi=LIM; long n=hi-lo+1;
  for(long i=0;i<n;i++){rem[i]=lo+i;cnt[i]=0;}
  for(int pi=0;pi<np;pi++){long p=primes[pi]; if(p*p>hi && lo>1 && p>hi) break;
   long start=((lo+p-1)/p)*p;
   for(long m=start;m<=hi;m+=p){long i=m-lo; if(rem[i]%p==0){qs[i*8+cnt[i]++]=p; while(rem[i]%p==0) rem[i]/=p;}}
  }
  for(long i=0;i<n;i++){long N=lo+i; int r=cnt[i];
   if(rem[i]>1 && N>1){ // remaining prime factor, largest
     if(r==0 || qs[i*8+r-1]!=rem[i]) qs[i*8+r++]=rem[i];
   }
   long f=1; int jbest=0;
   if(N>1){
     f=0;
     for(int j=1;j<=r;j++){
       long D[9]; long P=1; for(int k=0;k<j;k++){D[k]=2L*qs[i*8+k]; P*=qs[i*8+k];} D[j]=P;
       long sz=0; int m=j+1;
       for(int mask=1;mask<(1<<m);mask++){long l=1; int bits=0; int over=0;
         for(int k=0;k<m;k++) if(mask>>k&1){bits++; long d=D[k]; long g=1; long a=l,b=d; while(b){long tt=a%b;a=b;b=tt;} g=a; long mult=d/g; if(l> N/mult){over=1;break;} l*=mult;}
         if(over) continue; long term=N/l; sz += (bits%2)?term:-term;
       }
       if(sz>f){f=sz;jbest=j;}
     }
     jhist[jbest]++;
   }
   hash32((uint32_t)f); sumf+=f;
   if(tab && N<=TABLE) fprintf(tab,"%ld,%ld,%d\n",N,f,jbest);
   if(N>1){
     long C1=N/qs[i*8];
     long C2;
     if(N%2==0) C2=N/2;
     else { long M=N/2; long cop=0;
       for(int mask=0;mask<(1<<r);mask++){long d=1;int bits=0;for(int k=0;k<r;k++)if(mask>>k&1){bits++;d*=qs[i*8+k];} cop += (bits%2)? -(M/d):(M/d);}
       C2=M-cop;
     }
     long C=C1>C2?C1:C2; long excess=f-C;
     if(excess>0){exc_cnt++; if(first_exc<0)first_exc=N; fprintf(exc,"%ld,%ld,%ld,%ld,%ld,%d\n",N,f,C1,C2,excess,jbest);}
     if(excess>maxexc){maxexc=excess;maxexcN=N;}
     if(f*bestden > bestnum*C){bestnum=f;bestden=C;bestratioN=N;}
   }
   while(ti<9 && N==thresholds[ti]){
     printf("{\"N\":%ld,\"exceptional\":%lld,\"first\":%lld,\"jhist\":[%lld,%lld,%lld,%lld,%lld,%lld,%lld,%lld],\"sum_f\":%lld,\"max_excess\":%ld,\"max_excess_N\":%ld,\"best_ratio\":\"%lld/%lld\",\"best_ratio_N\":%ld,\"fnv1a64\":\"%016llx\"}\n",
       N,exc_cnt,first_exc,jhist[1],jhist[2],jhist[3],jhist[4],jhist[5],jhist[6],jhist[7],jhist[8],sumf,maxexc,maxexcN,bestnum,bestden,bestratioN,(unsigned long long)fnv);
     fflush(stdout); ti++;
   }
  }
  fprintf(chk,"{\"block_hi\":%ld,\"exceptional\":%lld,\"fnv1a64\":\"%016llx\"}\n",hi,exc_cnt,(unsigned long long)fnv); fflush(chk);
  fprintf(stderr,"block %ld done exc=%lld\n",hi,exc_cnt);
 }
 fclose(exc); if(tab)fclose(tab); fclose(chk);
 printf("{\"final_N\":%ld,\"exceptional\":%lld,\"first\":%lld,\"jhist\":[%lld,%lld,%lld,%lld,%lld,%lld,%lld,%lld],\"sum_f\":%lld,\"max_excess\":%ld,\"max_excess_N\":%ld,\"best_ratio\":\"%lld/%lld\",\"best_ratio_N\":%ld,\"fnv1a64\":\"%016llx\"}\n",
   LIM,exc_cnt,first_exc,jhist[1],jhist[2],jhist[3],jhist[4],jhist[5],jhist[6],jhist[7],jhist[8],sumf,maxexc,maxexcN,bestnum,bestden,bestratioN,(unsigned long long)fnv);
 return 0;
}
