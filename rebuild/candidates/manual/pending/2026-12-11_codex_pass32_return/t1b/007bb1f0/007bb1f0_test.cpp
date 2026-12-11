#ifdef FABLE_TEST_LINK_SUBJECT
#ifndef FABLE_TRESPASSER_TEST_MARKER
#define FABLE_TRESPASSER_TEST_MARKER "007bb1f0_TEST PASS"
#endif
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Packed retail members are addressed in the linked object with unaligned x86 loads.
struct Component { unsigned char bytes[128]; };
struct Thing { unsigned char bytes[192]; };
struct Pair { long key; void* value; };
static Component subject, tracker;
static Thing parent, dead;
static Pair parentInterfaces[1];
static unsigned long frame;
static int leaves, reads, sets, creates, destroys, clocks;

template<class T> static T& field(void* base, int offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(base) + offset);
}
extern "C" void __fastcall LinkedFrame(void*, void*);
extern "C" long __fastcall LinkedDeed(void*, void*, long);
extern "C" long FixtureFPS = 10;
extern "C" long __fastcall GetClock() { ++clocks; return frame; }
extern "C" void* __fastcall ReadItem(void* self, void*) { ++reads; return field<void*>(self,4); }
extern "C" void __fastcall SetItem(void* self, void*, void* item) { ++sets; field<void*>(self,4)=item; }
extern "C" void* __fastcall CreatePointer(void* self, void*) { ++creates; field<void*>(self,4)=0; return self; }
extern "C" void __fastcall DestroyPointer(void*, void*) { ++destroys; }
extern "C" void __fastcall Leave(void* self, void*) { assert(self==&subject); ++leaves; }
extern "C" void __cdecl Unexpected() { fputs("Unexpected external call\n",stderr); abort(); }

static unsigned long table[32];
static void reset() {
    memset(&subject,0,sizeof(subject));
    memset(&parent,0,sizeof(parent));
    memset(&tracker,0,sizeof(tracker));
    memset(&dead,0,sizeof(dead));
    reads=sets=creates=destroys=clocks=leaves=0;
    field<void*>(&subject,0)=table;
    table[0x70/4]=reinterpret_cast<unsigned long>(&Leave);
    field<void*>(&subject,4)=&parent;
    field<unsigned char>(&dead,0x91)=1;
    parentInterfaces[0].key=117;
    parentInterfaces[0].value=&tracker;
    field<Pair*>(&parent,0x44)=parentInterfaces;
    field<Pair*>(&parent,0x48)=parentInterfaces+1;
}
struct ScanNode { ScanNode* next; ScanNode* prev; void* value; };
struct ScanList { ScanNode* head; };
struct ScanResult { int count; void* items[4]; };
struct Creature { unsigned char bytes[0x190]; };
static ScanNode scanNodes[5];
static ScanList scanList;
static ScanResult scanResult;
static Creature creatures[4];
static void* filterBuilding;
extern "C" void __fastcall LinkedScan(void*,void*,void*,void*);
extern "C" const ScanList* __fastcall GetClassList(void* tools,void*) { assert(tools==&scanList); return &scanList; }
extern "C" void __fastcall Append(ScanResult* result,void*,void* pointer) {
    assert(result==&scanResult && result->count<4);
    result->items[result->count++]=field<void*>(pointer,4);
}
static unsigned long testSearch() {
    unsigned long cases=0;
    scanList.head=scanNodes;
    filterBuilding=&parent;
    for(int state=0;state<64;++state)
    for(int type=0;type<64;++type)
    for(int rel=0;rel<4;++rel) {
        const int length=(state+type+rel)%5;
        scanNodes[0].next=length ? &scanNodes[1] : scanNodes;
        scanNodes[0].prev=&scanNodes[length];
        void* expected[4];
        int count=0;
        for(int i=0;i<length;++i) {
            const int flags=(state+i)&63, mask=(type+i)&63, relation=(rel+i)&3;
            Creature& c=creatures[i];
            field<unsigned char>(&c,0x91)=static_cast<unsigned char>(flags);
            field<unsigned long>(&c,0x6c)=mask;
            field<void*>(&c,0x168+4)=relation&1 ? &parent : &dead;
            field<void*>(&c,0x170+4)=relation&2 ? &parent : &dead;
            ScanNode& node=scanNodes[i+1];
            node.prev=&scanNodes[i];
            node.next=i+1==length ? scanNodes : &scanNodes[i+2];
            node.value=&c;
            if((flags&45)==12 && (mask&31)==31 && relation)
                expected[count++]=&c;
        }
        scanResult.count=0;
        LinkedScan(&scanList,0,&filterBuilding,&scanResult);
        assert(scanResult.count==count);
        for(int j=0;j<count;++j) assert(scanResult.items[j]==expected[j]);
        ++cases;
    }
    return cases;
}

