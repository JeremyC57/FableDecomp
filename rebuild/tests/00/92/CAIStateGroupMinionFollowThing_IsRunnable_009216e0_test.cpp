// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT) instead of Codex's file name "009216e0.cpp"; no linker pragma.
// (1) Codex aliased IsRunnable into vtable slot 11 and reached it virtually; FollowTest::Evaluate now calls it with a qualified
//     (non-virtual) call, and the slot stays empty.
// (2) Codex linked its own string runtime (FollowText / LiveFollowStrings over the CCharString owners). The repo test links only the
//     test and the row, so the test defines models of the row's CCharString callees (R-HOSTMODEL): CCharString(const char*, long)
//     0x0099EBF0, the copy constructor and ~CCharString, with the live-string count the cases check, and FollowText /
//     LiveFollowStrings as test functions (as in the landed-bound 0x007E0F20 port), and CAIStateGroupBase::GetPlayerManager 0x008FCF90
//     over the fixture brain. Codex's other models and its cases are unchanged.
#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_MINION_FOLLOW_UPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_REGIONLOAD
#define FABLE_RETAIL_CTHINGAICREATURE_REGIONLOAD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_GFGET2DDISTANCESQUARED
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_DISTANCE_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CVECTORMAP_ORIGINAL_FIND
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/GFRandom.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

#include "engine/CTCFollowed.h"
#include "engine/CTCRegionFollower.h"
#include "engine/C2DVector.h"
#include "engine/GFSqr.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_MinionFollowThing.h"

#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"

