#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CANIMENTRYLITE_INLINE_ACCESSORS
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_GETCURRENTABILITYSTRAFEANIM
#define FABLE_RETAIL_CTCSPECIALABILITIES_ISCHARGINGUPABILITY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_INTERRUPTION
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_LOADING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NCREATUREMODE_CMODESTRAFE_PASS24
#define FABLE_RETAIL_CTCSPECIALABILITIES
#define FABLE_RETAIL_CTCANIMATINGOBJECT_PLAYANIMATION
#define FABLE_RETAIL_CTCANIMATINGOBJECT_MANUAL_FRAME_PASS24
#define FABLE_RETAIL_LOOK_HEAD_ANIM
// Inline-budget: use the size-optimized animation constructor owner.
#include "engine/CAnimInit.h"
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_REMOVE_COMBINATION_CALL_PASS24
namespace NCreatureMode { class CModeStrafe; }
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMATIONENTRY_ACCESSORS
#define FABLE_RETAIL_CANIMATIONENTRY_BLENDTIMES
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#ifdef FABLE_TEST_REMOVE_ANIM
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CANIMSET_REMOVE_PREDICATES_PASS33
#endif
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCCreatureModeManager.h"

extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C

struct AnimFixtures;
#define private private: friend struct ::AnimFixtures; private
#include "engine/NCreatureMode_CModeStrafe.h"
#undef private
#include "engine/CAnimateThing.h"
#include "engine/CAnimationEntry.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCAnimatingObject.h"

