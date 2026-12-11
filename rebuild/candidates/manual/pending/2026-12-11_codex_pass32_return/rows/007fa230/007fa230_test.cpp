#include <stdio.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_TARGETING_THING_POINTER_ORDER
#define FABLE_RETAIL_TARGETING_COMPARATOR_OUT_OF_LINE_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CThingCompare_BestForTargeting2.h"
namespace std {
template<class I,class T,class C> void FABLE_FASTCALL __linear_insert(I,I,T,C);
}
#else
#include "007fa230.cpp"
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
static int compares;
static int dispatches;
static int copies;
static bool bad;

CThingCompare_BestForTargeting2::CThingCompare_BestForTargeting2(const CThingCompare_BestForTargeting2& original)
    : Hero(original.Hero), VectorCompare(original.VectorCompare), EnemyPreferenceFactor(original.EnemyPreferenceFactor)
{
    if (&Hero!=things || EnemyPreferenceFactor!=2.5f) bad=true;
    ++copies;
}

bool CThingCompare_BestForTargeting2::operator()(const CThing* a, const CThing* b) const
{
    ++compares;
    if (&Hero!=things || EnemyPreferenceFactor!=2.5f) bad=true;
    return ranks[a-things] < ranks[b-things];
}

namespace std {
template<class I,class T,class C> void FABLE_FASTCALL __unguarded_linear_insert(I last,T value,C cmp)
{
    ++dispatches;
    while (cmp(value,last[-1])) {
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
    for (int n=0;n<=4;++n) for (int v=0;v<7;++v) {
        CThing* input[]={things+6,things+1,things+2,things+3,things+4,things+5,things+6};
        CThing* expected[7];
        for (int i=0;i<7;++i) expected[i]=input[i];
        int pos=n;
        while (pos>0 && ranks[v]<ranks[expected[pos]-things]) --pos;
        for (int j=n;j>pos;--j) expected[1+j]=expected[j];
        expected[1+pos]=things+v;
        // With a zero-length prefix the comparison must take the guarded branch.
        if (!n && ranks[v]>=ranks[input[1]-things]) continue;
        compares=dispatches=copies=0;
        std::__linear_insert(input+1,input+1+n,things+v,cmp);
        bool guarded=ranks[v]<1;
        if (bad || !compares || dispatches!=int(!guarded) || copies<int(1+!guarded)) return 1;
        for (int k=0;k<7;++k) if (input[k]!=expected[k]) return 2;
    }
    puts("007fa230_TEST PASS");
    return 0;
}
