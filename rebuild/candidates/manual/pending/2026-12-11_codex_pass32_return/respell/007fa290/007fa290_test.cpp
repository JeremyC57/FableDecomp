#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
#include <stdio.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CThingCompare_BestForTargeting2.h"
namespace std {
template<class I,class T,class C> void FABLE_FASTCALL __unguarded_insertion_sort_aux(I,I,T*,C);
}
#else
#include "007fa290.cpp"
#endif
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CCharString::CCharString() {}
CCharString::~CCharString() {}
CBaseObject::CBaseObject() : IntelligentPointer(0) {}
CBaseObject::~CBaseObject() {}
void CBaseObject::Validate() const {}
void CClass::Save(CCharString&) {}

static CThing things[7];
static int ranks[] = {0,1,2,3,4,4,9};

static int dispatches;
static bool bad;
bool CThingCompare_BestForTargeting2::operator()(const CThing* a,const CThing* b) const
{
    if (&Hero!=things || EnemyPreferenceFactor!=2.5f) bad=true;
    return ranks[a-things]<ranks[b-things];
}
namespace std {
template<class I,class T,class C> void FABLE_FASTCALL __unguarded_linear_insert(I last,T value,C cmp)
{
    ++dispatches;
    while(cmp(value,last[-1])) {
        *last=last[-1];
        --last;
    }
    *last=value;
}
template void FABLE_FASTCALL __unguarded_linear_insert(CThing**,CThing*,CThingCompare_BestForTargeting2);
}
int main()
{
    C3DVector pos(3,4,5), line(0,1,0);
    CThingCompare_BestForTargeting2 cmp(things[0],pos,line,2.5f,1,2,3,4);
    for(int count=0;count<=6;++count) {
        CThing* items[]={things,things+6,things+4,things+2,things+5,things+3,things+1,things};
        CThing* expected[8];
        for(int i=0;i<8;++i) expected[i]=items[i];
        for(int end=1;end<=count;++end) {
            CThing* value=expected[end];
            int slot=end;
            while(slot>1 && ranks[expected[slot-1]-things]>ranks[value-things]) {
                expected[slot]=expected[slot-1]; --slot;
            }
            expected[slot]=value;
        }
        dispatches=0;
        std::__unguarded_insertion_sort_aux(items+1,items+1+count,(CThing**)0,cmp);
        if(bad || dispatches!=count) return 1;
        for(int k=0;k<8;++k) if(items[k]!=expected[k]) return 2;
    }
    puts("007fa290_TEST PASS");
    return 0;
}
