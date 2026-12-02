#include "rebuild_abi.h"
class CBaseObject;
class CThingPhysical;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST
#include "engine/CIntelligentPointer.h"
#include <stdio.h>
#include <stdlib.h>

namespace {
unsigned long reads;
const CBaseIntelligentPointer* expectedPointer;
}
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    if (this != expectedPointer) abort();
    ++reads;
    return reinterpret_cast<CBaseObject*>(PData);
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item)
{
    PData = reinterpret_cast<CBaseObjectPointer*>(item);
}
int main()
{
    unsigned long identity[32];
    unsigned int cases=0;
    CIntelligentPointer<const CThingPhysical> pointer;
    expectedPointer=&pointer;
    for (unsigned int held=0; held<=32; ++held) {
        CBaseObject* original = held ? reinterpret_cast<CBaseObject*>(identity+held-1) : 0;
        pointer.SetPItem(original);
        for (unsigned int key=0; key<=32; ++key) {
            const CBaseObject* item = key ? reinterpret_cast<CBaseObject*>(identity+key-1) : 0;
            if ((item == pointer) != (key == held) || reads != ++cases) return 1;
        }
    }
    printf("00654cb9_TEST PASS (%u cases)\n",cases);
    return 0;
}