#include "engine/ThingAlive.h"
#include <stdio.h>
#include <string.h>
const float DELTA_NOTIONAL_ZERO=0.0001f;
typedef NCreatureMode::CModeStrafe Mode;
typedef NAnimationEntryBodge::CAnimEntryLite Lite;
template<class T> union Storage {
    double alignment;
    unsigned char bytes[sizeof(T)];
    T* reset() { memset(bytes,0,sizeof(bytes));return reinterpret_cast<T*>(bytes); }
    template<class U> U& at(unsigned offset) { return *reinterpret_cast<U*>(bytes+offset); }
};
static Storage<Mode> modeImage;
static Storage<CThingCreatureBase> creatureImage;
static Storage<CThing> itemImage;
static Storage<CAnimateThing> animImage;
static Storage<CAnimSet> layers[4];
static Storage<CCreatureActionBase> actionImage;
static Storage<CAnimationEntry> actionEntry;
static Storage<Lite> entries[4];
static Storage<CTCCarrying> carryingImage;
static Storage<CTCWeapon> itemComponent;
static Storage<CTCSpecialAbilities> specialImage;
static Storage<CTCAnimatingObject> manualImage;
static int checks,errors,trial,mainCalls,manualCalls,fractions,alphaCalls,internalCalls,aimCalls;
static bool forceBlendOff,charge,named,aimOK,matchName,hasItem,projectile,analogue,loaded,missAim;
static CThing* item;
static CThingCreatureBase* creature;
static CAnimateThing* animation;
static Mode* mode;
static CAnimationEntry* full;
static CAnimSet* active[4];
static short indices[4];
static int added[4],removed[4];
static const int kinds[]={0x23,0x24,0x25,0x1f};
static void verify(bool ok,int line) {
    ++checks; if(!ok && ++errors<6)printf("case %d line %d\n",trial,line);
}
#define CHECK(b) verify((b),__LINE__)
static int layer(long t) {
    for(int i=0;i<4;++i)if(kinds[i]==t)return i;
    CHECK(false);return 0;
}
inline CCharString::CCharString(const char* label,long): PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(label))) {}
inline CCharString::CCharString(const CCharString& x):PStringData(x.PStringData){}
inline CCharString::~CCharString(){}
inline const CCharString& CCharString::operator=(const CCharString& x){PStringData=x.PStringData;return *this;}
inline bool CCharString::operator!=(const CCharString&) const{return !matchName;}
inline bool CCharString::operator!=(const char* txt) const{CHECK(!*txt);return named;}
inline CCharString __fastcall NCreatureMode::GetStrafingAnimationName(const CThing& who,EMovementType t)
{
    CHECK(&who==creature && t==AI_MOVEMENT_NULL);
    return CCharString("stride");
}
inline bool __fastcall NCreatureMode::GetAnimDistanceAndIndexFromAnimName(const CThingCreatureBase& who,
    const CCharString&,long& index,float& distance)
{
    CHECK(&who==creature);index=12;distance=0.75f;return true;
}
inline bool Mode::GetBestFrameInAimingAnim(float& frame) const
{
    CHECK(this==mode);++aimCalls;frame=0.75f;return aimOK;
}
inline const CAnimationEntry& CThingCreatureBase::GetAnimFromName(const CCharString&,long n) const
{
    CHECK(this==creature && !n);return *full;
}
inline long CAnimationEntry::GetDelayTime() const {return 8;}
inline long CAnimationEntry::GetTimeToBlendIn(const CThing& who) const {CHECK(&who==creature);return 6;}
inline unsigned long CAnimationEntry::GetAnimateThingFlags() const {return 13;}
inline long Lite::GetTimeToBlendIn(const CThing& who) const {CHECK(&who==creature);return 4;}
inline void CAnimInit::Init(unsigned char type,unsigned long tf,long anim,EAnimUpdateMode m,bool loop,unsigned long flags,long priority)
{
    CHECK(!tf && priority==(type==0x1b?90:type==0x25?105:type==0x1f?110:95));
    CHECK(loop==(type!=0x1f));
    CHECK(m==((type==0x24||type==0x1f)?ANIM_UPDATE_NONE:ANIM_UPDATE_FROM_SPEED));
    Type=type;Flags=flags;Anim=anim;
}
inline void CAnimateThing::SetMainAnim(const CAnimInit& desc,long blend,long delay)
{
    CHECK(this==animation && desc.Type==0x1b && desc.Anim==12 && desc.Flags==13);
    CHECK(blend==(forceBlendOff?0:6) && delay==(forceBlendOff?0:8));++mainCalls;
}
static CAnimSet* createLayer(int i,short index)
{
    indices[i]=index;
    CAnimSet* set=layers[i].reset();
    layers[i].at<short*>(4)=&indices[i];layers[i].at<short*>(8)=&indices[i]+1;
    layers[i].at<float>(0x1c)=0.25f;
    return set;
}
inline CAnimSet* CAnimateThing::GetFirstCombinationAnimFromType(long t){CHECK(this==animation);return active[layer(t)];}
#ifdef FABLE_TEST_REMOVE_ANIM
// Run both production removers. Observe both list visits and the typed predicates.
static unsigned currentVisits, delayedVisits;
namespace std {
template<> template<> void list<CAnimSet>::remove_if(CAnimSet::CIsType pred)
{
    const unsigned char* bytes=reinterpret_cast<const unsigned char*>(this);
    bool current=bytes==animImage.bytes+0x58;
    CHECK(current || bytes==animImage.bytes+0x64);
    if(current) ++currentVisits; else ++delayedVisits;
    int matches=0;
    for(int i=0;i<4;++i) {
        Storage<CAnimSet> sample;
        CAnimSet* candidate=sample.reset();
        sample.bytes[0x50]=(unsigned char)kinds[i];
        if(pred(*candidate)) {
            ++matches;
            if(current) { active[i]=0; ++removed[i]; }
        }
    }
    CHECK(matches==1);
}
template<> template<> void list<CAnimSet>::remove_if(CPointersEquivalent<const CAnimSet> pred)
{
    const unsigned char* bytes=reinterpret_cast<const unsigned char*>(this);
    bool current=bytes==animImage.bytes+0x58;
    CHECK(current || bytes==animImage.bytes+0x64);
    if(current) ++currentVisits; else ++delayedVisits;
    int matches=0;
    for(int i=0;i<4;++i) if(active[i] && pred(*active[i])) {
        ++matches;
        if(current) { active[i]=0; ++removed[i]; }
    }
    CHECK(matches==int(current));
}
}
#else
inline void CAnimateThing::RemoveCombinationAnimsOfType(long t)
{
    CHECK(this==animation);int i=layer(t);active[i]=0; ++removed[i];
}
inline void CAnimateThing::RemoveCombinationAnim(const CAnimSet* set)
{
    for(int i=0;i<4;++i) if(set && active[i]==set){active[i]=0; ++removed[i];return;}
    CHECK(false);
}
#endif
inline void CAnimateThing::AddCombinationAnim(const CAnimInit& desc,long blend,long delay,bool a,bool b)
{
    int i=layer(desc.Type);
    CHECK(!active[i] && !delay && !a && !b);
    bool ability=i==0 && charge && named;
    CHECK(desc.Anim==(ability?81:31+i) && desc.Flags==(ability?13:17+i));
    CHECK(blend==((forceBlendOff||i==3)?0:ability?6:4));
    ++added[i];
    if(i!=1 || !missAim)active[i]=createLayer(i,(short)desc.Anim);
}
inline void CAnimSet::SetAlpha(float f){CHECK(this==active[2] && f==0.375f);++alphaCalls;}
inline void CAnimSet::SetInternalAlpha(long i,float f,bool instant)
{
    CHECK(this==active[2] && f==0.375f && !i && !instant);++internalCalls;
}
typedef CVectorMap<ETCInterfaceType,CTCBase*> Components;
typedef Components::value_type Link;
inline CThing* CTCCarrying::GetThingInPrimarySlot() const {return hasItem?item:0;}
inline bool CTCSpecialAbilities::IsChargingUpAbility() const {return charge;}
inline CCharString CTCSpecialAbilities::GetCurrentAbilityStrafeAnim() const {CHECK(charge);return CCharString(named?"charge":"");}
inline bool CTCWeapon::IsProjectileWeapon() const {return projectile;}
inline bool CTCWeapon::IsAnalogueLoading() const {return analogue;}
inline bool CTCWeapon::IsProjectileWeaponLoaded() const {return loaded;}
inline void CTCAnimatingObject::SetCurrentAnimAsManualUpdate(){++manualCalls;}
inline void CTCAnimatingObject::SetFractionComplete(float p){CHECK(p==0.625f);++fractions;}

