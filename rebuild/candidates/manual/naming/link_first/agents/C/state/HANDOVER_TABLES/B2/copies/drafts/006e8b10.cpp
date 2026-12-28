// CDefendingCombatantInfo::CProng::Reset() -- clear POccupier: `POccupier = CIntelligentPointer<CThingCreatureBase>(0)` through a converting frame temporary
// Leaf: ?Reset@CProng@CDefendingCombatantInfo@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E8B10, 66 bytes, thiscall, plain `ret`.
// Identity (probable): no xrefs; FableWin.pdb ?Reset@CProng@CDefendingCombatantInfo@@QAEXXZ is CProng's only no-argument mutator; the landed CCombatRing::Reset 0x006E8B60 runs exactly this body (`POccupier = CIntelligentPointer<CThingCreatureBase>(0)`, vtable 0x0123E7D8, member +0x14) inlined on every 28-byte prong of Prongs; PDB POccupier is CIntelligentPointer<CThingCreatureBase> at +20; neighbours are CCombatRing members.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90 (twice), GetPItem 0x00A01B50,
//   ~CBaseIntelligentPointer 0x00A01C10; the temporary's CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8.
// Shape (family K015, representative 0x006E8B10): the inline converting constructor (base ctor, vtable store, SetPItem(0)),
//   the inline operator= `SetPItem(other.GetPItem())` into the member, then the base destructor called directly (the
//   derived destructor is implicit) -- the landed CAIStateGroup_EnemyCreatureBase::Cleanup 0x0091D850 / CCombatRing::Reset
//   0x006E8B60 form.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // ??_G 0x004D6915 is size code in Fable.exe, this unit is speed code
#define FABLE_RETAIL_C3DVECTOR_PACKED   // CProng::Prong stands at +0x01
#include "engine/CThingCreatureBase.h"   // the converting constructor needs the base classes of the pointee
#include "engine/C3DVector.h"
class CDefendingCombatantInfo {
public:
    class CProng {                                       // Ego_r.pdb, 28 bytes
    public:
        void Reset();
        bool Blocked;                                    // +0x00
        C3DVector Prong;                                 // +0x01
        long ProngBlockageTimer;                         // +0x10
        CIntelligentPointer<CThingCreatureBase> POccupier;   // +0x14
    };
};

void CDefendingCombatantInfo::CProng::Reset()
{
    POccupier = CIntelligentPointer<CThingCreatureBase>(0);
}