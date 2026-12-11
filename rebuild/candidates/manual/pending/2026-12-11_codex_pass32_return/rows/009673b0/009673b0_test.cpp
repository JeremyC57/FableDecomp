#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?OnReplace@CAIStateGroup_TavernServer@@MAEXXZ
// Flags: /Os
// Fidelity: scaffolding, not retail. The object pointer constructor and scalar deleting
// destructor use their size-mode owners, as in GoToWell. The building pointer uses speed mode.
#define FABLE_RETAIL_WELL_POINTER_CTOR_OWNER_PASS29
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
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_TAVERN_SERVER_REPLACE_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER
#define FABLE_RETAIL_CAISTATEGROUP_TAVERNSERVER_METHODS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SETPUSHABLEBYHERO
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "engine/CThingObject.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#endif
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBuilding.h"
#include "engine/CAIStateGroup_TavernServer.h"
#include "engine/CAIBrain.h"
#include "engine/CTCCarryable.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCTavernJug.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/ThingAlive.h"

#else
#include "009673b0.cpp"
#endif
class StateProbe : public CAIStateGroup_TavernServer {
public: void run() { CAIStateGroup_TavernServer::OnReplace(); }
};
template<class T> struct Image {
    unsigned words[(sizeof(T)+3)/4];
    T* ptr() { return reinterpret_cast<T*>(words); }
};
template<class T> static T& member(void* image,unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(image)+off);
}
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static Image<StateProbe> state;
static Image<CAIBrain> brain;
static Image<CThingAICreature> server;
static Image<CThingObject> held,carried;
static Image<CTCCarryable> carryable;
static Image<CTCCarrying> carrying;
static Image<CTCCreatureModeManager> manager;
static Image<CTCTavernJug> tavernJug;
static Component heldMap,carriedMap,serverMap[2];
static unsigned mask,errors,checks,slots,reads,removes,replaces,modes,cleans,writes,dtors;
static long activeSlot;
static unsigned fieldOrder[]={0x14,0x1c,0x24,0x34,0x2c};
static void check(bool ok) { if(!ok) ++errors; }
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++dtors; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) {
    for(unsigned i=0;i<5;++i) {
        if(reinterpret_cast<char*>(this)==reinterpret_cast<char*>(state.ptr())+fieldOrder[i]) {
            check(!p && writes==i && cleans==2);
            ++writes;
        }
    }
    PData=reinterpret_cast<CBaseObjectPointer*>(p);
}
bool CAIStateGroup_TavernServer::IsCarryingJug() { ++checks;check(this==state.ptr());return (mask&1)!=0; }
long CTCCarryable::GetCarrySlotActive() const {
    ++slots;check(this==carryable.ptr());return activeSlot;
}
CThing* CTCCarrying::GetThingInCarrySlot(long slot) const {
    ++reads;check(slot==activeSlot && this==carrying.ptr());return (mask&32)?carried.ptr():0;
}
CThing* CTCCarrying::RemoveThingInCarrySlot(long slot,bool immediately) {
    ++removes;check(slot==activeSlot && this==carrying.ptr() && !immediately);return carried.ptr();
}
void CTCTavernJug::ReplaceJug() { ++replaces;check(removes==1 && this==tavernJug.ptr() && !OnBar); }
void CTCCreatureModeManager::RemoveMode(unsigned long mode) {
    check(this==manager.ptr() && mode==(modes?NCreatureMode::MODE_SERVE_CUSTOMER:NCreatureMode::MODE_HOLD_JUG));++modes;
}
void CAIStateGroup_TavernServer::FreeServingPoint() { check(this==state.ptr() && cleans==0);++cleans; }
void CAIStateGroup_TavernServer::FreeBarPoint() { check(this==state.ptr() && cleans==1);++cleans; }
void CAIStateGroupBase::SetPushableByHero(bool pushable) {
    check(this==state.ptr() && pushable && cleans==2 && writes==5 && dtors==5);++cleans;
}
static void setBit(void* obj,ETCInterfaceType key,bool set) {
    unsigned& bits=member<unsigned>(obj,0x20+4*(key/32));
    if(set) bits|=1u<<(key%32); else bits&=~(1u<<(key%32));
}
static void install(void* owner,Component* p,unsigned count) {
    member<Component*>(owner,0x44)=p;member<Component*>(owner,0x48)=p+count;
}
static void run(unsigned flags,long slot) {
    mask=flags;activeSlot=slot;
    checks=slots=reads=removes=replaces=modes=cleans=writes=dtors=0;
    for(unsigned i=0;i<5;++i) member<void*>(state.ptr(),fieldOrder[i]+4)=held.ptr();
    member<CThingObject*>(state.ptr(),0x18)=(mask&2)?held.ptr():0;
    member<unsigned char>(held.ptr(),0x91)=(mask&4)?1:0;
    member<unsigned char>(carried.ptr(),0x91)=(mask&64)?1:0;
    tavernJug.ptr()->OnBar=false;
    setBit(held.ptr(),TCI_CARRYABLE,(mask&8)!=0);
    setBit(server.ptr(),TCI_CARRYING,(mask&16)!=0);
    setBit(carried.ptr(),TCI_TAVERN_JUG,(mask&128)!=0);
    state.ptr()->run();
    bool gotSlot=(mask&1) && (mask&2) && !(mask&4) && (mask&8);
    bool read=gotSlot && (mask&16);
    bool removed=read && (mask&32) && !(mask&64);
    bool replaced=removed && (mask&128);
    check(checks==1 && slots==unsigned(gotSlot) && reads==unsigned(read));
    check(removes==unsigned(removed) && replaces==unsigned(replaced) && tavernJug.ptr()->OnBar==replaced);
    check(modes==((mask&1)?2u:0u) && cleans==3 && writes==5 && dtors==5);
    for(unsigned i=0;i<5;++i) check(!member<void*>(state.ptr(),fieldOrder[i]+4));
}
int main() {
    member<CAIBrain*>(state.ptr(),4)=brain.ptr();
    member<CThingAICreature*>(brain.ptr(),0x18)=server.ptr();
    heldMap.first=TCI_CARRYABLE;heldMap.second=carryable.ptr();
    carriedMap.first=TCI_TAVERN_JUG;carriedMap.second=tavernJug.ptr();
    serverMap[0].first=CTCCreatureModeManager::StatGetInterfaceType();serverMap[0].second=manager.ptr();
    serverMap[1].first=TCI_CARRYING;serverMap[1].second=carrying.ptr();
    install(server.ptr(),serverMap,2);install(held.ptr(),&heldMap,1);install(carried.ptr(),&carriedMap,1);
    setBit(server.ptr(),serverMap[0].first,true);
    for(unsigned i=0;i<256;++i) { run(i,2);run(i,93); }
    printf("512 cases, %u errors\n",errors);
    if(errors) return 1;
    puts("009673b0_TEST PASS");return 0;
}
