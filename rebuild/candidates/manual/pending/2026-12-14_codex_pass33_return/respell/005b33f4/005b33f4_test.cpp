#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMINIT_CTOR_OUTOFLINE
#include "engine/CAnimInit.h"
#include <stdio.h>
#include <new>
#include <string.h>
static unsigned sequence, calls, errors;
inline void CAnimInit::Init(unsigned char type,unsigned long typeFlags,long anim,EAnimUpdateMode mode,
                           bool looping,unsigned long flags,long priority)
{
    if(Frame.Current!=0.0f || Frame.Last!=0.0f) ++errors;
    if(type!=(unsigned char)sequence || typeFlags!=sequence*65537UL || anim!=-(long)sequence ||
       mode!=EAnimUpdateMode(sequence%5) || looping!=bool(sequence&1) ||
       flags!=~sequence || priority!=long(sequence)+100) ++errors;
    Priority=priority;
    ++calls;
}
template<class T> void require(T f) {if(!f) ++errors;}
int main()
{
    require(&CAnimInit::Init);
    union Storage {double align;unsigned char data[sizeof(CAnimInit)];} storage;
    for(sequence=0;sequence<4096;++sequence) {
        memset(storage.data,0x5a,sizeof storage.data);
        CAnimInit* a=new(storage.data) CAnimInit((unsigned char)sequence,sequence*65537UL,-(long)sequence,
            EAnimUpdateMode(sequence%5),bool(sequence&1),~sequence,long(sequence)+100);
        if(a->Priority!=long(sequence)+100 || calls!=sequence+1) return 1;
        a->~CAnimInit();
    }
    if(errors) return 2;
    puts("005b33f4_TEST PASS 4096 constructor calls");
    return 0;
}