int main() {
    unsigned long cases=0;
    for(long index=-32;index<33;++index) {
        assert(LinkedDeed(&subject,0,index)==(index==0?10:index==1?11:index==2?2:0));
        ++cases;
    }
    assert(LinkedDeed(&subject,0,LONG_MIN)==0 && LinkedDeed(&subject,0,LONG_MAX)==0);
    cases+=2;
    for(unsigned long mask=1;mask;mask<<=1) {
        if(mask==0x200000) continue;
        reset();
        field<unsigned long>(&parent,0x2c)=mask;
        field<long>(&subject,0x1c)=3;
        Component before=subject;
        LinkedFrame(&subject,0);
        assert(!memcmp(&before,&subject,sizeof(subject)) && !leaves && !reads && !sets && !clocks);
        ++cases;
    }
    // Distinct and unchanged null/dead occupants. Exercise retirement at, below,
    // and beyond the 10-second threshold, including the frame counter wrapping.
    const unsigned long departures[]={0,13,0xfffffff0UL};
    const unsigned long ages[]={0,1,99,100,101,199,200,201,0xffffffffUL};
    for(int oldDead=0;oldDead<=1;++oldDead)
    for(int newDead=0;newDead<=1;++newDead)
    for(int index=-1;index<=3;++index)
    for(int start=0;start<3;++start)
    for(int age=0;age<9;++age) {
        reset();
        field<unsigned long>(&parent,0x2c)=0x200000UL;
        field<void*>(&subject,0x2d+4)=oldDead?&dead:0;
        field<void*>(&tracker,0xc+4)=newDead?&dead:0;
        field<long>(&subject,0x1c)=index;
        field<unsigned long>(&subject,0x28)=departures[start];
        frame=departures[start]+ages[age];
        LinkedFrame(&subject,0);
        const bool forget=index>0 && ages[age]>100;
        assert(field<long>(&subject,0x1c)==index-(forget?1:0));
        assert(field<unsigned long>(&subject,0x28)==departures[start]+(forget?100UL:0UL));
        assert(field<void*>(&subject,0x2d+4)==(newDead?&dead:0));
        assert(leaves==(oldDead!=newDead) && clocks==(index>0));
        assert(reads>0 && sets==2 && creates==1 && destroys==1);
        ++cases;
    }
    cases+=testSearch();
    printf("%lu optimized object cases\n",cases);
    puts(FABLE_TRESPASSER_TEST_MARKER);
}

#pragma comment(linker, "/alternatename:@LinkedFrame@8=?FrameUpdate@CTCTrespasser@@UAEXXZ")
#pragma comment(linker, "/alternatename:@LinkedDeed@12=?GetDeedType@CTCTrespasser@@ABE?AW4EOpinionDeedType@@J@Z")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_FixtureFPS")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@DestroyPointer@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@ReadItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@CreatePointer@8")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@GetClock@0")
#pragma comment(linker, "/alternatename:?SeeIfAnyOccupantsKnowAboutDeed@CTCTrespasser@@AAE_NJW4EOpinionDeedType@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PostDeed@CTCHeroOpinionDeedLog@@QAEJW4EOpinionDeedType@@ABVC3DVector@@PBVCThing@@PAVCThingAICreature@@W4EOpinionPostDeedType@@_N5PBVCFaction@@5J@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?AttachOpinionSource@COpinionReactionManager@@QBE_NAAVCThing@@ABVCCharString@@PAPAVCTCOpinionSource@@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=_Unexpected")

#pragma comment(linker, "/alternatename:@LinkedScan@16=??$GetAllThings@VCThingAICreature@@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@VCThingFilter_HasBuildingAsHomeOrWork@@@CThingSearchTools@@QBEXABVCThingFilter_HasBuildingAsHomeOrWork@@AAV?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@Z")
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@GetClassList@8")
#pragma comment(linker, "/alternatename:?push_back@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThingAICreature@@@@@Z=@Append@12")

