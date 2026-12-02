#define FABLE_RETAIL_CTCCOMBAT_ISTOBLOCK_PASS30
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_STLP_MULTIMAP_PASS22_ATMOS_ITERATION
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS
#define FABLE_RETAIL_CHITPARAMETERS_BLOCKABLE
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITY_MEMBERS
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CCOMBATABILITYBLOCKINGDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_MATH_TRIG_TWO_PI

#define FABLE_RETAIL_CDRAWABILITYBUTTONS_TEST_CTORS_PASS27
#define FABLE_RETAIL_CHITPARAMETERS_LOCATIONCTOR
#define FABLE_RETAIL_CHITPARAMETERS_SETBLOCKABLE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/C3DVector.h"
#include "engine/ECombatAbilityInterfaceType.h"
#include "engine/EWeaponClass.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CWorld.h"
#include "engine/CHitParameters.h"
#include "engine/CTCCombat.h"
#include "engine/CTCWeapon.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CCombatAbilityBlockingData.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/GFCos.h"
#include "engine/NCreatureMode.h"
#include "stlport/fable_algorithm.h"
#include "fable_assert.h"


#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace {
void Check(bool condition, int line)
{
    if (!condition) { printf("Combat check failed at line %d\n", line); exit(1); }
}
#define CHECK(expr) Check((expr), __LINE__)
enum Actor { Defender, Attacker, AttackWeapon, HeldWeapon, Marker, ActorCount };
enum Component { Carrying, Perception, Hero, AttackCategory, HeldCategory, Physics, ComponentCount };
union Image { double align; unsigned char bytes[0x600]; };
Image things[ActorCount], components[ComponentCount], world, manager;
typedef std::pair<ETCInterfaceType, CTCBase*> Entry;
Entry entries[ActorCount][4];
void* physicsTable[71];
C3DVector defenderPosition(0,0,0), attackerPosition(4,0,2);
CThing* Thing(Actor who) { return reinterpret_cast<CThing*>(things[who].bytes); }
void Store(unsigned char* data, unsigned int offset, const void* value) { memcpy(data+offset,&value,sizeof value); }
struct Input {
    bool listed, armed, blockable, mode, found, valid, current, accept, facing;
    bool perceive, visible, same, autoBlock, busy, special, usable;
    int attacker, attackWeapon, heldWeapon;
    float angle;
};
Input in;
unsigned long seed, unsheathes, lookups, classifications, validCalls;
EWeaponClass queriedAttacker, queriedDefender;
const CHitParameters* currentHit;
CCombatAbilityBlockingData* definition;
bool answer;
CThing* CurrentAttacker() { return in.attacker == 0 ? 0 : Thing(Attacker); }
void Install(Actor who, ETCInterfaceType type, Component component, unsigned int& count)
{
    unsigned long bit = 1ul << (type % 32);
    unsigned long mask;
    unsigned char* word = things[who].bytes+0x20+4*(type/32);
    memcpy(&mask,word,4); mask |= bit; memcpy(word,&mask,4);
    entries[who][count] = Entry(type,reinterpret_cast<CTCBase*>(components[component].bytes));
    ++count;
}
void Setup(Actor who)
{
    unsigned char* bytes = things[who].bytes;
    memset(bytes,0,sizeof things[who].bytes);
    unsigned int count=0;
    if (who == Defender) {
        // CVectorMap keys are stored in increasing interface ID order.
        if (in.perceive) Install(who,TCI_PERCEIVE_THING,Perception,count);
        if (in.heldWeapon != 0) Install(who,TCI_CARRYING,Carrying,count);
        if (in.autoBlock) Install(who,TCI_HERO_EXPERIENCE,Hero,count);
        Store(bytes,0x60,components[Physics].bytes);
        bytes[0x10] = in.special ? 2 : 1;
    } else if (who == AttackWeapon && in.attackWeapon == 3) {
        Install(who,TCI_WEAPON,AttackCategory,count);
    } else if (who == HeldWeapon && in.heldWeapon == 4) {
        Install(who,TCI_WEAPON,HeldCategory,count);
    }
    Store(bytes,0x44,entries[who]); Store(bytes,0x48,entries[who]+count); Store(bytes,0x4c,entries[who]+4);
    bytes[0x91] = (who == Attacker && in.attacker == 1) || (who == AttackWeapon && in.attackWeapon == 1)
               || (who == HeldWeapon && in.heldWeapon == 2);
}
struct Virtual {
    C3DVector Facing() const { CHECK(this==(const void*)components[Physics].bytes); return C3DVector(1,0,7); }
};
}

