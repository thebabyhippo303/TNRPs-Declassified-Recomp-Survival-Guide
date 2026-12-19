/* Independent teaching program. All addresses index this little memory.
 * Compare a resumable reference path with an optional block replacement.
 * ./bridge --bug deliberately omits a cycle charge.
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

enum { START=0x100, COPY=0x200, ADD=0x300, RESUME=0x208,
       BACK=0x104, STOP=0x40, LIMIT=96 };
typedef struct {
    uint8_t mem[LIMIT];
    uint32_t r3, r4, pc, lr, saved_lr, writes;
    int64_t budget;
    bool reserved;
} State;
typedef struct { unsigned hits, refused, yields; } Stats;
static bool bug;

static void store_word(State *c, unsigned dst, const uint8_t word[4]) {
    memcpy(c->mem+dst, word, 4);
    c->writes++;
    if (dst/32 == 1) c->reserved = false;
}
static void reference(State *c) {
    /* Ordered loads matter when the destination overlaps the source. */
    for (unsigned i=0; i<4; i++) {
        uint8_t v[4];
        memcpy(v,c->mem+c->r3+4*i,4);
        store_word(c,c->r4+4*i,v);
    }
    c->budget -= 8;
}
static bool native_block(State *c) {
    uint32_t s=c->r3, d=c->r4;
    if (s>LIMIT-16 || d>LIMIT-16 || (s|d)%4) return false;
    if (s<d+16 && d<s+16) return false;
    memcpy(c->mem+d,c->mem+s,16);
    c->writes += 4;
    if (d<64 && d+16>32) c->reserved=false;
    if (!bug) c->budget -= 8;
    return true;
}

/* A dispatcher, a caller and a nested callee. The reference and native
 * paths meet before the same call. The guest can stop between blocks. */
static void step(State *c, bool fast, Stats *stats) {
    switch (c->pc) {
    case START:
        c->lr=BACK; c->pc=COPY; c->budget-=1; return;
    case COPY:
        if (fast && native_block(c)) stats->hits++;
        else {
            if (fast) stats->refused++;
            reference(c);
        }
        c->saved_lr=c->lr; c->lr=RESUME;
        c->pc=ADD; return;
    case ADD: {
        const uint8_t *v=c->mem+c->r4;
        c->r3=((uint32_t)v[0]<<24) | ((uint32_t)v[1]<<16)
            | ((uint32_t)v[2]<<8) | (uint32_t)v[3];
        c->r3+=1; c->budget-=3; c->pc=c->lr; return;
    }
    case RESUME:
        c->lr=c->saved_lr; c->pc=c->lr; c->budget--; return;
    case BACK:
        c->pc=STOP; c->budget--; return;
    }
}
static const char *diff(const State *a, const State *b) {
    if (memcmp(a->mem,b->mem,LIMIT)) return "bytes";
    if (a->r3!=b->r3 || a->r4!=b->r4) return "registers";
    if (a->pc!=b->pc || a->lr!=b->lr || a->saved_lr!=b->saved_lr)
        return "control";
    if (a->writes!=b->writes || a->reserved!=b->reserved)
        return "write accounting";
    if (a->budget!=b->budget) return "budget";
    return NULL;
}
int main(int argc, char **argv) {
    bug=argc==2 && !strcmp(argv[1],"--bug");
    Stats refs={0}, tests={0};
    unsigned cases=0;
    for (unsigned src=0; src<=LIMIT-16; src+=4)
    for (unsigned dst=0; dst<=LIMIT-16; dst+=4)
    for (int slice=1; slice<=16; slice++) {
        State a={.r3=src,.r4=dst,.pc=START,.budget=slice,.reserved=true};
        for (unsigned i=0;i<LIMIT;i++) a.mem[i]=(uint8_t)(i*37+src);
        State b=a;
        for (unsigned k=0;k<6 && a.pc!=STOP;k++) {
            if (a.budget<=0) {
                refs.yields++; a.budget+=16;
            }
            if (b.budget<=0) {
                tests.yields++; b.budget+=16;
            }
            uint32_t at=a.pc;
            step(&a,false,&refs); step(&b,true,&tests);
            const char *why=diff(&a,&b);
            if (why) {
                printf("FAIL %s after %03x src=%u dst=%u slice=%d "
                       "ref=%lld fast=%lld\n",why,at,src,dst,slice,
                       (long long)a.budget,(long long)b.budget);
                return 1;
            }
        }
        if (a.pc!=STOP || a.lr!=BACK || a.writes!=4) return 2;
        cases++;
    }
    printf("PASS cases=%u hits=%u fallback=%u yields=%u\n",
           cases,tests.hits,tests.refused,tests.yields);
    return tests.yields!=refs.yields || !tests.hits || !tests.refused;
}
