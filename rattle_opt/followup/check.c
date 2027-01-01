#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "xorshift128plus.h"

typedef xorshift128plus_key_t Key;
static uint64_t refdraw(Key *k) {
    uint64_t a = k->part1, b = k->part2;
    a ^= a << 23;
    k->part1 = b;
    k->part2 = (a ^ (a >> 18)) ^ (b ^ (b >> 5));
    return b + k->part2;
}
static void reference(Key *k, uint32_t *p, uint32_t n, uint32_t lower) {
    uint64_t word = 0;
    int high = 0;
    while (n > 1 && n > lower) {
        if (!high) word = refdraw(k);
        uint32_t digit = (uint32_t)word;
        uint32_t j = ((uint64_t)digit * n) / (UINT64_C(1)<<32);
        uint32_t old = p[j];
        p[j] = p[--n];
        p[n] = old;
        high ^= 1;
        word >>= 32;
    }
}
static unsigned cases;
static void check(uint32_t n, int low, Key seed, int repeat) {
    size_t bytes = (n+2)*sizeof(uint32_t);
    uint32_t *a = malloc(bytes), *b = malloc(bytes);
    for(uint32_t i=0;i<n+2;++i) a[i]=i*UINT32_C(2654435761);
    memcpy(b,a,bytes);
    Key k=seed, ref=seed;
    for(int r=0;r<repeat;++r) {
        reference(&ref,b+1,n,low<0?1:(uint32_t)low);
        if(low<0) xorshift128plus_shuffle32(&k,a+1,n);
        else xorshift128plus_shuffle32_partial(&k,a+1,n,low);
        Key probe=k, control=ref;
        if(memcmp(a,b,bytes)||k.part1!=ref.part1||k.part2!=ref.part2||
           xorshift128plus(&probe)!=refdraw(&control)||probe.part1!=control.part1||probe.part2!=control.part2) {
            fprintf(stderr,"FAIL n=%u low=%d r=%d seed=%llu,%llu\n", n,low,r,(unsigned long long)seed.part1,(unsigned long long)seed.part2); exit(1);
        }
        fwrite(a,1,bytes,stdout); fwrite(&k,sizeof k,1,stdout); ++cases;
    }
    free(a); free(b);
}
#ifdef BRIDGE
extern uint64_t advance(uint64_t, uint64_t);
extern uint64_t draw_ffi(uint64_t, uint64_t) __asm__("draw");
#endif
static void test_jump(Key k) {
    Key ref=k;
    for (int step=0;step<20000;step++) {
        const uint64_t skip[2]={UINT64_C(0x8a5cd789635d2dff),UINT64_C(0x121fd2155c472f96)};
        Key acc={0,0};
        for(int i=0;i<128;++i) {
            if((skip[i/64]>>(i%64))&1){acc.part1^=ref.part1;acc.part2^=ref.part2;}
#ifdef BRIDGE
            uint64_t b=advance(ref.part1,ref.part2), v=draw_ffi(ref.part1,ref.part2);
            if(refdraw(&ref)!=v || ref.part2!=b)exit(2);
#else
            refdraw(&ref);
#endif
        }
        ref=acc;
        xorshift128plus_jump(&k);
        if(ref.part1!=k.part1||ref.part2!=k.part2)exit(3);
    }
}
int main(void) {
    Key seeds[]={{324,4444},{1,1},{UINT64_MAX,UINT64_MAX},{UINT64_C(1)<<63,17},{7,UINT64_C(1)<<59}};
    for(unsigned s=0;s<sizeof seeds/sizeof *seeds;++s) {
        test_jump(seeds[s]);
        for(int n=0;n<=75;n++)
            for(int low=-1;low<=n+2;low++) check(n,low,seeds[s],3);
        int sizes[]={127,128,129,255,256,257,9999,10000,10001,1000000};
        for(unsigned i=0;i<sizeof sizes/sizeof *sizes;i++){
            int n=sizes[i];
            check(n,-1,seeds[s],(n==10000 && s==0)?500:2);
            check(n,n/3,seeds[s],2);
        }
    }
    fprintf(stderr,"passed %u complete permutations and states\n",cases);
}
