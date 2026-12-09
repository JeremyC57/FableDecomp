// CAIStateGroup_CreatureRangedCombat2::IsRunnable() -- the creature carries a projectile weapon and its attack component names a best target: remember it and require IsAbleToFire
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091EB60, length 198 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::GetWorld @ 0x008FCFC0, NCreatureAI::CIsRunnableModuleCarryingProjectileWeapon::IsRunnable
// (slot 0 of vtable 0x0128FFD4 = 0x00982890, called through the vtable of the local), CVectorMap<ETCInterfaceType,
// CTCBase*>::LowerBound @ 0x004365B0 (type 8), component slot 29 (+0x74), IsBestTargetForAttack(CThing*, CThing*) @ 0x00864840
// (__fastcall), CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase*) @ 0x00668B60 (emitted out of line in
// this TU), CBaseIntelligentPointer GetPItem/SetPItem/dtor @ 0x00A01B50/0x00A01B90/0x00A01C10, IsAbleToFire @ 0x0091EA70.
// Shape: the 12-byte module local {vptr, world, creature}; the creature is read before the GetPWorld call (arguments
// right to left) and the member stores precede the vtable store (novtable base ctor). The module is a temporary (a named local
// gets its own slot and a direct call); the intelligent pointer is a named local in its own block (a temporary reuses the
// out-of-line ctor's eax) and shares the module's slot. Layout: PTargetThing +0x14 (Ego_r.pdb CAIStateGroup_CreatureRangedCombat2).
// Leaf: ?IsRunnable@CAIStateGroup_CreatureRangedCombat2@@MAE_NXZ
// NF561 (2026-11-30, NF554-1 slot-named row, slot 11 of the CAIStateGroup_CreatureRangedCombat2 vftable): onto
//   engine/CAIStateGroup_CreatureRangedCombat2.h (FABLE_RETAIL_CREATURE_RANGED_COMBAT2_PASS27 declares the protected virtual IsRunnable, the
//   private IsAbleToFire const and PTargetThing a CIntelligentPointer<CThingCreatureBase> +0x14) over CAIStateGroupBase.h (GetWorld from
//   FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD); Ego_r.pdb / FableWin.pdb ?IsRunnable@CAIStateGroup_CreatureRangedCombat2@@MAE_NXZ.
//   The row-local CThing / module / attack-target / pointer models stay (shape-critical, NF557-3). Second check (NF542-2): the Ego_r twin 0x00942440 calls GetWorld, the module virtual, LowerBound, the attack-target virtual, IsBestTargetForAttack, the pointer ctor / SetPItem / GetPItem / SetPItem / dtor, IsAbleToFire (`ret`), FableWin 0x02C17B50 the same order with debug wrappers; slot 13 (ret 8) of vftable 0x0128C814 is agree_pdb. Was the row-local public non-virtual ?IsRunnable@CAIStateGroup_CreatureRangedCombat2@@QAE_NXZ.
// beh71 bind668 (2026-12-09): the out-of-line pointer constructor 0x00668B60 is the shared
// CIntelligentPointer<CThingCreatureBase>(CThingCreatureBase*) (FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE), Ego_r.pdb and
// FableWin.pdb ??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z; was the row-local made-up
// ??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CREATURE_RANGED_COMBAT2_PASS27
#include "fable_compiler.h"
class CThing;

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#include "engine/CIntelligentPointer.h"


class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;                                  // +0x00
    SEntry* last;                                   // +0x04
    const SEntry* LowerBound(const ETCInterfaceType& type) const;           // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing
{ public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    unsigned char _pad_0x4c[0x91 - 0x4c];
    unsigned char m_flags91;                        // +0x91 bit 0: dead

    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE const CInterfaceMap::SEntry* FindEntry(long type)    // the entry; `->component` read at the call site
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::SEntry* it = map->LowerBound(key);
        CInterfaceMap::SEntry* end = map->last;
        const CInterfaceMap::SEntry* sel;
        if (it == end)
            sel = end;
        else if (it->first <= type)
            sel = it;
        else
            sel = end;
        return sel;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(long type, T** out)
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
        {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::SEntry* it = map->LowerBound(key);
            if (it == map->last || type < it->first)
                it = map->last;
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CAIBrain
{ public:
    unsigned char _pad0[0x18];
    CThing* Creature;                               // +0x18
};

class CWorld;
#include "engine/CAIStateGroup_CreatureRangedCombat2.h"

namespace NCreatureAI
{
    struct __declspec(novtable) CIsRunnableModule  // members set by the novtable base ctor, before the derived vtable store
    {
        CWorld* World;                              // +0x04
        CThing* Creature;                           // +0x08
        CIsRunnableModule(CWorld* world, CThing* creature) : World(world), Creature(creature) { }
        virtual bool IsRunnable() const = 0;
    };
    struct CIsRunnableModuleCarryingProjectileWeapon : CIsRunnableModule   // vtable 0x0128FFD4
    {
        CIsRunnableModuleCarryingProjectileWeapon(CWorld* world, CThing* creature) : CIsRunnableModule(world, creature) { }
        virtual bool IsRunnable() const;            // slot 0: 0x00982890 (called through the known vtable: `call [0x0128FFD4]`)
    };
}

struct CTCAttackTarget                              // interface type 8 component
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual CThing* GetTarget();                    // slot 29 (+0x74)
};

// Naming (NF481 gen): 0x00864840 ?IsBestTargetForAttack@NCreatureAI@@YI_NABVCThingAICreature@@PBVCThingCreatureBase@@@Z (was ?IsBestTargetForAttack@@YI_NPAVCThing@@0@Z, FREE)
class CThingAICreature;  // NF481: forward declaration
class CThingCreatureBase;  // NF481: forward declaration
namespace NCreatureAI { bool __fastcall IsBestTargetForAttack(CThingAICreature const &, CThingCreatureBase const *); }  /* NF481: PDB declaration (bodiless, r3) */   // 0x00864840

bool CAIStateGroup_CreatureRangedCombat2::IsRunnable()
{
    if (NCreatureAI::CIsRunnableModuleCarryingProjectileWeapon(&GetWorld(), PBrain->Creature).IsRunnable()
        && PBrain->Creature->HasTC(8))
    {
        CThing* target = ((CTCAttackTarget*)PBrain->Creature->FindEntry(8)->second)->GetTarget();
        if (target && NCreatureAI::IsBestTargetForAttack(*reinterpret_cast<CThingAICreature const*>(PBrain->Creature), reinterpret_cast<CThingCreatureBase const *>(target)))
        {
            {
                CIntelligentPointer<CThingCreatureBase> item((CThingCreatureBase*)target);
                ((CBaseIntelligentPointer&)PTargetThing).SetPItem((CBaseObject*)(((CThing*)item.GetPItem())));
            }
            if (IsAbleToFire())
                return true;
        }
    }
    return false;
}