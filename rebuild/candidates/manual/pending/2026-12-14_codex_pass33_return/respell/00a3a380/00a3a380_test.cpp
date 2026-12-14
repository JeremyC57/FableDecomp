#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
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
static int destroyed;
class CheckedState : public CWADBankStateBlock {
public:
    ~CheckedState() { ++destroyed; }
};
int main() {
    int cases=0;
    for(int iteration=0;iteration<128;++iteration) {
        const int was=destroyed;
        CCountedPointer<CWADBankStateBlock> empty(0);
        if(empty.Data || empty.Info) return 1;
        {
            CheckedState* raw=new CheckedState;
            CCountedPointer<CWADBankStateBlock> p(raw);
            if(p.Data!=raw || !p.Info || p.Info->Data!=raw || p.Info->RefCount!=1) return 2;
            {
                CCountedPointer<CBankStateBlock> base=p;
                if(base.Data!=raw || base.Info!=p.Info || base.Info->RefCount!=2) return 3;
                base.Data->GetDefault(*base.Data);
                if(base.Data->CreateCRC()!=0) return 4;
            }
            if(p.Info->RefCount!=1 || destroyed!=was) return 5;
        }
        if(destroyed!=was+1) return 6;
        cases+=2;
    }
    printf("00a3a380_TEST PASS %d cases\n", cases);
    return 0;
}
