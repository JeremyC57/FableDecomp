#include <stdio.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#ifndef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#endif
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
#ifdef FABLE_TEST_LINK_SUBJECT
template<class T> bool FABLE_FASTCALL operator!=(const CIntelligentPointer<T>&, const CBaseObject*);
#endif

// The getter is the only out-of-line dependency. Track the actual receiver as well as its object.
class CBaseObject {};
class CBaseObjectPointer { public: CBaseObject* Object; };
static const CBaseIntelligentPointer* observed;
static int reads;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    observed=this;
    ++reads;
    return PData ? PData->Object : 0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* object)
{
    static CBaseObjectPointer handle;
    handle.Object=object;
    PData=object ? &handle : 0;
}
int main()
{
    CIntelligentPointer<CThingBuilding> pointer;
    CBaseObject first,second;
    CBaseObject* values[]={0,&first,&second};
    for (int i=0;i<3;++i) {
        pointer.SetPItem(values[i]);
        for (int j=0;j<3;++j) {
            observed=0;
            if ((pointer != static_cast<const CBaseObject*>(values[j])) != (i!=j) || observed!=&pointer) return 1;
        }
    }
    if (reads!=9) return 2;
    puts("009322b0_TEST PASS");
    return 0;
}
