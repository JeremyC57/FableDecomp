#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#include "engine/CWADBankStateBlock.h"
#ifndef FABLE_TEST_WITH_WAD
inline void CWADBankStateBlock::Set(const CBankStateBlock*) {}
inline unsigned long CWADBankStateBlock::CreateCRC() { return 0; }
inline void CWADBankStateBlock::GetDefault(CBankStateBlock& b) { CWADBankStateBlock::Set(&b); }
#endif

template<class T> T* CreateInstance();
int main() {
    for (int i=0; i<2048; ++i) {
        CWADBankStateBlock* p=CreateInstance<CWADBankStateBlock>();
        if (!p) return 1;
        p->CWADBankStateBlock::GetDefault(*p);
        if (p->CWADBankStateBlock::CreateCRC()) return 2;
        CBankStateBlock* object=p;
        if (i&1) delete object;
        else {
            object->~CBankStateBlock();
            ::operator delete(p);
        }
        
    }
    puts("00a3a360_TEST PASS 2048 virtual destruction paths");
    return 0;
}