const double TWO_PI = 6.283185482025146484375;
CBaseIntelligentPointer::CBaseIntelligentPointer() : PData(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return reinterpret_cast<CBaseObject*>(PData); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { PData=reinterpret_cast<CBaseObjectPointer*>(p); }
const C3DVector& CThing::GetPos() const {
    CHECK(this==Thing(Attacker) || this==Thing(Defender));
    return this==Thing(Attacker) ? attackerPosition : defenderPosition;
}
const CWorld& CTCBase::PeekWorld() const { return *reinterpret_cast<CWorld*>(world.bytes); }
unsigned long* CWorld::GetWorldSeed() const { CHECK(this==(const void*)world.bytes); return &seed; }
bool __fastcall NCreatureMode::IsAbleToBlock(const CThing& thing) { CHECK(&thing==Thing(Defender)); return in.mode; }
bool __fastcall CTCCarrying::IsThingCarryingWeapon(const CThing& thing) { CHECK(&thing==Thing(Defender)); return in.armed; }
void CThingCreatureBase::UnsheathePrimaryWeapon() { CHECK(this==Thing(Defender)); ++unsheathes; }
CThing* CTCCarrying::GetThingInPrimarySlot() const { CHECK(this==(const void*)components[Carrying].bytes); return in.heldWeapon >= 2 ? Thing(HeldWeapon) : 0; }
EWeaponClass CTCWeapon::GetWeaponClass() const {
    CHECK(this==(const void*)components[AttackCategory].bytes || this==(const void*)components[HeldCategory].bytes);
    return this==(const void*)components[AttackCategory].bytes ? WC_HEAVY : WC_LIGHT;
}
bool CCombatAbilityBlockingData::CanBlockWithWeaponClass(EWeaponClass item) const {
    CHECK(this==definition); ++classifications; queriedDefender=item; return in.accept;
}
bool CCombatAbility::IsValid(const CCombatAbilityData& info, unsigned long* value) const {
    CHECK(&info==definition && value==&seed); ++validCalls; return in.valid;
}
bool CCombatAbility::IsUsable() const { return in.usable; }
bool CTCHeroExperience::IsToAutoBlock() const { CHECK(this==(const void*)components[Hero].bytes); return in.autoBlock; }
bool CThingCreatureBase::IsPerformingAnyAction() const { CHECK(this==Thing(Defender)); return in.busy; }
const CThing* CTCPerceiveThing::GetPerceivedThing() const { CHECK(this==(const void*)components[Perception].bytes); return in.same ? CurrentAttacker() : Thing(Marker); }
C3DVector& C3DVector::AccurateNormalise() {
    const float n=static_cast<float>(sqrt(X*X+Y*Y+Z*Z));
    if(n>0) { X/=n; Y/=n; Z/=n; }
    return *this;
}
void CTCBase::OnSerialise(CPersistContext &,bool) { abort(); }
void CTCBase::OnRemove() { abort(); }
void CTCBase::ConstructFromParams(const CTCParamsBase &) { abort(); }
void CTCBase::OnCreate() { abort(); }
void CTCBase::InitialActivate() { abort(); }
void CTCBase::OnInitialActivate() { abort(); }
void CTCBase::RenderUpdate(float) { abort(); }
bool CTCBase::HasFrameUpdate() const { abort(); }
void CTCBase::FrameUpdate() { abort(); }
void CTCBase::BulletTimeFrameUpdate() { abort(); }
void CTCBase::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &) { abort(); }
void CTCBase::Copy(const CTCBase &) { abort(); }
void CTCBase::OnDie() { abort(); }
void CTCBase::OnKill() { abort(); }
void CTCBase::OnLevelUnload() { abort(); }
void CTCBase::OnSetInLimbo(bool) { abort(); }
bool CTCBase::Validate(CCharString &) const { abort(); }
bool CTCBase::IsFreeForDeletion() const { abort(); }
bool CTCBase::IsSerialiseCreatable() const { abort(); }
bool CTCBase::IsSerialisableForHeroState() const { abort(); }
bool CTCBase::IsComponentSerialisable() const { abort(); }
bool CTCBase::IsDriver() const { abort(); }
bool CTCBase::IsCopyable() const { abort(); }
void CTCBase::GlobalUpdate(bool) { abort(); }
void CTCBase::HandleMessage(const NTCMessages::CMessageBase &) { abort(); }
CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() {}
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}
CTCBase::CTCBase(CThing& parent) : ParentThing(&parent), ToBeRemoved(false), IsInGlobalUpdateTCs(false) {}
CTCBase::~CTCBase() {}

CCombatAbilityData::CCombatAbilityData(ECombatAbilityInterfaceType type)
    : PercentageChance(100), SecondsDuration(0), SecondsToWaitBeforeRepeat(0), InterfaceType(type) {}
void CCombatAbilityData::TransferBinaryIn(CMemoryDataInputStream&, CCombatAbilityData&) { abort(); }
void CCombatAbilityData::TransferBinaryOut(CDataOutputStream&, const CCombatAbilityData&) const { abort(); }
CCombatAbilityBlockingData::CCombatAbilityBlockingData(ECombatAbilityInterfaceType type, EWeaponClass weapon)
    : CCombatAbilityData(type), BlockAngle(90), BlockCanBeBroken(false), ForceRecoilWhenBlocking(false), WeaponClass(weapon) {}


CHitParameters::CHitParameters(NHitLocations::CHitLocation* location, CThing* hitter, CThing* weapon)
    : PHitLocation(location), PThingHitting(hitter), PWeapon(weapon) {}
