#define FABLE_TEST_LINK_SUBJECT
#include "engine/CBaseObjectPointer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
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
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ISSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#include "engine/CTCSolidToThing.h"
typedef CIntelligentPointer<const CThing> Handle;
static CBaseObjectPointer*& record(void* p)
{
    return *reinterpret_cast<CBaseObjectPointer**>(static_cast<unsigned char*>(p)+4);
}
#ifndef FABLE_PASS33_TRIGGERER_OWNERS
inline CBaseIntelligentPointer::CBaseIntelligentPointer() { record(this)=0; }
inline CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if (record(this)) --record(this)->refcount;
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    CBaseObjectPointer* p=record(const_cast<CBaseIntelligentPointer*>(this));
    return p ? p->object : 0;
}
inline void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    if (record(this)) --record(this)->refcount;
    record(this)=p ? record(p) : 0;
    if (p) ++record(this)->refcount;
}
#endif



#ifndef FABLE_PASS33_TRIGGERER_OWNERS
template void std::vector<Handle>::push_back(const Handle&);
inline bool CTCSolidToThing::IsSolidToThing(const CThing* thing) const
{
    for (unsigned i=0;i<NotSolidToThings.size();++i)
        if (NotSolidToThings[i].GetPItem()==reinterpret_cast<const CBaseObject*>(thing)) return false;
    return true;
}
static bool (CTCSolidToThing::*query)(const CThing*) const=&CTCSolidToThing::IsSolidToThing;
#endif

int main()
{
    for (unsigned trial=0; trial<8192; ++trial) {
        unsigned actors[12][2]={0}, block[64]={0};
        CBaseObjectPointer refs[12];
        for(unsigned j=0;j<12;++j) {
            refs[j].object=reinterpret_cast<CBaseObject*>(actors[j]);
            refs[j].refcount=0;
            record(actors[j])=refs+j;
        }
        {
            const unsigned count=trial%11;
            const unsigned target=(trial/11)%12;
            unsigned capacity=count+((trial/132)%2);
            Handle* first=static_cast<Handle*>(malloc(sizeof(Handle)*(capacity+1)));
            assert(first);
            for(unsigned i=0;i<count;++i) {
                new(first+i) Handle;
                first[i].SetPItem(refs[i].object);
            }
            Handle key;
            key.SetPItem(refs[target].object);
            Handle** range=reinterpret_cast<Handle**>(block+3);
            range[0]=first; range[1]=first+count; range[2]=first+capacity;
            CTCSolidToThing* owner=reinterpret_cast<CTCSolidToThing*>(block);
            const CThing* thing=reinterpret_cast<const CThing*>(actors[target]);
#ifndef FABLE_PASS33_TRIGGERER_OWNERS
            assert((owner->*query)(thing)==(target>=count));
#endif
            owner->AddThingNotSolidTo(thing);
            const unsigned added=target<count ? 0 : 1;
            const unsigned pos=count;
            const unsigned size=count+added;
            const unsigned grown=count+(count>added ? count : added);
            const unsigned expectedCapacity=size>capacity ? grown : capacity;
            assert(range[2]==range[0]+expectedCapacity);
            assert(range[1]==range[0]+size);
            for (unsigned k=0;k<size;++k) {
                unsigned expected=k<pos ? k : k<pos+added ? target : k-added;
                assert(range[0][k].GetPItem()==refs[expected].object);
                range[0][k].~Handle();
            }
            free(range[0]);
        }
        for(unsigned z=0;z<12;++z) assert(refs[z].refcount==0);
    }
    printf("00770fa0_TEST PASS 8192 pointer sequence cases\n");
    return 0;
}
