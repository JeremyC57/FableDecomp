#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?IsRunnable@CAIStateGroup_SitRoundCampfire@@UAE_NXZ
// Flags: /Os
// Fidelity: scaffolding, not retail. As in nearby GoToWell (00935C40), the object-pointer
// constructor and its compiler-generated deleting destructor use their size-optimized owner modes.
// The ordinary leaf and six other measured copies retain their speed-mode code.
#define FABLE_RETAIL_SIT_ROUND_CAMPFIRE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_CURFEW
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "engine/CThingObject.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "engine/CThingAICreature.h"
#include "fable_string.h"
#include "engine/CAIStateGroup_SitRoundCampfire.h"
#include "engine/CAIBrain.h"
#include "engine/CTCIdleScheduler.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/ThingAlive.h"

#else
#include "00939670.cpp"
#endif
template<class T> struct Image {
    unsigned words[(sizeof(T)+3)/4];
    T* ptr() { return reinterpret_cast<T*>(words); }
};
template<class T> static T& member(void* image,unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(image)+offset);
}
static Image<CAIStateGroup_SitRoundCampfire> state;
static Image<CThingAICreature> creature;
static Image<CAIBrain> brain;
static Image<CThingObject> oldFire,nearFire;
static Image<CTCVillageMember> villageMember;
static Image<CTCVillage> village;
static Image<CTCIdleScheduler> idle;
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static Component map[2];
static unsigned mask,errors,visits,queries,idles,searches,writes,temporaryDtors;
static void check(bool ok) { if (!ok) ++errors; }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++temporaryDtors; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* thing) {
    if (this==reinterpret_cast<CBaseIntelligentPointer*>(reinterpret_cast<char*>(state.ptr())+0x14)) {
        check(writes==0 ? !thing : reinterpret_cast<void*>(thing)==((mask&64)?nearFire.ptr():0));
        ++writes;
    }
    PData=reinterpret_cast<CBaseObjectPointer*>(thing);
}
bool CTCIdleScheduler::IsPreferredIdle(CAIStateGroupBase* group) {
    ++idles;
    check(this==idle.ptr() && group==state.ptr());
    return (mask&4)!=0;
}
CTCVillage* CTCVillageMember::GetPVillage() const {
    ++visits;
    check(this==villageMember.ptr());
    return (mask&16)?village.ptr():0;
}
bool CTCVillage::IsSociableTime() const {
    ++queries;
    check(this==village.ptr());
    return (mask&32)!=0;
}
CThingObject* CAIStateGroup_SitRoundCampfire::GetPNearCampfire() const {
    ++searches;
    check(this==state.ptr() && writes==1 && temporaryDtors==1);
    return (mask&64)?nearFire.ptr():0;
}
static void setBit(ETCInterfaceType key,bool enabled) {
    unsigned& word=member<unsigned>(creature.ptr(),0x20+4*(key/32));
    if (enabled) word|=1u<<(key%32); else word&=~(1u<<(key%32));
}
static void run(unsigned flags) {
    mask=flags;
    visits=queries=idles=searches=writes=temporaryDtors=0;
    setBit(TCI_BANDIT,(mask&1)!=0);
    setBit(TCI_IDLE_SCHEDULER,(mask&2)!=0);
    setBit(TCI_VILLAGE_MEMBER,(mask&8)!=0);
    member<CThingObject*>(state.ptr(),0x18)=oldFire.ptr();
    member<int>(state.ptr(),0x1c)=7;
    member<bool>(state.ptr(),0x20)=member<bool>(state.ptr(),0x21)=true;
    member<unsigned char>(nearFire.ptr(),0x91)=(mask&128)?1:0;
    const bool idleReached=!(mask&1) && (mask&2);
    const bool villageReached=!(mask&1) && (!(mask&2) || (mask&4)) && (mask&8);
    const bool timeReached=villageReached && (mask&16);
    const bool searchReached=!(mask&1) && (!(mask&2) || (mask&4)) && (!timeReached || (mask&32));
    bool result=state.ptr()->CAIStateGroup_SitRoundCampfire::IsRunnable();
    check(result==(searchReached && (mask&64) && !(mask&128)));
    check(idles==unsigned(idleReached) && queries==unsigned(timeReached));
    check(visits==unsigned(villageReached)+unsigned(timeReached));
    check(searches==unsigned(searchReached) && writes==2*unsigned(searchReached) && temporaryDtors==writes);
    check(member<int>(state.ptr(),0x1c)==(searchReached?-1:7));
    check(member<bool>(state.ptr(),0x20)==!searchReached && member<bool>(state.ptr(),0x21)==!searchReached);
    check(member<CThingObject*>(state.ptr(),0x18)==(searchReached?((mask&64)?nearFire.ptr():0):oldFire.ptr()));
}
int main() {
    member<CAIBrain*>(state.ptr(),4)=brain.ptr();
    member<CThingAICreature*>(brain.ptr(),0x18)=creature.ptr();
    map[0].first=TCI_VILLAGE_MEMBER; map[0].second=villageMember.ptr();
    map[1].first=TCI_IDLE_SCHEDULER; map[1].second=idle.ptr();
    member<Component*>(creature.ptr(),0x44)=map;
    member<Component*>(creature.ptr(),0x48)=map+2;
    for(unsigned i=0;i<256;++i) run(i);
    printf("256 cases, %u errors\n",errors);
    if(errors) return 1;
    puts("00939670_TEST PASS");
    return 0;
}