CTCCombat::CTCCombat(CThing& parent) : CTCBase(parent), CombatManager(*reinterpret_cast<CCombatManager*>(manager.bytes)),
    ParentCreature(reinterpret_cast<CThingCreatureBase*>(&parent)), Blocking(false) {}
class TestCombat : public CTCCombat {
public:
    TestCombat(CThing& parent) : CTCCombat(parent) {}
    ETCInterfaceType GetInterfaceType() const { return TCI_COMBAT; }
    CCharString GetClassTypeName() const { abort(); }
};
bool CTCCombat::GetBlockAbilityIterator(TCombatAbilityList::iterator& result, EWeaponClass weapon)
{
    ++lookups; queriedAttacker=weapon;
    if (!in.found) return false;
    static std::_Rb_tree_node<TCombatAbilityList::value_type> node;
    node._M_value_field.second.first.Data=definition;
    result=TCombatAbilityList::iterator(&node);
    return true;
}
// Test trampoline through the real class. The selected private member is resolved from its own object.
void CTCCombat::SetMeleeFlourishValid(bool)
{
    Blocking=in.current;
    AlwaysBlockThings.clear();
    if (in.listed) AlwaysBlockThings.push_back(CIntelligentPointer<const CThing>(Thing(Attacker)));
    answer=IsToBlock(*currentHit);
}

namespace {
void Run(TestCombat& combat)
{
    for (int n=0;n<ActorCount;++n) Setup(static_cast<Actor>(n));
    components[Perception].bytes[0x2d]=in.visible;
    attackerPosition.X=in.facing ? 5.0f : -5.0f;
    definition->BlockAngle=in.angle;
    CHitParameters hit(0,CurrentAttacker(),in.attackWeapon ? Thing(AttackWeapon) : 0);
    hit.SetBlockable(in.blockable);
    currentHit=&hit;
    seed=validCalls=classifications=lookups=unsheathes=0;
    combat.SetMeleeFlourishValid(false);
    const bool listed=in.attacker==2 && in.listed;
    const bool available=in.blockable && in.mode;
    const bool ability=available && in.found && in.accept;
    const bool angle=in.angle!=0.0f && (in.attacker!=2 || in.facing);
    const bool obscured=in.perceive && in.same && !in.visible;
    const bool voluntary=(in.autoBlock && !in.busy) || (!in.special && in.usable);
    const bool expected=listed || (ability && (in.current || in.valid) && angle && !obscured && (in.current || voluntary));
    CHECK(answer==expected);
    CHECK(unsheathes==static_cast<unsigned long>(listed && !in.armed));
    CHECK(lookups==static_cast<unsigned long>(!listed && available));
    if (lookups) CHECK(queriedAttacker==(in.attackWeapon==3 ? WC_HEAVY : WC_UNARMED));
    CHECK(classifications==static_cast<unsigned long>(!listed && available && in.found));
    if (classifications) CHECK(queriedDefender==(in.heldWeapon==4 ? WC_LIGHT : WC_UNARMED));
    CHECK(validCalls==static_cast<unsigned long>(!listed && ability && !in.current));
}
bool Bit(unsigned int mask, unsigned int bit) { return (mask & (1u<<bit))!=0; }
}
int main()
{
    C3DVector (Virtual::*face)() const=&Virtual::Facing;
    CHECK(sizeof face==sizeof(void*));
    memcpy(physicsTable+70,&face,sizeof face);
    Store(components[Physics].bytes,0,physicsTable);
    TestCombat combat(*Thing(Defender));
    CCombatAbilityBlockingData data(COMBAT_ABILITY_INTERFACE_BLOCK_LIGHT_MELEE_ATTACK,WC_LIGHT);
    definition=&data;
    unsigned int cases=0;
    for (unsigned int mask=0;mask<65536u;++mask) {
        in.listed=Bit(mask,0); in.armed=Bit(mask,1); in.blockable=Bit(mask,2); in.mode=Bit(mask,3);
        in.found=Bit(mask,4); in.valid=Bit(mask,5); in.current=Bit(mask,6); in.accept=Bit(mask,7);
        in.facing=Bit(mask,8); in.perceive=Bit(mask,9); in.visible=Bit(mask,10); in.same=Bit(mask,11);
        in.autoBlock=Bit(mask,12); in.busy=Bit(mask,13); in.special=Bit(mask,14); in.usable=Bit(mask,15);
        in.attacker=2; in.attackWeapon=3; in.heldWeapon=4; in.angle=120;
        Run(combat); ++cases;
    }
    in.listed=false; in.blockable=in.mode=in.found=in.current=in.accept=true;
    for(int attacker=0;attacker<3;++attacker) for(int weapon=0;weapon<4;++weapon) for(int held=0;held<5;++held)
        for (unsigned int bits=0;bits<16;++bits) {
            in.attacker=attacker; in.attackWeapon=weapon; in.heldWeapon=held;
            in.angle=Bit(bits,0)?120.0f:0.0f; in.perceive=true; in.visible=Bit(bits,1); in.same=Bit(bits,2); in.facing=Bit(bits,3);
            Run(combat); ++cases;
        }
    printf("007348c0_TEST PASS (%u cases)\n",cases);
    return 0;
}
