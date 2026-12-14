#define FABLE_TEST_LINK_SUBJECT
#include "engine/CBaseObjectPointer.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#ifdef FABLE_PASS33_TRIGGERER_OWNERS
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#endif
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_FRAME_PASS33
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
#include "engine/CWorld.h"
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

template Handle* std::vector<Handle>::erase(Handle*, Handle*);
template Handle* __fastcall std::__find(Handle*,Handle*,const Handle&,const std::random_access_iterator_tag&);
template Handle* __fastcall std::remove_copy(Handle*,Handle*,Handle*,const Handle&);
#endif


static unsigned world[64], manager[32];
CThingManager* CThing::PCurrentThingManager=reinterpret_cast<CThingManager*>(manager);
long CWorld::Frame=17;
int main()
{
    for(unsigned trial=0; trial<12288; ++trial) {
        unsigned storage[32]={0}, component[6]={0}, actors[4][2]={0};
        unsigned __int64 thing[8]={0};
        CBaseObjectPointer refs[4];
        for(unsigned j=0;j<4;++j) {
            refs[j].object=reinterpret_cast<CBaseObject*>(actors[j]);
            refs[j].refcount=0;
            record(actors[j])=refs+j;
        }
        unsigned count=trial%17;
        unsigned __int64 uid=(static_cast<unsigned __int64>(trial*717u)<<32)+trial*13u;
        if (trial%23==0) uid=~static_cast<unsigned __int64>(trial);
        if (trial%23!=0) {
            uid-=uid%75;
            uid+=58+int((trial/17)%3)-1;
        }
        thing[3]=uid;
        *reinterpret_cast<CWorld**>(manager+9)=reinterpret_cast<CWorld*>(world);
        long currentFrame=17;
        bool due=(uid+currentFrame)%75==0;
        Handle* first=reinterpret_cast<Handle*>(storage);
        CBaseObjectPointer* expected[16];
        unsigned kept=0;
        for(unsigned i=0;i<count;++i) {
            unsigned pick=trial%11 ? (trial+i*i+(trial>>5))%6 : 5;
            CBaseObjectPointer* p=pick<4 ? refs+pick : 0;
            new(first+i) Handle;
            first[i].SetPItem(p ? p->object : 0);
            if (!due || p) expected[kept++]=p;
        }
        *reinterpret_cast<CThing**>(component+1)=reinterpret_cast<CThing*>(thing);
        Handle** range=reinterpret_cast<Handle**>(component+3);
        range[0]=first; range[1]=first+count; range[2]=first+16;
        CTCSolidToThing* subject=reinterpret_cast<CTCSolidToThing*>(component);

        subject->CTCSolidToThing::FrameUpdate();
        assert(range[0]==first && range[1]==first+kept && range[2]==first+16);
        for(unsigned k=0;k<kept;++k) {
            assert(record(first+k)==expected[k]);
            first[k].~Handle();
        }
        for(unsigned z=0;z<4;++z) assert(refs[z].refcount==0);
    }
    printf("00770e80_TEST PASS 12288 frame and range cases\n");
    return 0;
}
