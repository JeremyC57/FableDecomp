#include <assert.h>
#include <new>
#include <stdio.h>

#ifndef FABLE_TEST_LINK_SUBJECT
#include "004ac0f0.cpp"
#else
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
typedef CIntelligentPointer<CThing> ThingPointer;
#endif

static unsigned reads,writes,destroyed;
CBaseIntelligentPointer::CBaseIntelligentPointer():PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++destroyed; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    ++reads; return reinterpret_cast<CBaseObject*>(PData);
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* value) {
    ++writes; PData=reinterpret_cast<CBaseObjectPointer*>(value);
}

int main()
{
    unsigned cases=0;
    unsigned long objects[8];
    for (unsigned n=0;n<=7;++n) {
        for (unsigned first=0;first<=n;++first) {
            for (unsigned last=first;last<=n;++last) {
                unsigned long storage[16];
                ThingPointer* items=reinterpret_cast<ThingPointer*>(storage);
                for (unsigned i=0;i<n;++i) {
                    new (items+i) ThingPointer;
                    items[i].SetPItem(reinterpret_cast<CBaseObject*>(objects+i));
                }
                ThingPointer* header[3]={items,items+n,items+8};
                std::vector<ThingPointer>* vec=reinterpret_cast<std::vector<ThingPointer>*>(header);
                reads=writes=destroyed=0;
                ThingPointer* result=vec->erase(items+first,items+last);
                unsigned remaining=n-(last-first);
                assert(result==items+first && header[0]==items && header[1]==items+remaining && header[2]==items+8);
                assert(destroyed==last-first && writes==n-last && reads==writes);
                for (unsigned i=0;i<remaining;++i) {
                    unsigned original=i<first?i:i+last-first;
                    assert(items[i].GetPItem()==reinterpret_cast<CBaseObject*>(objects+original));
                    items[i].~ThingPointer();
                }
                ++cases;
            }
        }
    }
    assert(cases==120);
    puts("004ac0f0_TEST PASS");
    return 0;
}
