#include "rebuild_abi.h"
#include <cstdio>
extern "C" void *FableRegionXform_5b1546(void *cur){ return (void*)((char*)cur + 1); }
class T { public: void *f0; T *TreeIteratorIncrement_005b1546(); };
T *T::TreeIteratorIncrement_005b1546(){ f0=FableRegionXform_5b1546(f0); return this; }
int main(){
    T r; r.f0=(void*)0x10;
    T *g = r.TreeIteratorIncrement_005b1546();
    if(g!=&r||r.f0!=(void*)0x11){std::printf("BAD\n");return 1;}
    std::printf("REGIONX_OK\n"); return 0;
}