// CThingPhysical::InternalModifyHealth(float delta, bool allowDeath) -- apply a health delta: invulnerability cheats, boss phase floor, def minimum, death floor, observer notifications
// Leaf: ?InternalModifyHealth@CThingPhysical@@AAEXM_N@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +4.
// Retail: ?InternalModifyHealth@CThingPhysical@@AAEXM_N@Z (private). Callees: CTCBoss::GetCurrentPhase 0x7AED10, GetMinHealthForPhase 0x7AEE40,
//   TC4 0x57A753 (catalog label AddSuccessfulBlockParry is wrong: hero health observer), TC9 0x7EA270 (label AddExclusiveObserver is wrong: flag setter),
//   SetAsFrameUpdated 0x4C7C40; LowerBound non-const 0x40F020 (TC 4/9), const 0x4365B0 (TC 0xad).
// Layout: retail CThing is 0x10 smaller and CThingPhysical a further 0x8 smaller than the PDB view: MaxHealth/Health/flag bits sit at
//   +0xb0/+0xb4/+0xbc (fld [esi+0xb4], test byte [esi+0xbc]) where the PDB has +0xc8/+0xcc/+0xd4; the shared header's +0xb4 "Scale" does not fit retail.
// Name fix (agentNF6 2026-11-10): CTCBoss::GetBossPhase 0x007AED10 is ?GetBossPhase@CTCBoss@@QBEJXZ (Ego_r.pdb / FableWin.pdb), was GetCurrentPhase / non-const.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CTCBoss { public:                                            // TC 0xad
    unsigned char _pad00[0x0c];
    void* PPhases;                                          // +0x0c
    unsigned char _pad10[0x11];
    bool Active;                                            // +0x21
    long GetBossPhase() const;                           // 0x007AED10
    float GetMinHealthForPhase(long phase) const;           // 0x007AEE40
};
struct CTCHeroHealthObserver {                              // TC 4
};
class CTCTargeted { public:                                      // TC 9
    unsigned char _pad00[0x0c];
    unsigned long Flags;                                    // +0x0c
public:
    void SetTargetingFlags(unsigned long);   // 0x007EA270
};
struct CThingPhysicalDef {
    unsigned char _pad00[0x54];
    float MinimumHealth;                                    // +0x54
};
namespace NGlobalConsole { extern bool HeroGodMode; }   // 0x013B86C7 (Ego_d)
namespace NGlobalConsole { extern bool EnemyGodMode; }   // 0x013B86C8 (Ego_d)
class CThing
{
public:
    void SetAsFrameUpdated();   // 0x004C7C40
};

class CThingPhysical : public CThing { public:
    unsigned char _pad00[0x10];
    unsigned char ThingClass;                               // +0x10 (1 creature, 2 player)
    unsigned char _pad11[0x0f];
    unsigned long m_presentBits[9];                         // +0x20
    CInterfaceMap m_interfaces;                             // +0x44
    unsigned char _pad54[0x1c];
    const CThingPhysicalDef* PBaseDef;                      // +0x70
    unsigned char _pad74[0xb0 - 0x74];
    float MaxHealth;                                        // +0xb0
    float Health;                                           // +0xb4
    unsigned char _padb8[4];
    unsigned char Damageable : 1;                           // +0xbc
    unsigned char Killable : 1;
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        return (it == map->end() || interfaceType < it->first ? map->end() : it)->second;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long interfaceType) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        return (it == map->end() || interfaceType < it->first ? map->end() : it)->second;
    }
private:
    void InternalModifyHealth(float delta, bool allowDeath);
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0057A753 ?OnHealthModified@CTCHeroStats@@QAEXXZ (was ?OnHealthChanged@CTCHeroHealthObserver@@QAEXXZ)
class CTCHeroStats { public: void OnHealthModified(); };
void CThingPhysical::InternalModifyHealth(float delta, bool allowDeath)
{
    if (delta < 0.0f) {
        if (ThingClass == 2 && NGlobalConsole::HeroGodMode)
            return;
        if (ThingClass == 1 && NGlobalConsole::EnemyGodMode)
            return;
        if (!Damageable)
            return;
    }
    Health += delta;
    if (HasTC(0xad)) {
        const CTCBoss* boss = (const CTCBoss*)static_cast<const CThingPhysical*>(this)->GetTC(0xad);
        if (boss->Active && boss->PPhases) {
            float minimum = boss->GetMinHealthForPhase(boss->GetBossPhase());
            if (minimum > Health)
                Health = minimum - 1.0f;
        }
    }
    if (Health < PBaseDef->MinimumHealth)
        Health = PBaseDef->MinimumHealth;
    float floor = (allowDeath && Killable && !HasTC(0x84)) ? 0.0f : 1.0f;
    if (floor > Health)
        Health = floor;
    else if (Health > MaxHealth)
        Health = MaxHealth;
    if (ThingClass == 2) {
        if (HasTC(4))
            reinterpret_cast<CTCHeroStats*>(((CTCHeroHealthObserver*)GetTC(4)))->OnHealthModified();
    } else if (ThingClass == 1) {
        if (Health <= 0.0001f && HasTC(9)) {
            CTCTargeted* observable = (CTCTargeted*)GetTC(9);
            if (observable->Flags & 2)
                observable->SetTargetingFlags(observable->Flags & ~2);
        }
    }
    SetAsFrameUpdated();
}