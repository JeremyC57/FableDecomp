// Pass: 00c5d010_TEST PASS
// Production-linked: the member comes from the row object. Buffers are raw storage laid out as engine/CSalSwBuffer.h (vptr, data, objects,
// object size, channels, read, write, valid); the call is non-virtual.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSWBUFFER_MOVEFROM
#include "engine/CSalSwBuffer.h"
#include <stdio.h>
#include <string.h>
static unsigned int rs[8], rd[8]; static short ds[3*16], dd[3*8];
static int run(){
    unsigned int i; for (i=0;i<3*16;++i) ds[i]=(short)(100+i); memset(dd,0,sizeof dd);
    memset(rs,0,sizeof rs); rs[1]=(unsigned)(size_t)ds; rs[2]=16; rs[3]=2; rs[4]=3; rs[5]=5;
    memset(rd,0,sizeof rd); rd[1]=(unsigned)(size_t)dd; rd[2]=8; rd[3]=2; rd[4]=3; rd[6]=2;
    reinterpret_cast<CSalSwBuffer*>(rd)->MoveFrom(*reinterpret_cast<CSalSwBuffer*>(rs),4);
    for (unsigned c=0;c<3;++c) for (i=0;i<8;++i){ short want=(i>=2&&i<6)?(short)(100+c*16+5+i-2):0; if (dd[c*8+i]!=want) return 0; }
    return rs[5]==5 && rd[6]==2 && rd[7]==0;
}
int main(){ if(!run()){ printf("00c5d010_TEST FAIL\n"); return 1;} printf("00c5d010_TEST PASS\n"); return 0; }
