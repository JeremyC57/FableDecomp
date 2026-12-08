// Pass: 00c5cea0_TEST PASS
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
int main(){ if(!run()){ printf("00c5cea0_TEST FAIL\n"); return 1;} printf("00c5cea0_TEST PASS\n"); return 0; }
static int run(){
    B(128,2,6,17,99,82,(void*)0x1234)->Invalidate();
    return raw[5]==0 && raw[6]==0 && raw[7]==0 && raw[2]==128 && raw[3]==2 && raw[4]==6 && raw[1]==0x1234;
}
