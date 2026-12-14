#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CWADBankStateBlock.h"
#include "engine/CCountedPointer.h"

#include <stdio.h>
#ifndef FABLE_TEST_WITH_WAD
inline void CWADBankStateBlock::GetDefault(CBankStateBlock&) {}
inline unsigned long CWADBankStateBlock::CreateCRC() { return 0; }
inline void CWADBankStateBlock::Set(const CBankStateBlock*) {}
#endif
inline CBankStateBlock::~CBankStateBlock() {}
inline CWADBankStateBlock::~CWADBankStateBlock() {}
static int killed;
class LiveState : public CWADBankStateBlock { public: ~LiveState() { ++killed; } };
int main() {
    for(int i=0;i<64;++i) {
        CCountedPointer<CWADBankStateBlock>::DeleteData(0);
        if(killed!=i) return 1;
        CCountedPointer<CWADBankStateBlock>::DeleteData(new LiveState);
        if(killed!=i+1) return 2;
    }
    puts("00a3a2f0_TEST PASS 128 cases");
    return 0;
}