#else
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>

struct C3DVector { float X,Y,Z; };
struct CThing;
struct CThingAICreature {};
struct CTCVolumeContainmentTracker {
    CThing* Inside;
    CThing* GetPThingInside() const { return Inside; }
};
struct CTCTrespassable {
    bool Trespassable,IsBeingTrespassedIn;
    bool GetTrespassable() const { return Trespassable; }
    bool GetIsBeingTrespassedIn() const { return IsBeingTrespassedIn; }
    void SetIsBeingTrespassedIn(bool value) { IsBeingTrespassedIn=value; }
};
enum ETCInterfaceType { TCI_SHOP=0x53 };
enum EOpinionDeedType { OPINION_DEED_TYPE_NONE=0, OPINION_DEED_TYPE_CRIME_TRESPASS_FIRST=10, OPINION_DEED_TYPE_CRIME_TRESPASS_SECOND=11, OPINION_DEED_TYPE_CRIME_TRESPASS_THIRD=2, OPINION_DEED_TYPE_INDOORS_GREETING=77 };
enum EOpinionPostDeedType { OPINION_POST_DEED_TYPE_WITNESSES=2 };
struct Deed {
    EOpinionDeedType Type;
    const CThing* Building;
    bool Private;
};
struct CTCHeroOpinionDeedLog {
    std::vector<Deed> Calls;
    long PostDeed(EOpinionDeedType type,const C3DVector& pos,CThing* building,int related,
                  EOpinionPostDeedType mode,bool private_post,bool notify,int category,
                  bool ignore,int reason)
    {
        assert(pos.X==1 && pos.Y==2 && pos.Z==3 && related==0);
        assert(mode==OPINION_POST_DEED_TYPE_WITNESSES && notify && category==0 && !ignore && reason==0);
        assert((type!=OPINION_DEED_TYPE_INDOORS_GREETING)==private_post);
        assert(private_post==(building!=0));
        Deed deed={type,building,private_post};
        Calls.push_back(deed);
        return 100+Calls.size();
    }
};
struct CThing {
    bool Alive,HasTrespassComponent,HasTracker,HasDeedLog,HasLocalTracking;
    unsigned LocalTrackingQueries;
    CTCTrespassable Trespass;
    CTCVolumeContainmentTracker Tracker;
    CTCHeroOpinionDeedLog DeedLog;
    CThing(bool alive=true,bool has_trespass=false,bool private_building=false):
        Alive(alive),HasTrespassComponent(has_trespass),HasTracker(false),HasDeedLog(false),
        HasLocalTracking(false),LocalTrackingQueries(0)
    {
        Trespass.Trespassable=private_building;
        Trespass.IsBeingTrespassedIn=false;
        Tracker.Inside=0;
    }
    bool GetTC(CTCTrespassable** component)
    {
        if (HasTrespassComponent) *component=&Trespass;
        return HasTrespassComponent;
    }
    bool GetTC(CTCVolumeContainmentTracker** component)
    {
        if (HasTracker) *component=&Tracker;
        return HasTracker;
    }
    bool GetTC(CTCHeroOpinionDeedLog** component)
    {
        if (HasDeedLog) *component=&DeedLog;
        return HasDeedLog;
    }
    bool IsDead() const { return !Alive; }
    bool HasTC(ETCInterfaceType type)
    {
        assert(type==TCI_SHOP);
        ++LocalTrackingQueries;
        return HasLocalTracking;
    }
    C3DVector GetPos() const { C3DVector pos={1,2,3}; return pos; }
};
template<class T> class CIntelligentPointer {
    T* Pointer;
public:
    explicit CIntelligentPointer(T* pointer=0):Pointer(pointer) {}
    T* Get() const { return Pointer; }
    T* operator->() const { return Pointer; }
};
static bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& ref)
{
    return ref.Get() && !ref->IsDead();
}
bool operator!=(const CThing* left,const CIntelligentPointer<CThing>& right) { return left!=right.Get(); }
static bool IS_THING_ALIVE(const CThing* thing) { return thing && !thing->IsDead(); }
struct CThingFilter_HasBuildingAsHomeOrWork {
    explicit CThingFilter_HasBuildingAsHomeOrWork(const CThing& building):Building(&building) {}
    const CThing* Building;
};
struct CThingSearchTools {
    unsigned Calls;
    const CThing* Building;
    CThingAICreature Occupant;
    CThingSearchTools():Calls(0),Building(0) {}
    template<class T> void GetAllThings(const CThingFilter_HasBuildingAsHomeOrWork& filter,std::vector<T*>& results)
    {
        assert(filter.Building->Trespass.IsBeingTrespassedIn);
        ++Calls;
        Building=filter.Building;
        results.push_back(&Occupant);
    }
};
static CThingSearchTools Search;
static CThingSearchTools& PeekThingSearchTools() { return Search; }
struct COpinionReactionManager {
    mutable unsigned Calls;
    mutable CThing* Parent;
    COpinionReactionManager():Calls(0),Parent(0) {}
    bool AttachOpinionSource(CThing& parent,const char* source,int flags) const
    {
        assert(std::strcmp(source,"OPINION_SOURCE_TRESPASSER")==0 && flags==0);
        ++Calls;
        Parent=&parent;
        return true;
    }
};
struct CWorld {
    static unsigned long Frame;
    COpinionReactionManager Opinions;
    static unsigned long GetFrame() { return Frame; }
    static long GetFramesPerSecond() { return 10; }
    COpinionReactionManager& GetOpinionReactionManager() { return Opinions; }
};
unsigned long CWorld::Frame=0;
static CWorld World;
static CWorld& GetWorld() { return World; }
struct CTCTrespasser {
    CThing& ParentThing;
    CThing& GetParentThing() { return ParentThing; }
    CIntelligentPointer<CThing> TrespassingThing;
    std::vector<CThingAICreature*> OccupantsOfCurrentTrespassingThing;
    unsigned long FrameSomeoneWasInformedOfLastDeed,FramePlayerLeft;
    bool AttachedOpinionSource;
    long InsideBuildingNotTrespassingDeedHandle,CurrentDeedHandleIndex,
         OccupantsKnowOfDeedHandleIndex,DeedHandles[3];
    unsigned Leaves,KnowledgeQueries;
    bool OccupantsKnow;
    explicit CTCTrespasser(CThing& parent):ParentThing(parent),FrameSomeoneWasInformedOfLastDeed(0),
        FramePlayerLeft(0),AttachedOpinionSource(false),InsideBuildingNotTrespassingDeedHandle(-1),
        CurrentDeedHandleIndex(0),OccupantsKnowOfDeedHandleIndex(-1),Leaves(0),KnowledgeQueries(0),
        OccupantsKnow(false)
    {
        for (unsigned i=0; i<3; ++i) DeedHandles[i]=-1;
    }
    void LeavingRegion() { ++Leaves; }
    EOpinionDeedType GetDeedType(long index) const;
    bool SeeIfAnyOccupantsKnowAboutDeed(long index,EOpinionDeedType deed)
    {
        assert(index==CurrentDeedHandleIndex-1 && deed==GetDeedType(index));
        ++KnowledgeQueries;
        return OccupantsKnow;
    }
    void FrameUpdate();
};

