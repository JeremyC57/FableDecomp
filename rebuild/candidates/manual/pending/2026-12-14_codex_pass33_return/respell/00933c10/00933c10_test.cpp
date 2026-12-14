#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "engine/CBaseObjectPointer.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_MINION_MOTHER_PROTECT_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_MinionMotherProtectFamily.h"
#include "engine/CAIBrain.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NCreatureAI.h"


template<class T> union Image {
    double alignment;
    unsigned char data[sizeof(T)];
    T* get() { return reinterpret_cast<T*>(data); }
};
typedef CAIStateGroup_MinionMotherProtectFamily State;
static Image<State> state;
static Image<CThingAICreature> viewer;
static Image<CThingCreatureBase> enemies[3];
static Image<CAIBrain> brain;
static Image<CTCTargetingBase> targeting;
static CBaseObjectPointer refs[3];
static CThingCreatureBase* candidate;
static unsigned calls, checks;
static bool aware;

static void put(void* base, unsigned offset, const void* item) {
    memcpy(static_cast<unsigned char*>(base)+offset, &item, sizeof(item));
}
static CBaseObjectPointer* node(const void* ptr) {
    CBaseObjectPointer* out;
    memcpy(&out, static_cast<const unsigned char*>(ptr)+4, sizeof(out));
    return out;
}

#ifndef FABLE_TEST_POINTER_OWNERS
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {
    if (PData) --PData->refcount;
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    return PData ? PData->object : 0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    if (PData && PData->object == item) return;
    if (PData) --PData->refcount;
    PData = item ? node(item) : 0;
    if (PData) ++PData->refcount;
}
#endif

static CThingCreatureBase* __fastcall bestEnemy(const CTCTargetingBase* self) {
    assert(self == targeting.get() && !calls && !checks);
    ++calls;
    return candidate;
}
bool __fastcall NCreatureAI::IsAwareOfThing(const CThingAICreature* self, const CThing* target, bool flag) {
    assert(self == viewer.get() && calls == 1 && target && target == candidate && !flag);
    ++checks;
    return aware;
}
struct Component { int index; CTCBase* address; };
int main()
{
    void* methods[30]={0};
    methods[29]=(void*)&bestEnemy;
    put(targeting.data,0,methods);
    put(brain.data,0x18,viewer.get());
    put(state.data,4,brain.get());
    for (unsigned n=0;n<8192;++n) {
        unsigned original = n % 4, next = (n >> 2) % 4;
        aware = (n & 16) != 0;
        bool available = (n & 32) != 0;
        unsigned place=(n>>6)%8;
        unsigned count=place+1+((n>>9)%8);
        Component map[16];
        for (unsigned j=0;j<count;++j) {
            map[j].index = int(j) - int(place) + TCI_TARGETING;
            map[j].address = j == place ? targeting.get() : 0;
        }
        put(viewer.data,0x44,map);
        put(viewer.data,0x48,map+count);
        put(viewer.data,0x4c,map+count);
        unsigned mask = (n & 4096) ? ~0u : 0;
        if (available) mask |= 1u << TCI_TARGETING;
        else mask &= ~(1u << TCI_TARGETING);
        memcpy(viewer.data+0x20, &mask, sizeof(mask));
        for (unsigned k=0;k<3;++k) {
            refs[k].object = enemies[k].get();
            refs[k].refcount = 3 + (original == k);
            put(enemies[k].data,4,&refs[k]);
        }
        put(state.data,0x18,original<3 ? &refs[original] : 0);
        candidate = next<3 ? enemies[next].get() : 0;
        calls=checks=0;
        bool result = state.get()->State::IsRunnable();
        bool expected = available && candidate && aware;
        assert(result == expected);
        assert(calls == unsigned(available) && checks == unsigned(available && candidate));
        unsigned picked = expected ? next : original;
        assert(node(state.data+0x14) == (picked<3 ? &refs[picked] : 0));
        for (unsigned k=0;k<3;++k)
            assert(refs[k].refcount == 3u + unsigned(picked == k));
    }
    puts("00933c10_TEST PASS 8192 targeting, visibility, retention and reassignment cases");
}
