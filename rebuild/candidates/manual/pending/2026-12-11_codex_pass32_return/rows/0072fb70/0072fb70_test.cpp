// Back the genuine game interfaces used by FrameUpdate with controlled retail-layout fixtures.
#include <math.h>
#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_DUMMY_VILLAGER_HEADER_ONLY
#else
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY
#endif
#include "0072fb70.cpp"

#ifndef FABLE_TEST_LINK_SUBJECT
template<> bool FABLE_FASTCALL IS_THING_ALIVE(const CIntelligentPointer<CThingAICreature>& creature)
{
    if (creature.Get() != 0 && !creature.Get()->IsDead()) return true;
    return false;
}
#endif

struct Record { unsigned long Storage[128]; };
static Record Dummy, Parent, Village, Member, Home, Hero, Spawn, Marker[5], World, Clock;
static Record Physics, Camera, PlayerManager, Player, Definitions, ThingDef, CreatureDef;
static Record Nodes[7];
static void* PhysicsMethods[33];
static void* CameraMethods[7];
static void* DefinitionMethods[15];
static unsigned long MemberEntry[4];
static CDefClassBase::CSubDefInfo SubDef;
static unsigned long Seed;
static unsigned Frame, Allowed, NoSubDef, VillageDrop, SpawnMode, Failure;
static unsigned PermissionCalls, DefinitionCalls, SubDefCalls, RandomCalls, VillageCalls;
static unsigned VisibilityCalls, RayCalls, Created, Oriented, RequestedName;
static C3DVector CreatedAt;
const long Unscheduled=0x7fffffff;
template<class T> static T& at(void* base, unsigned offset)
{
    return *reinterpret_cast<T*>(static_cast<char*>(base) + offset);
}
template<class T> static T* as(Record& record) { return reinterpret_cast<T*>(&record); }
static void ensure(bool ok) { if (!ok) ++Failure; }

CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    return at<CBaseObject*>(const_cast<CBaseIntelligentPointer*>(this), 4);
}
bool CTCDummyVillager::CanBeRecreated() { ++PermissionCalls; return Allowed != 0; }
CWorld& CTCBase::GetWorld() const { return *as<CWorld>(World); }
unsigned long* CTCBase::GetPWorldSeed() const { return &Seed; }
bool __fastcall GFAssertFailed(const char*, const char*, const char*, unsigned long) { return false; }
long __fastcall CWorld::GetFrame() { return ::Frame; }
unsigned long __fastcall GFRandom(unsigned long range, unsigned long* seed)
{
    ++RandomCalls;
    ensure(seed == &Seed);
    return range ? *seed % range : 0;
}
const CGameDefinitionManager& CTCBase::GetDefinitionManager() const { return *as<CGameDefinitionManager>(Definitions); }
CGameDefinitionManager& __fastcall CGameDefinitionManager::Get() { return *as<CGameDefinitionManager>(Definitions); }
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) const
{
    ++DefinitionCalls; ensure(index == 53);
    CDefPointer<const CDefClassBase> result;
    at<void*>(&result, 0) = &ThingDef;
    ++at<long>(&ThingDef, 4);
    return result;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index)
{
    ++SubDefCalls; ensure(index == SubDef.DefIndex);
    CDefPointer<CDefClassBase> result;
    at<void*>(&result, 0) = &CreatureDef;
    ++at<long>(&CreatureDef, 4);
    return result;
}
CCharString::CCharString(const char* text, long length)
{
    ensure(length==-1);
    at<const char*>(this, 0) = text;
}
CCharString::~CCharString() {}
long CDefinitionManager::GetDefGlobalIndexFromName(const CCharString& key) const
{
    ++RequestedName;
    ensure(!strcmp(at<const char*>(const_cast<CCharString*>(&key),0), "GAZE_OUT_OF_BUILDING_MARKER"));
    return 107;
}
CPlayerManager& CTCBase::GetPlayerManager() { return *as<CPlayerManager>(PlayerManager); }
CPlayer& CPlayerManager::GetMainPlayer() { return *as<CPlayer>(Player); }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { return as<CThingPlayerCreature>(Hero); }
CTCVillage* CTCVillageMember::GetPVillage() const
{
    ++VillageCalls;
    return VillageDrop == VillageCalls ? 0 : as<CTCVillage>(Village);
}
const C3DVector& CThing::GetPos() const { return at<C3DVector>(const_cast<CThing*>(this), 0xa0); }
bool CThingFilter_IsNotBeingExclusivelyUsed::operator()(const CThing& thing) const
{
    return !at<bool>(const_cast<CThing*>(&thing), 0x98);
}
CThingAICreature* CTCDummyVillager::CreateVillager(CTCVillage& village, const C3DVector& pos, bool respawn)
{
    ++Created;
    ensure(&village == as<CTCVillage>(Village) && respawn);
    CreatedAt = pos;
    at<C3DVector>(&Spawn,0xa0) = pos;
    at<unsigned char>(&Spawn,0x91) = SpawnMode == 2;
    at<void*>(this,0x34) = SpawnMode ? &Spawn : 0;
    return SpawnMode ? as<CThingAICreature>(Spawn) : 0;
}
C3DVector& C3DVector::AccurateNormalise()
{
    float length=(float)sqrt(X*X+Y*Y+Z*Z);
    if (length) { X/=length; Y/=length; Z/=length; }
    return *this;
}
// Each dispatch records the original thiscall argument and return behavior.
struct VirtualServices {
    const CDefClassBase::CSubDefInfo* Lookup(const CCharString& name) const {
        ensure(!strcmp(at<const char*>(const_cast<CCharString*>(&name),0),"CCreatureDef"));
        return NoSubDef ? 0 : &SubDef;
    }
    bool Visible(const C3DVector& p) const { ++VisibilityCalls; return p.Y>0; }
    bool Ray(const C3DVector&) const { ++RayCalls; return true; }
    void Reset(const CRightHandedSet& set) {
        ++Oriented;
        const float* f=reinterpret_cast<const float*>(&set);
        ensure(f[0]==0 && f[1]==0 && f[2]==1 && f[3]==-1 && f[4]==0 && f[5]==0);
    }
};
template<class T> static void* entry(T method)
{
    typedef char SingleInheritance[sizeof(method)==sizeof(void*) ? 1 : -1];
    void* address=0; memcpy(&address,&method,sizeof(address)); return address;
}
static void initialise(unsigned mode)
{
    memset(&Dummy,0,sizeof(Dummy)); memset(&Parent,0,sizeof(Parent));
    Seed=(mode>>2)%9; Frame=10; Allowed=(mode&7)!=0;
    NoSubDef=((mode/7)%13)==0; SpawnMode=(mode/11)%3; VillageDrop=(mode/13)%9;
    // Village retrieval 2 is an unconditional dereference after the first positive result.
    if(VillageDrop==2) VillageDrop=0;
    PermissionCalls=DefinitionCalls=SubDefCalls=RandomCalls=VillageCalls=0;
    VisibilityCalls=RayCalls=Created=Oriented=RequestedName=0;
    at<void*>(&Dummy,4)=&Parent; at<long>(&Dummy,0xc)=53;
    at<unsigned char>(&Parent,0x24)=(mode%17)==0?0:8;
    MemberEntry[0]=0x23; MemberEntry[1]=(unsigned long)&Member;
    at<void*>(&Parent,0x44)=MemberEntry; at<void*>(&Parent,0x48)=MemberEntry+2;
    at<void*>(&Parent,0x4c)=MemberEntry+2;
    at<void*>(&Village,4)=&Home;
    at<void*>(&World,0x1c)=&Clock; at<long>(&Clock,0x14)=4; at<void*>(&World,0x34)=&Camera;
    at<void*>(&ThingDef,0)=DefinitionMethods; at<long>(&ThingDef,4)=1; at<void*>(&ThingDef,0x1c)=&Definitions;
    at<long>(&CreatureDef,4)=1;
    const unsigned wait=mode%5;
    at<long>(&CreatureDef,0xb8)= wait==1 ? 2:0;
    at<long>(&CreatureDef,0xbc)= wait==1 ? 5:0;
    at<long>(&CreatureDef,0xc0)= wait==2 ? 2:0;
    at<long>(&CreatureDef,0xc4)= wait==2 ? 5:0;
    at<void*>(&Physics,0)=PhysicsMethods; at<void*>(&Spawn,0x60)=&Physics;
    at<void*>(&Camera,0)=CameraMethods;
    at<C3DVector>(&Home,0xa0)=C3DVector(99,0,0);
    at<C3DVector>(&Hero,0xa0)=C3DVector(0,0,0);
    at<unsigned char>(&Spawn,0x91)=(mode%3)==1;
    at<void*>(&Dummy,0x34)=(mode%3)==2 ? 0 : &Spawn;
    at<long>(&Dummy,0x40)=(mode%4)==1 ? 3 : (mode%4)==2 ? 8 : Unscheduled;
    at<long>(&Dummy,0x44)=(mode%4)==3 ? 9 : Unscheduled;
    unsigned count=mode%7;
    at<void*>(&Village,0x70)=&Nodes[0];
    for(unsigned i=0;i<=count;++i) {
        at<void*>(&Nodes[i],0)=&Nodes[i==count?0:i+1];
        at<void*>(&Nodes[i],4)=&Nodes[i?i-1:count];
        if(i) at<void*>(&Nodes[i],12)=i==6 ? 0 : &Marker[i-1];
    }
    for(unsigned i=0;i<5;++i) {
        Record& marker=Marker[i];
        at<C3DVector>(&marker,0xa0)=C3DVector((float)(10-i), ((mode>>(i+3))&1)?2.0f:0.0f,0);
        at<unsigned char>(&marker,0x91)=((mode/(i+2))%9)==0;
        at<unsigned short>(&marker,0x8c)=((mode/(i+1))%11)==0?9:107;
        at<bool>(&marker,0x98)=((mode/(i+1))%13)==0;
    }
}
static void check(unsigned mode)
{
    initialise(mode);
    const bool dead=mode%3!=0;
    long day=at<long>(&Dummy,0x40),frame=at<long>(&Dummy,0x44);
    bool lookup=dead && Allowed && day==Unscheduled && frame==Unscheduled;
    if(lookup && !NoSubDef) {
        if(mode%5==1) day=4+2+Seed%3;
        else { day=4; frame=10+(mode%5==2 ? 2+Seed%3 : 0); }
    }
    bool due=dead && Allowed && (frame==Unscheduled ? day<=4 : frame<=10);
    bool search=due && mode%17!=0 && VillageDrop!=1;
    float best=99; bool found=false;
    unsigned visible=0;
    for(unsigned i=0;i<mode%7 && i<5;++i) {
        Record& marker=Marker[i];
        if(at<unsigned char>(&marker,0x91) || at<unsigned short>(&marker,0x8c)!=107 || at<bool>(&marker,0x98)) continue;
        ++visible;
        const C3DVector& p=at<C3DVector>(&marker,0xa0);
        if(p.Y<=0 && p.X<best) { found=true; best=p.X; }
    }
    bool created=search && (found ? VillageDrop!=3 : VillageDrop!=3 && VillageDrop!=4);
    as<CTCDummyVillager>(Dummy)->CTCDummyVillager::FrameUpdate();
    ensure(PermissionCalls==(unsigned)dead && DefinitionCalls==(unsigned)lookup);
    ensure(SubDefCalls==(unsigned)(lookup && !NoSubDef) && RandomCalls==SubDefCalls);
    ensure(at<long>(&Dummy,0x40)==day && at<long>(&Dummy,0x44)==frame);
    ensure(VisibilityCalls==(search?visible:0) && RayCalls==0 && RequestedName==(unsigned)search);
    ensure(Created==(unsigned)created && Oriented==(unsigned)(created && SpawnMode==1));
    if(created) ensure(CreatedAt.X==best && CreatedAt.Y==0 && CreatedAt.Z==0);
    ensure(at<long>(&ThingDef,4)==1 && at<long>(&CreatureDef,4)==1);
}
int main()
{
    DefinitionMethods[14]=entry(&VirtualServices::Lookup);
    CameraMethods[3]=entry(&VirtualServices::Visible); CameraMethods[6]=entry(&VirtualServices::Ray);
    PhysicsMethods[32]=entry(&VirtualServices::Reset); SubDef.DefIndex=107;
    for(unsigned i=0;i<8192;++i) {
        check(i);
        if(Failure) { printf("scenario %u failed (%u)\n",i,Failure); return 1; }
    }
    puts("8192 dummy-villager scenarios passed");
    puts("0072fb70_TEST PASS"); return 0;
}