EOpinionDeedType CTCTrespasser::GetDeedType(long index) const
{
    switch (index) {
    case 0: return OPINION_DEED_TYPE_CRIME_TRESPASS_FIRST;
    case 1: return OPINION_DEED_TYPE_CRIME_TRESPASS_SECOND;
    case 2: return OPINION_DEED_TYPE_CRIME_TRESPASS_THIRD;
    }
    return OPINION_DEED_TYPE_NONE;
}

void CTCTrespasser::FrameUpdate()
{
    CTCVolumeContainmentTracker* ptc_volume_containment_tracker = 0;
    if (!ParentThing.GetTC(&ptc_volume_containment_tracker))
        return;
    CThing* thing_in = ptc_volume_containment_tracker->GetPThingInside();
    CTCTrespassable* trespassable = 0;
    bool state_changed = thing_in != TrespassingThing || (IS_THING_ALIVE(thing_in) && thing_in->GetTC(&trespassable)
                        && trespassable->GetTrespassable() && !trespassable->GetIsBeingTrespassedIn());
    if (state_changed) {
        LeavingRegion();
        CTCTrespassable* ptc_trespassable = 0;
        if (IS_THING_ALIVE(thing_in) && thing_in->GetTC(&ptc_trespassable)) {
            if (ptc_trespassable->GetTrespassable()) {
                ptc_trespassable->SetIsBeingTrespassedIn(true);
                PeekThingSearchTools().GetAllThings<CThingAICreature>
                    (CThingFilter_HasBuildingAsHomeOrWork(*thing_in), OccupantsOfCurrentTrespassingThing);
                FrameSomeoneWasInformedOfLastDeed = 0;
                AttachedOpinionSource = GetWorld().GetOpinionReactionManager().AttachOpinionSource(GetParentThing(), "OPINION_SOURCE_TRESPASSER", 0);
            } else {
#ifdef _DEBUG
                assert(InsideBuildingNotTrespassingDeedHandle == -1 && "A neutral trespass deed was posted but not removed before re-traspassing occured");
#endif
                CTCHeroOpinionDeedLog* ptc_deed_log = 0;
                if (ParentThing.GetTC(&ptc_deed_log))
                    InsideBuildingNotTrespassingDeedHandle = ptc_deed_log->PostDeed(
                        OPINION_DEED_TYPE_INDOORS_GREETING, GetParentThing().GetPos(), 0, 0, OPINION_POST_DEED_TYPE_WITNESSES, false, true, 0, false, 0);
            }
        }
    }
    TrespassingThing = CIntelligentPointer<CThing>(thing_in);
    CTCTrespassable* ptc_trespassable = 0;
    if (IS_THING_ALIVE(TrespassingThing) && TrespassingThing->GetTC(&ptc_trespassable) && ptc_trespassable->GetIsBeingTrespassedIn()) {
        long last_deed_handle_index = CurrentDeedHandleIndex - 1;
        bool there_is_no_last_deed = last_deed_handle_index < 0 || DeedHandles[last_deed_handle_index] == -1;
        if (CurrentDeedHandleIndex < 3) {
            if (!there_is_no_last_deed && OccupantsKnowOfDeedHandleIndex != last_deed_handle_index &&
                !SeeIfAnyOccupantsKnowAboutDeed(last_deed_handle_index, GetDeedType(last_deed_handle_index))) {
                if (TrespassingThing->HasTC(TCI_SHOP))
                    CurrentDeedHandleIndex = 3;
            } else if ((unsigned long)CWorld::GetFrame() - FrameSomeoneWasInformedOfLastDeed > (unsigned long)(CWorld::GetFramesPerSecond() * 5))
                ++CurrentDeedHandleIndex;
        }
        CTCHeroOpinionDeedLog* ptc_deed_log = 0;
        if (ParentThing.GetTC(&ptc_deed_log)) {
            for (long c1 = 0; c1 < CurrentDeedHandleIndex && c1 < 3; ++c1) {
                if (DeedHandles[c1] == -1)
                    DeedHandles[c1] = ptc_deed_log->PostDeed(GetDeedType(c1), ParentThing.GetPos(),
                         ptc_volume_containment_tracker->GetPThingInside(), 0, OPINION_POST_DEED_TYPE_WITNESSES, true, true, 0, false, 0);
            }
        }
    }
    if (!IS_THING_ALIVE(TrespassingThing) && CurrentDeedHandleIndex > 0) {
        long frames_between_forgetting_posting_deeds = CWorld::GetFramesPerSecond() * 10;
        if ((unsigned long)CWorld::GetFrame() - FramePlayerLeft > (unsigned long)frames_between_forgetting_posting_deeds) {
            --CurrentDeedHandleIndex;
            FramePlayerLeft += frames_between_forgetting_posting_deeds;
        }
    }
}

