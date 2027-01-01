#include "xorshift128plus.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
typedef xorshift128plus_key_t K;
static uint32_t arr[10000];
int main(int argc,char **argv){
    if(argc!=3)return 1;
    int m=atoi(argv[1]),loops=atoi(argv[2]);
    K key={324,4444};
    unsigned n=m==2?257:10000;
    unsigned reps=m==0?500:m==1?20000:m==2?15000:2000000;
    for(unsigned i=0;i<n;i++)arr[i]=i;
    clock_t a=clock();
    for(int r=0;r<loops;r++){
        if(m==1) for(unsigned j=0;j<reps;j++) xorshift128plus_jump(&key);
        else if(m==3) for(unsigned j=0;j<reps;j++) xorshift128plus(&key);
        else for(unsigned j=0;j<reps;j++) xorshift128plus_shuffle32(&key,arr,n);
    }
    double t=1e9*(clock()-a)/CLOCKS_PER_SEC/loops/reps/((m&1)?1:n);
    unsigned hash=0;
    for(unsigned i=0;i<n;i++)hash=hash*31+arr[i];
    printf("%.8f %llx %llx %x\n",t,(unsigned long long)key.part1,(unsigned long long)key.part2,hash);
}
