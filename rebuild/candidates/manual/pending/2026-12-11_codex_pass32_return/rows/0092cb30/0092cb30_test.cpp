#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#define FABLE_RETAIL_SENSED_PASS23
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_GoToBed.h"

#else
#include "0092cb30.cpp"
#endif
// Simulate the engine images and exercise both real component searches on the native ABI.
class Probe : public CAIStateGroup_GoToBed {
public:
    bool observed() const { return CAIStateGroup_GoToBed::IsHeroTrespassingPerceived(); }
};
template<class T> static T& member(void* data,unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(data)+off);
}
template<class T> struct Image {
    unsigned words[(sizeof(T)+3)/4];
    T* ptr() { return reinterpret_cast<T*>(words); }
};
static Image<Probe> state;
static Image<CAIBrain> brain;
static Image<CThingPlayerCreature> hero;
static Image<CThingAICreature> npc;
static Image<CThingBuilding> home,work;
static Image<CPlayerManager> manager;
static Image<CPlayer> user;
static Image<CTCVolumeContainmentTracker> tracker;
static Image<CTCPerceiveThing> perceive;
static Image<CTCTrespassable> homePermission,workPermission;
typedef std::pair<ETCInterfaceType,CTCBase*> Component;
static Component heroMap, npcMap, homeMap, workMap;
static CThingPlayerCreature* controlled;
static unsigned errors,playerReads;
static void check(bool ok) { if(!ok) ++errors; }
CPlayerManager& CAIStateGroupBase::GetPlayerManager() const {
    check(this==state.ptr()); return *manager.ptr();
}
CPlayer& CPlayerManager::GetMainPlayer() { check(this==manager.ptr()); return *user.ptr(); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { check(this==user.ptr()); ++playerReads; return controlled; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
static void setComponent(void* thing,Component& record,ETCInterfaceType key,CTCBase* item,bool present)
{
    record.first=key; record.second=item;
    member<unsigned>(thing,0x20+4*(key/32))=present?(1u<<(key%32)):0;
    member<Component*>(thing,0x44)=&record;
    member<Component*>(thing,0x48)=&record+1;
}
static void run(unsigned mask,int location)
{
    controlled=(mask&1)?hero.ptr():0;
    member<unsigned char>(hero.ptr(),0x91)=(mask&2)?1:0;
    member<unsigned char>(home.ptr(),0x91)=(mask&8)?1:0;
    member<unsigned char>(work.ptr(),0x91)=(mask&16)?1:0;
    setComponent(hero.ptr(),heroMap,TCI_VOLUME_CONTAINMENT_TRACKER,tracker.ptr(),(mask&4)!=0);
    setComponent(home.ptr(),homeMap,TCI_TRESPASSABLE,homePermission.ptr(),(mask&32)!=0);
    setComponent(work.ptr(),workMap,TCI_TRESPASSABLE,workPermission.ptr(),(mask&64)!=0);
    setComponent(npc.ptr(),npcMap,TCI_PERCEIVE_THING,perceive.ptr(),(mask&128)!=0);
    member<bool>(perceive.ptr(),0x32)=(mask&256)!=0;
    member<bool>(homePermission.ptr(),12)=(mask&512)!=0;
    member<bool>(workPermission.ptr(),12)=(mask&1024)!=0;
    member<CThingBuilding*>(npc.ptr(),0x16c)=(mask&2048)?home.ptr():0;
    member<CThingBuilding*>(npc.ptr(),0x174)=(mask&4096)?work.ptr():0;
    member<CThing*>(tracker.ptr(),0x10)=location==1?home.ptr():location==2?work.ptr():0;
    bool eligible=(mask&1) && !(mask&2) && (mask&4) && (mask&128) && (mask&256);
    bool atHome=location==1 && (mask&2048) && !(mask&8) && (mask&32) && (mask&512);
    bool atWork=location==2 && (mask&4096) && !(mask&16) && (mask&64) && (mask&1024);
    playerReads=0;
    check(state.ptr()->observed()==(eligible && (atHome || atWork)));
    check(playerReads==1);
}
int main()
{
    member<CAIBrain*>(state.ptr(),4)=brain.ptr();
    member<CThingAICreature*>(brain.ptr(),0x18)=npc.ptr();
    for (unsigned mask=0;mask<8192;++mask)
        for(int location=0;location<3;++location) run(mask,location);
    if(errors) { printf("0092cb30_TEST FAIL %u\n",errors); return 1; }
    puts("0092cb30_TEST PASS"); return 0;
}
