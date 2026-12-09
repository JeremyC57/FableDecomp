// Production-linked: the member comes from the row object (a test-only link leaves it unresolved). The buffer is raw storage
// laid out as engine/CSalSwBuffer.h (vptr, data, objects, object size, channels, read, write, valid); calls are non-virtual.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBuffer.h"
#include <stdio.h>
#include <string.h>
static unsigned int raw[8];
static CSalSwBuffer* B(unsigned objs,unsigned osz,unsigned ch,unsigned rd,unsigned wr,unsigned valid,void* data)
{ memset(raw,0,sizeof raw); raw[1]=(unsigned)(size_t)data; raw[2]=objs; raw[3]=osz; raw[4]=ch; raw[5]=rd; raw[6]=wr; raw[7]=valid;
  return reinterpret_cast<CSalSwBuffer*>(raw); }
static int run();
int main(){ if(!run()){ printf("00c5cfd0_TEST FAIL\n"); return 1;} printf("00c5cfd0_TEST PASS\n"); return 0; }
static int run(){
    unsigned char d[3*8*2]; int ok=1;
    for(unsigned ch=0;ch<3;++ch) for(unsigned wr=0;wr<8;++wr) for(unsigned n=0;wr+n<=8;++n){
        memset(d,0xAB,sizeof d); B(8,2,3,0,wr,0,d)->ZeroChannel(ch,n);
        for(unsigned j=0;j<sizeof d;++j){ unsigned lo=(8*ch+wr)*2, hi=lo+n*2; unsigned char want=(j>=lo&&j<hi)?0:0xAB; if(d[j]!=want) ok=0; }
    }
    return ok;
}