#else
#include "009216e0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// ---- test models of the row's CCharString callees (see the header comment) ----
const char CCharString::NullChar = 0;
static long liveStrings;
struct TestBasicString { char* PData; unsigned long StringLength; };
static void TestAssign(CCharStringData*& out, const char* text, long length)
{
    size_t n = text ? strlen(text) : 0;
    if (length >= 0 && size_t(length) < n) n = size_t(length);
    out = 0;
    if (n) {
        CCharStringData* data = (CCharStringData*)calloc(1, sizeof(CCharStringData));
        TestBasicString* basic = (TestBasicString*)&data->Data;
        basic->PData = (char*)malloc(n + 1); memcpy(basic->PData, text, n); basic->PData[n] = 0;
        basic->StringLength = (unsigned long)n;
        out = data;
    }
}
CCharString::CCharString(const char* text, long length) : PStringData(0) { TestAssign(PStringData, text, length); ++liveStrings; }
CCharString::CCharString(const CCharString& other) : PStringData(0) { TestAssign(PStringData, other.GetAsCharArray(), -1); ++liveStrings; }
CCharString::~CCharString()
{
    if (PStringData) { free(((TestBasicString*)&PStringData->Data)->PData); free(PStringData); }
    --liveStrings;
}
static const char* FollowText(const CCharString* text) { return text->GetAsCharArray(); }
static long LiveFollowStrings() { return liveStrings; }
static void check(bool ok) { if(!ok) abort(); }
template<class T> T& at(void* p,unsigned n) { return *reinterpret_cast<T*>(static_cast<char*>(p)+n); }
class FollowTest : public CAIStateGroup_MinionFollowThing {
public:
    bool Evaluate() {return CAIStateGroup_MinionFollowThing::IsRunnable();}
};
struct Component { ETCInterfaceType id; CTCBase* ptr; };
static unsigned scenario,seenExpression,seenFollower,seenValid,seenSearch;
static CThingPlayerCreature* controlled;
static CThingAICreature* creature;
static CThing* foundThing;
static CTCFollowed* component;
static CThingSearchTools* search;
static CPlayer* player;
static CPlayerManager* manager;
static long liveBefore;
CPlayer& CPlayerManager::GetMainPlayer() { check(this==manager); return *player; }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { check(this==player);return controlled; }
bool CAIStateGroup_MinionFollowThing::IsExpressionPerfomedTo(const CCharString& expr)
{
    ++seenExpression;
    check(!strcmp(FollowText(&expr),"EXPRESSION_FOLLOW") && LiveFollowStrings()==liveBefore+1);
    return (scenario&1)!=0;
}
bool CTCFollowed::IsFollower(const CThing* thing) const {
    ++seenFollower;check(this==component && thing==creature && LiveFollowStrings()==liveBefore+1);
    return (scenario&2)!=0;
}
bool CTCFollowed::IsCreatureValidFollower(const CThingAICreature& who,bool* reason) const {
    ++seenValid;check(this==component && &who==creature && reason==0 && LiveFollowStrings()==liveBefore);
    return (scenario&4)!=0;
}
const CThingSearchTools& CAIStateGroupBase::PeekThingSearchTools() const {return *search;}
// Test model of CAIStateGroupBase::GetPlayerManager 0x008FCF90 (the fixture brain's +0x20 holds the manager).
CPlayerManager& CAIStateGroupBase::GetPlayerManager() const { return *at<CPlayerManager*>(at<void*>(const_cast<CAIStateGroupBase*>(this),4),0x20); }
bool CThingFilter_HasScriptName::operator()(const CThing& who) const {
    check(&who==foundThing);return strcmp(FollowText(&Name),"leader")==0;
}
template<class Filter,class T> bool CThingSearchTools::GetPFirstThing(const Filter& condition,T** out) const {
    ++seenSearch;check(this==search && LiveFollowStrings()==liveBefore+2);
    if(condition(*foundThing)) { *out=foundThing;return true; }
    return false;
}
template bool CThingSearchTools::GetPFirstThing(const CThingFilter_HasScriptName&,CThing**) const;
int main()
{
    unsigned calls=0,heroAccepted=0,scriptAccepted=0;
    for(unsigned mask=0;mask<256;++mask) for(int mode=0;mode<10;++mode) {
        unsigned ai[32]={0},brain[80]={0},playerBuf[180]={0},managerBuf[80]={0};
        unsigned creatureBuf[256]={0},heroBuf[256]={0},followedBuf[64]={0},scratchBuf[128]={0},toolsBuf[16]={0};
        unsigned otherBuf[64]={0};scenario=mask;
        manager=reinterpret_cast<CPlayerManager*>(managerBuf);player=reinterpret_cast<CPlayer*>(playerBuf);
        creature=reinterpret_cast<CThingAICreature*>(creatureBuf);foundThing=reinterpret_cast<CThing*>(otherBuf);
        controlled=mask&8 ? reinterpret_cast<CThingPlayerCreature*>(heroBuf) : 0;
        component=reinterpret_cast<CTCFollowed*>(followedBuf);search=reinterpret_cast<CThingSearchTools*>(toolsBuf);
        void (*slots[14])()={0};at<void*>(ai,0)=slots;
        at<void*>(ai,4)=brain;at<void*>(brain,0x20)=manager;at<void*>(brain,0x18)=creature;
        at<bool>(ai,0x22)=(mask&16)!=0;at<int>(ai,0x24)=-2;
        at<unsigned char>(heroBuf,0x91)=mask&32 ? 1 : 0;
        Component heroEntry={static_cast<ETCInterfaceType>(0xbc),reinterpret_cast<CTCBase*>(followedBuf)};
        Component scratchEntry={static_cast<ETCInterfaceType>(0xaa),reinterpret_cast<CTCBase*>(scratchBuf)};
        at<unsigned>(heroBuf,0x34)=1u<<(0xbc%32);
        at<unsigned>(creatureBuf,0x34)=1u<<(0xaa%32);
        at<Component*>(heroBuf,0x44)=&heroEntry;at<Component*>(heroBuf,0x48)=&heroEntry+1;
        at<Component*>(creatureBuf,0x44)=&scratchEntry;at<Component*>(creatureBuf,0x48)=&scratchEntry+1;
        at<int>(scratchBuf,0x38)=mode;
        CCharString* name=new(reinterpret_cast<unsigned char*>(scratchBuf)+0x50) CCharString(mask&64 ? "leader":"other",-1);
        liveBefore=LiveFollowStrings();seenExpression=seenFollower=seenValid=seenSearch=0;
        bool got=reinterpret_cast<FollowTest*>(ai)->Evaluate();
        bool alive=(mask&8) && !(mask&32);
        bool pre=(mask&1)||(mask&16)||(mask&2);
        bool accepted=alive && pre && (mask&4);
        bool searches=!accepted && (mode==6||mode==7);
        bool fallback=searches && (mask&64);
        check(got==(accepted||fallback) && at<bool>(ai,0x22)==bool((mask&16)||accepted) && at<int>(ai,0x24)==AI_MOVEMENT_WALKING);
        check(seenExpression==unsigned(alive) && seenFollower==unsigned(alive && !(mask&1) && !(mask&16)));
        check(seenValid==unsigned(alive&&pre) && seenSearch==unsigned(searches) && LiveFollowStrings()==liveBefore);
        name->~CCharString();check(LiveFollowStrings()==0);
        ++calls;heroAccepted+=accepted;scriptAccepted+=fallback;
    }
    printf("%u cases, %u hero-follow and %u script-target results\n009216e0_TEST PASS\n",calls,heroAccepted,scriptAccepted);
    return 0;
}