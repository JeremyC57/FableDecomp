#include "rebuild_abi.h"
#include <cstdio>
static void* rv=0;
extern "C" void* FABLE_FASTCALL GetPItem(void* arg){ return rv; }
extern "C" bool FABLE_FASTCALL IsSameObject(void* self, void* arg){ void* r=GetPItem(arg); return self==r; }
int main(){ int s,a; rv=&s; if(IsSameObject(&s,&a)!=1){std::printf("B1");return 1;} rv=&a; if(IsSameObject(&s,&a)!=0){std::printf("B2");return 1;}
 std::printf("RB_94b330_OK\n"); return 0; }