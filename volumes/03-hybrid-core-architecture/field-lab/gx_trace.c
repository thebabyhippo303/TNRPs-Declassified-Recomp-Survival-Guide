/* Compile with -I/path/to/eye-of-providence/include.
 * Exercises the real inline producer. No GPU, game data or window
 * is necessary. This fixture checks accounting before rendering.
 */
#include <providence/gx_api.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

static void full(NimbusGxStream *s, uint32_t words) {
    (void)s; (void)words;
    fputs("unexpected request for a new chunk\n",stderr);
    exit(2);
}
static int check(unsigned dedup) {
    NimbusGxCmd cmd[12]={0};
    uint32_t pay[16]={0};
    NimbusGxStream s={0};
    s.cmd=s.cmd_begin=cmd; s.cmd_end=cmd+12;
    s.pay=s.pay_begin=pay; s.pay_end=pay+16;
    s.gen=1; s.dedup=dedup; s.need=full;
    const uint32_t matrix[]={11,22,33};
    const uint8_t vertices[]={0,1,2,3,4,5,6,7,8};

    ngx_cp(&s,0xA0,0x120);
    ngx_cp(&s,0xB0,12);
    ngx_cp(&s,0xB0,12);
    ngx_xf(&s,0,matrix,3);
    ngx_draw(&s,0x90,3,vertices,sizeof vertices);
    ngx_bp(&s,0x47,9);
    ngx_bp(&s,0x47,9);
    ngx_call_dl(&s,0x200,32);
    ngx_cp(&s,0xB0,12);

    uint64_t position=0;
    unsigned tokens=0;
    for (const NimbusGxCmd *c=cmd;c<s.cmd;c++) {
        position+=c->fifo_delta;
        if (c->type==NGX_XF && c->fifo_delta!=(dedup?23u:17u))
            return 1;
        if (c->type==NGX_DRAW && (c->e!=3 || c->b!=9 || c->c!=3 ||
            memcmp(pay+c->e,vertices,9))) return 1;
        if (c->type==NGX_BP && c->a==0x47) {
            if (position!=52+5*tokens) return 1;
            tokens++;
        }
    }
    printf("dedup=%u records=%" PRIu64 " skipped=%" PRIu64
           " position=%" PRIu64 " tokens=%u\n",
           dedup,s.records,s.suppressed,position,tokens);
    return position!=72 || s.fifo_pos!=72 || s.delta!=0 ||
           s.records!=9-dedup || s.suppressed!=dedup ||
           tokens!=2 || s.pay!=pay+6 || s.cmd[-1].type!=NGX_CP;
}
int main(void) {
    return check(0) || check(1);
}
