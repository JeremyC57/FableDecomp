#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CBaseObjectPointer.h"
#include <stdio.h>
#include <assert.h>
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
typedef CIntelligentPointer<const CThing> ThingPointer;
namespace std {
template<> ThingPointer* FABLE_FASTCALL remove_copy(ThingPointer*, ThingPointer*, ThingPointer*, const ThingPointer&);
}
typedef ThingPointer Item;
typedef ThingPointer Value;
static ThingPointer& field(Item& x){return x;}
static ThingPointer& pivot(Value& x){return x;}

struct Object { unsigned long alignment; CBaseObjectPointer* record; };
#ifndef FABLE_POINTER_NATIVE
inline CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() { if (PData) --PData->refcount; }
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return PData ? PData->object : 0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item)
{
    if (PData) --PData->refcount;
    PData=item ? reinterpret_cast<Object*>(item)->record : 0;
    if (PData) ++PData->refcount;
}
#endif
int main()
{
    Object objects[6];
    CBaseObjectPointer records[6];
    CBaseObject* choice[7];
    choice[0]=0;
    for(unsigned i=0;i<6;++i) {
        objects[i].record=&records[i];
        choice[i+1]=records[i].object=reinterpret_cast<CBaseObject*>(&objects[i]);
        records[i].refcount=0;
    }
    for (unsigned seed=0; seed<12288; ++seed) {
        {
            unsigned n=(seed/7)%17;
            unsigned removed=seed%7;
            Value key;
            pivot(key).SetPItem(choice[removed]);
            Item input[16], output[16];
            bool overlap=((seed/119)&1)!=0;
            Item* result=overlap ? input : output;
            unsigned from=overlap && n ? (seed/238)%(n+1) : 0;
            unsigned kept=0, expected[16], id[16];
            unsigned state=seed+1;
            for (unsigned i=0;i<16;++i) {
                state=state*1664525u+1013904223u;
                unsigned ix=(state>>16)%7;
                if (seed%19==0) ix=removed;
                field(input[i]).SetPItem(choice[ix]);
                field(output[i]).SetPItem(choice[6]);
                id[i]=ix;
                if(i>=from && i<n && ix!=removed) expected[kept++]=i;
            }
            Item* end=std::remove_copy(input+from,input+n,result,key);
            assert(end==result+kept);
            for (unsigned j=0;j<16;++j) {
                unsigned index=j<kept ? expected[j] : j;
                unsigned value=(j<kept || overlap) ? id[index] : 6;
                assert(field(result[j]).GetPItem()==choice[value]);
                if (!overlap) assert(field(input[j]).GetPItem()==choice[id[j]]);
            }
            assert(pivot(key).GetPItem()==choice[removed]);
        }
        for(unsigned k=0;k<6;++k) assert(!records[k].refcount);
    }
    puts("00737ad0_TEST PASS 12288 pointer filters");
    return 0;
}
