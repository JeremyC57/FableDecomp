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
int main(){ if(!run()){ printf("00c5cf00_TEST FAIL\n"); return 1;} printf("00c5cf00_TEST PASS\n"); return 0; }
static int run(){
    B(128,2,1,5,120,40,0)->Add(10);              // write cursor wraps 130 -> 2
    int ok = raw[7]==50 && raw[6]==2 && raw[5]==5;
    B(128,2,1,0,0,0,0)->Add(127); ok = ok && raw[6]==127 && raw[7]==127;
    B(128,2,1,0,0,0,0)->Add(128); ok = ok && raw[6]==0 && raw[7]==128;
    return ok;
}