static void componentSet(unsigned char* image,Link* entries,
    ETCInterfaceType a,CTCBase* first,ETCInterfaceType b,CTCBase* second)
{
    CHECK(a<b);
    entries[0].first=a;entries[0].second=first;
    entries[1].first=b;entries[1].second=second;
    Link** span=reinterpret_cast<Link**>(image+0x44);
    span[0]=entries;span[1]=span[2]=entries+2;
}
static void exercise(unsigned long bits)
{
    ++trial;
    mode=modeImage.reset();animation=animImage.reset();creature=creatureImage.reset();
    item=itemImage.reset();full=actionEntry.reset();full->BankIndex=81;
    mainCalls=manualCalls=fractions=alphaCalls=internalCalls=aimCalls=0;
    unsigned phase=bits%5;
    matchName=phase!=0;
    forceBlendOff=(bits&1)!=0;
    unsigned carried=(bits>>1)%5;
    hasItem=carried>1;projectile=carried==4;
    unsigned ability=(bits>>4)%4;
    charge=ability>=2;named=ability==3;
    aimOK=(bits&64)!=0;missAim=(bits&128)!=0;
    bool bow=projectile&&!charge;
    bool have[4],was[4];
    bool finished=(bits&0x10000)!=0;
    bool matching=(bits&0x20000)!=0;
    bool dead=(bits&0x40000)!=0;
    bool manual=(bits&0x80000)!=0;
    analogue=(bits&0x100000)!=0;loaded=(bits&0x200000)!=0;
    int interrupt=(bits>>22)%5;
    modeImage.at<CThing*>(4)=creature;
    modeImage.at<float>(0x44)=0.375f;modeImage.at<float>(0x48)=0.625f;
    modeImage.at<bool>(0x4c)=forceBlendOff;
    short mainIndex=7;
    animImage.at<short*>(4)=&mainIndex;
    animImage.at<short*>(8)=&mainIndex+(phase==1?0:1);
    animImage.bytes[0x50]=phase==3?0:0x1b;
    animImage.bytes[0x51]=phase==2?2:0;
    int offsets[]={0x68,0x50,0x58,0x60};
    for(int i=0;i<4;++i) {
        added[i]=removed[i]=0;
        have[i]=(bits&(256<<i))!=0;was[i]=(bits&(4096<<i))!=0;
        Lite* l=entries[i].reset();l->BankIndex=31+i;l->AnimFlags=17+i;
        if(have[i])modeImage.at<Lite*>(offsets[i])=l;
        int index=(i==0 && named)?81:31+i;
        active[i]=was[i]?createLayer(i,short(matching?index:3)):0;
        if(i==2 && active[i] && finished)layers[i].bytes[0x51]=2;
    }
    Link root[2],held[2];
    componentSet(creatureImage.bytes,root,TCI_CARRYING,carryingImage.reset(),TCI_SPECIAL_ABILITIES,specialImage.reset());
    componentSet(itemImage.bytes,held,TCI_WEAPON,itemComponent.reset(),TCI_ANIMATING_OBJECT,manualImage.reset());
    if(carried)creatureImage.bytes[0x28]|=0x40;
    if(carried>=3)itemImage.bytes[0x29]|=1;
    if(ability)creatureImage.bytes[0x34]|=0x80;
    if(dead)itemImage.bytes[0x91]|=1;
    if(manual)itemImage.bytes[0x30]|=8;
    if(interrupt) {
        creatureImage.at<CCreatureActionBase*>(0x100)=actionImage.reset();
        actionImage.bytes[0x61]=interrupt==1;
        actionImage.at<long>(0x20)=interrupt==2?98:100;
        actionImage.at<long>(0x24)=interrupt==3?150:151;
    }
    mode->Mode::AnimUpdate(*animation);
    CHECK(!modeImage.bytes[0x4c] && mainCalls==(phase!=4));
    if(!bow) {
        CHECK(removed[1]==1 && removed[2]==1 && removed[3]==1);
        bool upper=named || have[0];
        CHECK(added[0]==int(upper && !(was[0]&&matching)));
        CHECK(removed[0]==int(!upper || added[0]));
        CHECK(!aimCalls && !manualCalls && !fractions && !alphaCalls);
    } else {
        CHECK(removed[0]==1 && !added[0]);
        CHECK(added[1]==int(have[1] && !was[1]) && aimCalls==int(have[1]));
        if(have[1] && active[1]) {
            float first=aimOK?0.75f:0.5f;
            CHECK(layers[1].at<float>(0x1c)==(aimOK?0.75f:was[1]?0.25f:first));
            CHECK(layers[1].at<float>(0x20)==(was[1]?0.25f:first) && (layers[1].bytes[0x51]&8));
        }
        CHECK(added[2]==int(have[2]&&(!was[2]||finished)));
        CHECK(removed[2]==int(have[2]&&was[2]&&finished));
        CHECK(alphaCalls==added[2]+int(have[2]) && internalCalls==int(have[2]));
        bool eligible=have[3] && !dead && analogue;
        bool seek=eligible && interrupt!=4 && loaded;
        CHECK(removed[3]==int(eligible&&!seek&&was[3]));
        CHECK(added[3]==int(seek&&!was[3]));
        CHECK(manualCalls==int(manual&&seek&&!was[3]) && fractions==int(manual&&seek));
        if(seek) {
            CHECK(layers[3].at<float>(0x1c)==0.625f && (layers[3].bytes[0x51]&8));
            CHECK(layers[3].at<float>(0x20)==(was[3]?0.25f:0.625f));
        }
    }
}
struct AnimFixtures {
    template<class T> static void require(T member) { CHECK(member!=0); }
    static void prepare() {
        CCharString empty("");
        CCharString copy(empty);
        copy=empty;
        named=false;
        matchName=true;
        CHECK(!(empty!="") && !(empty!=copy));
        require(&NCreatureMode::GetStrafingAnimationName);
        require(&NCreatureMode::GetAnimDistanceAndIndexFromAnimName);
        require(&Mode::GetBestFrameInAimingAnim);
        require(&CThingCreatureBase::GetAnimFromName);
        require(&CAnimationEntry::GetDelayTime);
        require(&CAnimationEntry::GetTimeToBlendIn);
        require(&CAnimationEntry::GetAnimateThingFlags);
        require(&Lite::GetTimeToBlendIn);
        require(&CAnimInit::Init);
        require(&CAnimateThing::SetMainAnim);
        require(&CAnimateThing::AddCombinationAnim);
        require(&CAnimateThing::GetFirstCombinationAnimFromType);
        require(&CAnimateThing::RemoveCombinationAnimsOfType);
        require(&CAnimateThing::RemoveCombinationAnim);
        require(&CAnimSet::SetAlpha);
        require(&CAnimSet::SetInternalAlpha);
        require(&CTCCarrying::GetThingInPrimarySlot);
        require(&CTCSpecialAbilities::IsChargingUpAbility);
        require(&CTCSpecialAbilities::GetCurrentAbilityStrafeAnim);
        require(&CTCWeapon::IsProjectileWeapon);
        require(&CTCWeapon::IsAnalogueLoading);
        require(&CTCWeapon::IsProjectileWeaponLoaded);
        require(&CTCAnimatingObject::SetCurrentAnimAsManualUpdate);
        require(&CTCAnimatingObject::SetFractionComplete);
    }
};
int main()
{
    AnimFixtures::prepare();
    unsigned long seed=949;
    for(int i=0;i<65536;++i) {seed=1664525UL*seed+1013904223UL;exercise(seed);}
    printf("%d updates, %d checks, %d failures\n",trial,checks,errors);
#ifdef FABLE_TEST_REMOVE_ANIM
    CHECK(currentVisits==delayedVisits && delayedVisits>0);
    printf("%u paired list visits\n",currentVisits);
#endif
    if(!errors)puts("008e9b70_TEST PASS");
    return errors!=0;
}
