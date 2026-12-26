#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
static uint64_t *P; static size_t NP,cap;
static void push(uint64_t v){ if(NP==cap){cap=cap?cap*2:1024;P=realloc(P,cap*8);} P[NP++]=v; }
static int cmp(const void*a,const void*b){uint64_t x=*(uint64_t*)a,y=*(uint64_t*)b;return (x>y)-(x<y);}
static uint64_t *HT; static size_t HM; // open addressing, 0 empty (values>=1)
static int contains(uint64_t v){
 size_t h=(v*11400714819323198485ull)>>(64-__builtin_ctzll(HM));
 while(HT[h]){ if(HT[h]==v) return 1; h=(h+1)&(HM-1); }
 return 0;
}
static uint64_t gcd64(uint64_t a,uint64_t b){while(b){uint64_t t=a%b;a=b;b=t;}return a;}
int main(int argc,char**argv){
 uint64_t X=argc>1?strtoull(argv[1],0,10):1000000000ull;
 // odd powerful a^2 b^3, a,b odd, b squarefree
 for(uint64_t b=1;b*b*b<=X;b+=2){
  int sq=1; for(uint64_t p=3;p*p<=b;p+=2) if(b%(p*p)==0){sq=0;break;}
  if(!sq) continue;
  uint64_t b3=b*b*b;
  for(uint64_t a=1;a*a<=X/b3;a+=2) push(a*a*b3);
 }
 qsort(P,NP,8,cmp);
 size_t u=0; for(size_t i=0;i<NP;i++) if(i==0||P[i]!=P[i-1]) P[u++]=P[i]; NP=u;
 HM=1; while(HM<NP*4) HM*=2; HT=calloc(HM,8);
 for(size_t i=0;i<NP;i++){ uint64_t v=P[i];
  size_t h=(v*11400714819323198485ull)>>(64-__builtin_ctzll(HM));
  while(HT[h]) h=(h+1)&(HM-1); HT[h]=v; }
 printf("X=%llu odd_powerful=%zu\n",(unsigned long long)X,NP);
 long long pairs=0,triples_coprime=0,quads=0;
 uint64_t best_a=0,best_d=0; // coprime triple with largest a+2d
 for(size_t j=0;j<NP;j++){
  uint64_t b=P[j];
  // a<b, a+3(b-a)<=X  <=> 3b-2a<=X <=> a>=(3b-X)/2
  uint64_t amin = (3*b>X)? (3*b-X+1)/2 : 1;
  // binary search first >=amin
  size_t lo=0,hi=j; while(lo<hi){size_t mid=(lo+hi)/2; if(P[mid]<amin)lo=mid+1;else hi=mid;}
  for(size_t i=lo;i<j;i++){
   uint64_t a=P[i], d=b-a; pairs++;
   uint64_t c=b+d;
   if(!contains(c)) continue;
   if(gcd64(a,b)!=1||gcd64(a,c)!=1||gcd64(b,c)!=1) continue;
   triples_coprime++;
   if(a+2*d>best_a+2*best_d){best_a=a;best_d=d;}
   uint64_t e=c+d;
   if(contains(e)&&gcd64(a,e)==1&&gcd64(b,e)==1&&gcd64(c,e)==1){
    quads++; printf("QUAD a=%llu d=%llu\n",(unsigned long long)a,(unsigned long long)d);
   }
  }
 }
 printf("pairs=%lld coprime_triples_with_room_for_4th=%lld quads=%lld\n",pairs,triples_coprime,quads);
 if(best_a) printf("largest_coprime_triple a=%llu d=%llu terms=%llu,%llu,%llu\n",
  (unsigned long long)best_a,(unsigned long long)best_d,
  (unsigned long long)best_a,(unsigned long long)(best_a+best_d),(unsigned long long)(best_a+2*best_d));
 return 0;
}
