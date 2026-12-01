#include <algorithm>
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <utility>
#include <vector>
#include "engine/EWeaponClass.h"

namespace BlockFixture {
struct FixtureVector {
    float X,Y,Z;
    FixtureVector(float x,float y,float z):X(x),Y(y),Z(z) {}
    FixtureVector operator-(const FixtureVector& other) const { return FixtureVector(X-other.X,Y-other.Y,Z-other.Z); }
    FixtureVector& AccurateNormalise()
    {
        float len=static_cast<float>(sqrt(X*X+Y*Y+Z*Z));
        if(len>0.0f) { X/=len; Y/=len; Z/=len; }
        return *this;
    }
    float Dot(const FixtureVector& other) const { return X*other.X+Y*other.Y+Z*other.Z; }
};

struct FixtureWeapon {
    EWeaponClass Class;
    explicit FixtureWeapon(EWeaponClass type):Class(type) {}
    EWeaponClass GetWeaponClass() const { return Class; }
};
struct FixtureHeroExperience {
    bool Auto;
    explicit FixtureHeroExperience(bool value):Auto(value) {}
    bool IsToAutoBlock() const { return Auto; }
};
struct FixtureThing;
struct FixturePerception {
    const FixtureThing* Perceived;
    bool Visible;
    FixturePerception(const FixtureThing* thing,bool visible):Perceived(thing),Visible(visible) {}
    const FixtureThing* GetPerceivedThing() const { return Perceived; }
    bool IsThingLineOfSight() const { return Visible; }
};
struct FixtureCarrying {
    FixtureThing* Primary;
    explicit FixtureCarrying(FixtureThing* item):Primary(item) {}
    FixtureThing* GetThingInPrimarySlot() const { return Primary; }
    static bool IsThingCarryingWeapon(const FixtureThing&);
};
struct FixturePhysics {
    FixtureVector GetFacingVector() const { return FixtureVector(1,0,2); }
};
struct FixtureThing {
    const FixtureWeapon* Weapon;
    const FixtureCarrying* Carrying;
    const FixtureHeroExperience* Experience;
    const FixturePerception* Perception;
    bool Alive,Able,HasWeapon;
    unsigned long Type;
    FixtureVector Position;
    FixturePhysics Physics;
    FixtureThing():Weapon(0),Carrying(0),Experience(0),Perception(0),Alive(true),Able(true),HasWeapon(false),Type(1),Position(0,0,0) {}
    unsigned long GetType() const { return Type; }
    const FixtureVector& GetPos() const { return Position; }
    const FixturePhysics* GetPhysicsTC() const { return &Physics; }
    bool PeekTC(const FixtureWeapon** out) const { *out=Weapon; return Weapon!=0; }
    bool PeekTC(const FixtureCarrying** out) const { *out=Carrying; return Carrying!=0; }
    bool PeekTC(const FixtureHeroExperience** out) const { *out=Experience; return Experience!=0; }
    bool PeekTC(const FixturePerception** out) const { *out=Perception; return Perception!=0; }
};
bool FixtureCarrying::IsThingCarryingWeapon(const FixtureThing& thing) { return thing.HasWeapon; }
struct FixtureCreature : FixtureThing {
    int Drawn;
    bool Busy;
    FixtureCreature():Drawn(0),Busy(false) {}
    void UnsheathePrimaryWeapon() { ++Drawn; }
    bool IsPerformingAnyAction() const { return Busy; }
};
struct FixtureHit {
    FixtureThing* Hitter;
    FixtureThing* Weapon;
    bool Blockable;
    mutable int Reads;
    FixtureHit(FixtureThing* hitter,FixtureThing* weapon,bool blockable):Hitter(hitter),Weapon(weapon),Blockable(blockable),Reads(0) {}
    FixtureThing* GetPThingHitting() const { ++Reads; return Hitter; }
    FixtureThing* GetPWeapon() const { return Weapon; }
    bool IsBlockable() const { return Blockable; }
};
namespace NCreatureMode {
    bool IsAbleToBlock(const FixtureThing& thing) { return thing.Able; }
}
bool IS_THING_ALIVE(const FixtureThing* thing) { return thing!=0 && thing->Alive; }
double GFCos(float angle) { return cos(angle*6.283185482025146484375); }

template<class T>
struct FixtureIntelligentPointer {
    T* Pointer;
    explicit FixtureIntelligentPointer(T* pointer):Pointer(pointer) {}
    bool operator==(const FixtureIntelligentPointer& other) const { return Pointer==other.Pointer; }
};
template<class In,class Out>
Out* GFDebugPDynamicCast(In* actual,Out*) { return static_cast<Out*>(actual); }
struct FixtureBlockData {
    float BlockAngle;
    EWeaponClass Allowed;
    FixtureBlockData():BlockAngle(120.0f),Allowed(WC_LIGHT) {}
    bool CanBlockWithWeaponClass(EWeaponClass cls) const { return cls==Allowed; }
};
struct FixtureCombatAbility {
    bool Valid,Usable;
    FixtureCombatAbility():Valid(true),Usable(true) {}
    bool IsValid(const FixtureBlockData&,unsigned long* seed) const { ++*seed; return Valid; }
    bool IsUsable() const { return Usable; }
};
struct FixtureDataPointer {
    FixtureBlockData* Data;
    FixtureDataPointer():Data(0) {}
    FixtureBlockData* Get() const { return Data; }
};
struct FixtureWorld {
    mutable unsigned long Seed;
    FixtureWorld():Seed(0) {}
    unsigned long* GetWorldSeed() const { return &Seed; }
};
struct FixtureCombat {
    struct TCombatAbilityList {
        typedef std::pair<int,std::pair<FixtureDataPointer,FixtureCombatAbility> > Node;
        typedef const Node* const_iterator;
    };
    FixtureCreature* ParentCreature;
    std::vector<FixtureIntelligentPointer<const FixtureThing> > AlwaysBlockThings;
    FixtureBlockData Data;
    TCombatAbilityList::Node Ability;
    FixtureWorld World;
    bool Blocking,HasAbility;
    EWeaponClass SupportedAttacker;
    mutable EWeaponClass QueriedAttacker;
    explicit FixtureCombat(FixtureCreature& creature):ParentCreature(&creature),Blocking(false),HasAbility(true),
        SupportedAttacker(WC_HEAVY),QueriedAttacker(WC_UNARMED) { Ability.second.first.Data=&Data; }
    bool IsToBlock(const FixtureHit&) const;
    const FixtureCreature& GetParentCreature() const { return *ParentCreature; }
    const FixtureThing& GetParentThing() const { return *ParentCreature; }
    const FixtureWorld& PeekWorld() const { return World; }
    bool IsBlocking() const { return Blocking; }
    bool GetBlockAbilityIterator(TCombatAbilityList::const_iterator& it,EWeaponClass cls) const
    {
        QueriedAttacker=cls;
        if(HasAbility && cls==SupportedAttacker) { it=&Ability; return true; }
        return false;
    }
};
#define FABLE_RETAIL_ASSERT(condition) ((void)0)

bool FixtureCombat::IsToBlock(const FixtureHit& hit_params) const
{
    FixtureThing* pthing_hitting = hit_params.GetPThingHitting();
    if (IS_THING_ALIVE(pthing_hitting)) {
        FixtureIntelligentPointer<const FixtureThing> ip_thing(pthing_hitting);
        if (std::find(AlwaysBlockThings.begin(), AlwaysBlockThings.end(), ip_thing) != AlwaysBlockThings.end()) {
            if (!FixtureCarrying::IsThingCarryingWeapon(GetParentCreature())) {
                FixtureCreature& creature = const_cast<FixtureCreature&>(GetParentCreature());
                creature.UnsheathePrimaryWeapon();
            }
            return true;
        }
    }
    if (!hit_params.IsBlockable())
        return false;
    if (!NCreatureMode::IsAbleToBlock(GetParentThing()))
        return false;

    FixtureThing* pattacker = hit_params.GetPThingHitting();
    FixtureThing* pweapon = hit_params.GetPWeapon();
    EWeaponClass wclass = WC_UNARMED;
    const FixtureWeapon* ptc_weapon;
    if (IS_THING_ALIVE(pweapon) && pweapon->PeekTC(&ptc_weapon))
        wclass = ptc_weapon->GetWeaponClass();

    TCombatAbilityList::const_iterator it;
    if (GetBlockAbilityIterator(it,wclass)) {
        const FixtureBlockData* pblock_base_def = GFDebugPDynamicCast(it->second.first.Get(), (const FixtureBlockData*)0);
        const FixtureCombatAbility& combat_ability = it->second.second;
        const FixtureCarrying* ptc_carrying;
        EWeaponClass defender_weapon_class = WC_UNARMED;
        if (GetParentThing().PeekTC(&ptc_carrying)) {
            FixtureThing* pdefender_weapon = ptc_carrying->GetThingInPrimarySlot();
            if (pdefender_weapon != 0) {
                const FixtureWeapon* ptc_defender_weapon;
                if (IS_THING_ALIVE(pdefender_weapon) && pdefender_weapon->PeekTC(&ptc_defender_weapon))
                    defender_weapon_class = ptc_defender_weapon->GetWeaponClass();
            }
        }
        if (!pblock_base_def->CanBlockWithWeaponClass(defender_weapon_class))
            return false;
        if (!IsBlocking() && !combat_ability.IsValid(*pblock_base_def,PeekWorld().GetWorldSeed()))
            return false;

        const FixtureThing& thing = GetParentThing();
        FixtureVector parent_facing = thing.GetPhysicsTC()->GetFacingVector();
        parent_facing.Z = 0.0f;
        parent_facing.AccurateNormalise();
        FixtureVector to_enemy_pos = parent_facing;
        if (IS_THING_ALIVE(pattacker))
            to_enemy_pos = pattacker->GetPos() - thing.GetPos();
        to_enemy_pos.Z = 0.0f;
        to_enemy_pos.AccurateNormalise();
        const float block_angle = pblock_base_def->BlockAngle / 360.0f;
        if (to_enemy_pos.Dot(parent_facing) > GFCos(block_angle / 2.0f)) {
            bool block = false;
            const FixturePerception* tc_perceive_thing;
            if (!(GetParentThing().PeekTC(&tc_perceive_thing) && tc_perceive_thing->GetPerceivedThing() == pattacker
                  && !tc_perceive_thing->IsThingLineOfSight())) {
                FABLE_RETAIL_ASSERT(IS_THING_ALIVE(ParentCreature));
                if (IsBlocking()) {
                    block = true;
                } else {
                    const FixtureHeroExperience* ptc_hero_exp;
                    if (GetParentThing().PeekTC(&ptc_hero_exp) && ptc_hero_exp->IsToAutoBlock() && !ParentCreature->IsPerformingAnyAction())
                        block = true;
                    else if (GetParentThing().GetType() != 2 && combat_ability.IsUsable())
                        block = true;
                }
            }
            return block;
        }
    }
    return false;
}

#undef FABLE_RETAIL_ASSERT

static bool Bit(unsigned mask,unsigned index) { return (mask & (1u << index)) != 0; }

static void Matrix(unsigned mask)
{
    FixtureCreature defender;
    FixtureThing attacker,attack_weapon,defend_weapon;
    FixtureWeapon hitter_class(WC_HEAVY),guard_class(WC_LIGHT);
    FixtureCarrying carrying(&defend_weapon);
    FixtureHeroExperience hero_exp(Bit(mask,11));
    FixturePerception perception(&attacker,false);
    FixtureCombat combat(defender);
    attacker.Alive=Bit(mask,0);
    const bool present=Bit(mask,1);
    if(Bit(mask,2))
        combat.AlwaysBlockThings.push_back(FixtureIntelligentPointer<const FixtureThing>(&attacker));
    defend_weapon.Weapon=&guard_class;
    attack_weapon.Weapon=&hitter_class;
    if(Bit(mask,6))
        defender.Carrying=&carrying;
    if(Bit(mask,10))
        defender.Perception=&perception;
    defender.Experience=&hero_exp;
    defender.Able=Bit(mask,4);
    defender.HasWeapon=Bit(mask,13);
    defender.Busy=Bit(mask,12);
    defender.Type=Bit(mask,14)?2:1;
    combat.Blocking=Bit(mask,7);
    combat.HasAbility=Bit(mask,5);
    combat.Ability.second.second.Valid=Bit(mask,8);
    combat.Ability.second.second.Usable=Bit(mask,15);
    attacker.Position=Bit(mask,9)?FixtureVector(5,0,7):FixtureVector(0,5,7);
    FixtureHit hit(present?&attacker:0,&attack_weapon,Bit(mask,3));

    const bool listed=present && attacker.Alive && Bit(mask,2);
    const bool can_use=hit.Blockable && defender.Able && combat.HasAbility && defender.Carrying!=0;
    const bool facing=!present || !attacker.Alive || Bit(mask,9);
    const bool obscured=present && defender.Perception!=0;
    const bool want=combat.Blocking || (hero_exp.Auto && !defender.Busy)
        || (defender.Type!=2 && combat.Ability.second.second.Usable);
    const bool expected=listed || (can_use && (combat.Blocking || combat.Ability.second.second.Valid)
        && facing && !obscured && want);
    assert(combat.IsToBlock(hit)==expected);
    assert(defender.Drawn==(listed && !defender.HasWeapon?1:0));
    assert(combat.World.Seed==(can_use && !listed && !combat.Blocking?1u:0u));
    assert(hit.Reads==(!listed && hit.Blockable && defender.Able?2:1));
    if(!listed && hit.Blockable && defender.Able)
        assert(combat.QueriedAttacker==WC_HEAVY);
}

static void EdgeCases()
{
    FixtureCreature defender;
    FixtureThing attacker,weapon;
    FixtureCombat combat(defender);
    FixtureWeapon guard_class(WC_LIGHT);
    FixtureCarrying carrying(&weapon);
    defender.Carrying=&carrying;
    weapon.Weapon=&guard_class;
    combat.SupportedAttacker=WC_UNARMED;
    combat.Blocking=true;
    FixtureHit unarmed(&attacker,0,true);
    attacker.Position=FixtureVector(5,0,0);
    assert(combat.IsToBlock(unarmed));
    combat.Data.BlockAngle=0;
    assert(!combat.IsToBlock(unarmed));
    combat.Data.BlockAngle=120;
    weapon.Alive=false;
    assert(!combat.IsToBlock(unarmed));
    weapon.Alive=true;
    weapon.Weapon=0;
    assert(!combat.IsToBlock(unarmed));
    weapon.Weapon=&guard_class;
    FixtureHit missing(0,0,true);
    assert(combat.IsToBlock(missing));
    FixturePerception mismatch(0,false);
    defender.Perception=&mismatch;
    assert(combat.IsToBlock(unarmed));
    FixturePerception visible(&attacker,true);
    defender.Perception=&visible;
    assert(combat.IsToBlock(unarmed));
}
}

int main()
{
    for(unsigned case_bits=0;case_bits<65536u;++case_bits)
        BlockFixture::Matrix(case_bits);
    BlockFixture::EdgeCases();
    puts("007348c0_TEST PASS");
    return 0;
}
