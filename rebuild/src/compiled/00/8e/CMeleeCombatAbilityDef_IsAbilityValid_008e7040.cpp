// CMeleeCombatAbilityDef::IsAbilityValid(const CThing& thing) const -- the hero's combo multiplier is inside the
//   def's bounds (-1 = unbounded), the hero meets the stats package, the creature is flagged (bit 3 at +0x6c), carries
//   and fights (TCs 0x46 / 0x30, and for a flourish is in melee and the second combat test holds), its primary-slot
//   weapon class (0 without a live weapon) is one of the valid classes, and every attacker has the flourish animation
// Leaf: ?IsAbilityValid@CMeleeCombatAbilityDef@@QBE_NABVCThing@@@Z
// Retail: Fable.exe @ 0x008E7040, 588 bytes plus 4 padding bytes, `ret 4`, no frame pointer.
// Callees: CVectorMap LowerBound const 0x004365B0, the hero TC's combo multiplier 0x006D6570, CHeroAbilityStatPackage
//   IsMetBy 0x00851B50, CTCCombat 0x00733190 / 0x00733180, CTCCarrying::GetThingInPrimarySlot 0x006A1440,
//   IS_THING_ALIVE<CThing*> 0x0040DCE0, CTCWeapon::GetWeaponClass 0x005DA7F0, std::__find<const EWeaponClass*, EWeaponClass> 0x008E6FB0,
//   CDefString::GetString 0x00415D70 / operator CCharString 0x00415DD0, ~CCharString 0x0099EAE0, GetCombatManager
//   0x00661EC0, CCombatManager::GetCombatantInfo 0x006E9360, the attacker iterator ++ 0x006EF790,
//   GetCombatAnimationSet 0x00663260, CAnimationSet::AnimExists 0x005DC2E0; CAnimFilterNoGroup vtable 0x0122FFDC
//   (base 0x0122FFCC).
// Layout: Ego_r.pdb CMeleeCombatAbilityDef less 4 from Flourish on: FlourishAnimName +0x40, Flourish +0x48,
//   ValidWeaponClasses +0x50 (12-byte vector), StatsNeeded +0x68, ComboMultiplierLowerBound +0x74, UpperBound +0x78.
// B_SH_VECOVF_POD (2026-12-22): the row takes its PDB signature (const CThing&, const). Callee 0x00733180 is CTCCombat::IsInMeleeAsAttacked (was CanFlourish, which is in no PDB); the weapon classes are a std::vector. Bytes unchanged.
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_FORWARDER_FORCEINLINE
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/EWeaponClass.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "engine/CDefString.h"
#pragma optimize("t", on)
#pragma optimize("y", on)
#include "engine/ETCInterfaceType.h"
class CTCBase;
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<ETCInterfaceType,CTCBase*> > CThingComponentMap;
class CThing { public:
    unsigned char _pad00[0x20];
    std::bitset<274> UsingComponents;                       // +0x20
    CThingComponentMap Components;                            // +0x44
    unsigned char _pad54[0x6c - 0x54];
    unsigned long Flags6c;                               // +0x6c
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long type) const
    {
        // The original retained helpers index the component words with a signed shift.
        if ((UsingComponents._M_w[type >> 5] & std::bitset<274>::_S_maskbit(type)) != 0) {
            ETCInterfaceType key=(ETCInterfaceType)type;
            const CThingComponentMap* map = &Components;
            CThingComponentMap::const_iterator it = map->LowerBound(key);
            if (it == map->end() || type < it->first)
                it = map->end();
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
};
bool IsThingAliveImpl(const CThing* thing);
#pragma auto_inline(off)
// Same-TU read-only stand-ins for out-of-line retail callees that receive a local's address (IS_THING_ALIVE<CThing*>
// 0x0040DCE0 and std::__find<const EWeaponClass*, EWeaponClass> 0x008E6FB0): the address does not escape, so
// VC7.1 can reuse the dead argument slot as retail does.
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 = IS_THING_ALIVE<CThing*> (FableWin ??$IS_THING_ALIVE@PAVCThing@@@@YI_NABQAVCThing@@@Z; agentNF16)
template <> bool __fastcall IS_THING_ALIVE<CThing*>(CThing* const& thing)
{
    return thing != 0 && IsThingAliveImpl(thing);
}
#pragma auto_inline(on)
// Binding swap (owner, 2026-11-19; hand1 advisor fable3): the shared fable_string.h / engine/CDefString.h (default header: inline
//   forwarder ??B -> inline GetString) replace the local CCharString model and the made-up N_00415dd0 overload pair. In this TU the
//   explicit GetString is called out of line (0x00415D70) and AnimExists's implicit conversion argument calls ??B (0x00415DD0).

class CAnimFilterBase { public:                                 // vtable 0x0122FFCC
    virtual ~CAnimFilterBase() { }
    virtual void v01();
};
struct CAnimFilterNoGroup : CAnimFilterBase {            // vtable 0x0122FFDC
    virtual void v01();
};
class CAnimationSet {
public:
    bool AnimExists(CCharString const&a0, CAnimFilterBase const&a1) const;   // 0x005DC2E0 (Ego_r.pdb ?AnimExists@CAnimationSet@@QBE_NABVCCharString@@ABVCAnimFilterBase@@@Z)
private:    // 0x005DC2E0
};
class CCombatManager;
class CThingCreatureBase : public CThing { public:
    CCombatManager* GetCombatManager() const;            // 0x00661EC0
    const CAnimationSet& GetCombatAnimationSet() const;  // 0x00663260
};
struct SAttackerNode {                                   // STLport node of map<unsigned __int64, CThingCreatureBase*>
    long colour; SAttackerNode* parent; SAttackerNode* left; SAttackerNode* right;
    unsigned __int64 first;                              // +0x10
    CThingCreatureBase* second;                          // +0x18
};
struct CAttackerIterator {
    SAttackerNode* _M_node;
    CAttackerIterator(SAttackerNode* node) : _M_node(node) {}
    bool operator!=(const CAttackerIterator& o) const { return _M_node != o._M_node; }
    CAttackerIterator& operator++();                     // 0x006EF790
    SAttackerNode* operator->() const { return _M_node; }
};
struct CAttackerMap {
    SAttackerNode* _M_header;
    unsigned long  _M_node_count;
    unsigned long  _M_compare;
    CAttackerIterator begin() const { return CAttackerIterator(_M_header->left); }
    CAttackerIterator end() const { return CAttackerIterator(_M_header); }
};
struct CCombatantInfo {
    unsigned char _pad00[0x34];
    CAttackerMap  Attackers;                             // +0x34
};
class CCombatManager { public:
    CCombatantInfo* GetCombatantInfo(const CThingCreatureBase* thing);   // 0x006E9360
};
class CTCHeroStats { public: long GetComboMultiplier() const; };   // 0x006D6570
class CTCCarrying { public: CThing* GetThingInPrimarySlot() const; };   // 0x006A1440
class CTCCombat { public:
    bool IsInMelee() const;                              // 0x00733190
    bool IsInMeleeAsAttacked() const;                            // 0x00733180
};
class CTCWeapon { public: EWeaponClass GetWeaponClass() const; };       // 0x005DA7F0
class CHeroAbilityStatPackage { public:
    unsigned char _body[0xc];
    bool IsMetBy(const CTCHeroStats* stats) const;       // 0x00851B50
};
class CMeleeCombatAbilityDef { public:
    unsigned char           _pad00[0x40];
    CDefString              FlourishAnimName;            // +0x40
    CDefString              FlourishResponseAnimName;    // +0x44
    bool                    Flourish;                    // +0x48
    unsigned char           _pad49[0x50 - 0x49];
    std::vector<EWeaponClass> ValidWeaponClasses;        // +0x50
    unsigned char           _pad5c[0x68 - 0x5c];
    CHeroAbilityStatPackage StatsNeeded;                 // +0x68
    long                    ComboMultiplierLowerBound;   // +0x74
    long                    ComboMultiplierUpperBound;   // +0x78
    bool IsAbilityValid(const CThing& thing) const;
};

bool CMeleeCombatAbilityDef::IsAbilityValid(const CThing& thing) const
{
    const CThingCreatureBase* creature = static_cast<const CThingCreatureBase*>(&thing);
    CTCHeroStats* stats;
    if (creature->GetInterface(&stats, 0x68)) {
        long multiplier = stats->GetComboMultiplier();
        if (ComboMultiplierLowerBound != -1 && multiplier <= ComboMultiplierLowerBound)
            goto fail;
        if (ComboMultiplierUpperBound != -1 && multiplier > ComboMultiplierUpperBound)
            goto fail;
        if (!StatsNeeded.IsMetBy(stats))
            goto fail;
        if (!(creature->Flags6c & 8))
            goto fail;
        CTCCarrying* carrying;
        if (!creature->GetInterface(&carrying, 0x46))
            goto fail;
        CTCCombat* combat;
        if (!creature->GetInterface(&combat, 0x30))
            goto fail;
        if (Flourish) {
            if (!combat->IsInMelee())
                goto fail;
            if (!combat->IsInMeleeAsAttacked())
                goto fail;
        }
        CThing* weapon = carrying->GetThingInPrimarySlot();
        EWeaponClass weaponClass = WC_UNARMED;
        if (IS_THING_ALIVE<CThing*>(weapon)) {
            CTCWeapon* tc;
            if (weapon->GetInterface(&tc, 0x48))
                weaponClass = tc->GetWeaponClass();
        }
        if (std::find(ValidWeaponClasses.begin(), ValidWeaponClasses.end(), weaponClass) == ValidWeaponClasses.end())
            goto fail;
        if (FlourishAnimName.GetString().GetLength() != 0) {
            CCombatantInfo* info = creature->GetCombatManager()->GetCombatantInfo(creature);
            for (CAttackerIterator it = info->Attackers.begin(); it != info->Attackers.end(); ++it) {
                CThingCreatureBase* attacker = it->second;
                if (!((CAnimationSet*)&(attacker->GetCombatAnimationSet()))->AnimExists(FlourishAnimName, CAnimFilterNoGroup()))
                    goto fail;
            }
        }
        return true;
    }
fail:
    return false;
}