static void Advance(CTCTrespasser& trespasser,CThing* building,unsigned long frame)
{
    trespasser.ParentThing.Tracker.Inside=building;
    CWorld::Frame=frame;
    trespasser.FrameUpdate();
}

int main()
{
    CThing parent;
    CThing private_building(true,true,true), public_building(true,true,false);
    CThing absent_interface, dead_building(false,true,true);
    CTCTrespasser trespasser(parent);
    parent.HasDeedLog=true;
    Advance(trespasser,&private_building,60);
    assert(trespasser.Leaves==0 && !trespasser.TrespassingThing.Get());

    parent.HasTracker=true;
    Advance(trespasser,&absent_interface,60);
    assert(trespasser.Leaves==1 && Search.Calls==0);
    Advance(trespasser,&dead_building,60);
    assert(trespasser.Leaves==2 && !dead_building.Trespass.IsBeingTrespassedIn);
    Advance(trespasser,&public_building,60);
    assert(trespasser.Leaves==3 && parent.DeedLog.Calls.size()==1);
    assert(parent.DeedLog.Calls[0].Type==OPINION_DEED_TYPE_INDOORS_GREETING && trespasser.InsideBuildingNotTrespassingDeedHandle==101);
    Advance(trespasser,&public_building,61);
    assert(trespasser.Leaves==3 && parent.DeedLog.Calls.size()==1);

    parent.HasDeedLog=false;
    trespasser.FrameSomeoneWasInformedOfLastDeed=40;
    Advance(trespasser,&private_building,50);
    assert(trespasser.Leaves==4 && Search.Calls==1 && Search.Building==&private_building);
    assert(World.Opinions.Calls==1 && World.Opinions.Parent==&parent && trespasser.AttachedOpinionSource);
    assert(trespasser.TrespassingThing.Get()==&private_building && private_building.Trespass.IsBeingTrespassedIn);
    assert(trespasser.FrameSomeoneWasInformedOfLastDeed==0 && trespasser.CurrentDeedHandleIndex==0);
    assert(trespasser.OccupantsOfCurrentTrespassingThing.size()==1);
    Advance(trespasser,&private_building,51);
    assert(trespasser.CurrentDeedHandleIndex==1 && trespasser.DeedHandles[0]==-1);

    parent.HasDeedLog=true;
    Advance(trespasser,&private_building,52);
    assert(trespasser.CurrentDeedHandleIndex==2 && parent.DeedLog.Calls.size()==3);
    assert(parent.DeedLog.Calls[1].Type==OPINION_DEED_TYPE_CRIME_TRESPASS_FIRST && parent.DeedLog.Calls[2].Type==OPINION_DEED_TYPE_CRIME_TRESPASS_SECOND);
    assert(parent.DeedLog.Calls[1].Building==&private_building && parent.DeedLog.Calls[2].Building==&private_building);
    Advance(trespasser,&private_building,53);
    assert(trespasser.CurrentDeedHandleIndex==2 && trespasser.KnowledgeQueries==1);
    assert(private_building.LocalTrackingQueries==1 && parent.DeedLog.Calls.size()==3);
    trespasser.OccupantsKnow=true;
    Advance(trespasser,&private_building,53);
    assert(trespasser.CurrentDeedHandleIndex==3 && trespasser.KnowledgeQueries==2);
    assert(parent.DeedLog.Calls.size()==4 && parent.DeedLog.Calls[3].Type==OPINION_DEED_TYPE_CRIME_TRESPASS_THIRD);
    Advance(trespasser,&private_building,80);
    assert(trespasser.CurrentDeedHandleIndex==3 && parent.DeedLog.Calls.size()==4);

    Advance(trespasser,0,100);
    assert(trespasser.CurrentDeedHandleIndex==3 && !trespasser.TrespassingThing.Get());
    Advance(trespasser,0,101);
    assert(trespasser.CurrentDeedHandleIndex==2 && trespasser.FramePlayerLeft==100);
    Advance(trespasser,0,201);
    assert(trespasser.CurrentDeedHandleIndex==1 && trespasser.FramePlayerLeft==200);
    trespasser.OccupantsKnow=false;
    private_building.HasLocalTracking=true;
    Advance(trespasser,&private_building,203);
    assert(trespasser.CurrentDeedHandleIndex==3 && private_building.LocalTrackingQueries==2);
    assert(parent.DeedLog.Calls.size()==4);

    CTCTrespasser resume(parent);
    resume.TrespassingThing=CIntelligentPointer<CThing>(&private_building);
    private_building.Trespass.IsBeingTrespassedIn=false;
    const unsigned searches_before_resume=Search.Calls;
    Advance(resume,&private_building,30);
    assert(resume.Leaves==1 && private_building.Trespass.IsBeingTrespassedIn);
    assert(Search.Calls==searches_before_resume+1);
    resume.CurrentDeedHandleIndex=1;
    resume.DeedHandles[0]=135;
    resume.OccupantsKnowOfDeedHandleIndex=0;
    Advance(resume,&private_building,60);
    assert(resume.KnowledgeQueries==0 && resume.CurrentDeedHandleIndex==2);
    Advance(resume,&dead_building,101);
    assert(resume.CurrentDeedHandleIndex==1 && resume.FramePlayerLeft==100);
    std::puts("007bb1f0_TEST PASS");
    return 0;
}

#endif
