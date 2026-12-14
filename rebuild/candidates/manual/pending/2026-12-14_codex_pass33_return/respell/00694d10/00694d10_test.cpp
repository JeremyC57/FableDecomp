#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_UPDATE_ACTION_ANIMATION_PASS29
#define FABLE_RETAIL_CTHING_PEEKWORLD_FRIEND_CREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_UPDATEANIM
#define FABLE_RETAIL_CCREATUREACTIONBASE_PEEKWORLD
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_SETASFINISHED
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
#define FABLE_RETAIL_CANIMINIT_STRAFE_CALLED_PASS24
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CWORLD_MESH_BANK
#define FABLE_RETAIL_CWORLD_PEEKMESHBANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_C3DANIMATIONINFO_LOADING
#define FABLE_RETAIL_CANIMATIONENTRY
#define FABLE_RETAIL_CANIMATIONENTRY_GETFLAGS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CAnimationEntry.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimSet.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"


#include <stdio.h>
#include <string.h>

template<class T> union Image {
    double align;
    unsigned char bytes[sizeof(T)];
    T* reset() { memset(bytes,0,sizeof bytes); return reinterpret_cast<T*>(bytes); }
    template<class V> void put(unsigned off,V value) { memcpy(bytes+off,&value,sizeof value); }
};
static Image<CThingCreatureBase> creatureData;
static Image<CCreatureActionBase> ownerData;
static Image<CAnimationEntry> entryData;
static Image<CTCAnimationComplex> controllerData;
static Image<CAnimateThing> animatorData;
static CThingCreatureBase* creature;
static CCreatureActionBase* owner;
static CAnimateThing* animator;
static CTCAnimationComplex* controller;
static unsigned combo,move,steps,removals,failures,reads;
static long expected;
static void check(bool b) { if(!b) ++failures; }
static const long types[]={0x24,0x25,0x1f,0x23};

struct Movement {
    bool query() const {
        check((const void*)this==owner && steps++==1);
        return move!=0;
    }
    void begin() {
        check((void*)this==owner && steps++==2);
    }
};
template<class T> static void slot(void** table,int id,T method) {
    typedef char SinglePointer[sizeof(T)==sizeof(void*)?1:-1];
    memcpy(table+id,&method,sizeof(SinglePointer)*sizeof(void*));
}
inline CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    check(reinterpret_cast<const unsigned char*>(this)==ownerData.bytes+8);
    ++reads;
    return creature;
}
inline bool CThingCreatureBase::IsAnimCombinationAnim(long index) const {
    check(this==creature && expected==index && reads==1);
    return combo!=0;
}
#ifndef TEST_ANIMATION_GETTER
inline CAnimateThing& CTCAnimationComplex::GetAnimation() {
    check(this==controller);
    return *animator;
}
#endif
inline void CAnimateThing::RemoveCombinationAnimsOfType(long type) {
    check(this==animator && removals<4 && types[removals]==type);
    ++removals;
}
inline void CCreatureActionBase::UpdateActionAnimation() {
    check(this==owner && steps++==0 && ownerData.bytes[0x63] && ownerData.bytes[0x61]);
}
template<class T> static void require(T member) { check(member!=0); }
int main() {
    require(&CBaseIntelligentPointer::GetPItem);
    require(&CThingCreatureBase::IsAnimCombinationAnim);
    require(&CTCAnimationComplex::GetAnimation);
    require(&CAnimateThing::RemoveCombinationAnimsOfType);
    require(&CCreatureActionBase::UpdateActionAnimation);
    void* vt[62]={0};
    slot(vt,57,&Movement::query);
    slot(vt,61,&Movement::begin);
    for(unsigned seed=0;seed<4096;++seed) {
        owner=ownerData.reset();
        creature=creatureData.reset();
        animator=animatorData.reset();
        controller=controllerData.reset();
        controllerData.put(12,animator);
        CAnimationEntry* entry=entryData.reset();
        expected=(long)seed-2048;
        entryData.put(0,expected);
        ownerData.put(0,vt);
        ownerData.bytes[0x61]=1;
        if(seed&1) ownerData.put(0x74,entry);
        combo=seed&2;
        if(seed&4) creatureData.bytes[0x2b]=4;
        move=seed&8;
        typedef std::pair<ETCInterfaceType,CTCBase*> Component;
        Component pair;
        pair.first=TCI_ANIMATION;
        pair.second=controller;
        creatureData.put(0x44,&pair);
        creatureData.put(0x48,&pair+1);
        creatureData.put(0x4c,&pair+1);
        steps=removals=reads=0;
        owner->CCreatureActionBase::Initialise();
        check(steps==(move?3U:2U) && !ownerData.bytes[0x61] && ownerData.bytes[0x63]==1);
        check(reads==((seed&1)?(combo?1U:2U):0U));
        check(removals==((seed&7)==5?4U:0U));
    }
    if(failures) { printf("%u failures\n",failures); return 1; }
    puts("00694d10_TEST PASS 4096 initialisation paths");
    return 0;
}
