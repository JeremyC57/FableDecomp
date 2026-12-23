// CCreatureAction_InterruptableMidAttack::CCreatureAction_InterruptableMidAttack(CThingCreatureBase& owner, CThing& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_InterruptableMidAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008AE160, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x01262EDC.
// Identity (proven): it stores vtable 0x01262EDC whose RTTI is .?AVCCreatureAction_InterruptableMidAttack@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_InterruptableMidAttack@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (donor 0x008EB600);
//   callers CGameScriptInterface::EntitySetAttackThingImmediately 0x008A8EB0 (landed) and CAIStateGroup_VersusRockTroll::Update 0x00962D50.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Shape (family K036, representative 0x008AE160): the CSoundPair() temporary's two zero words before the pushes, the base
//   call, the vtable store -- the landed CCreatureAction_CastBattleCharge 0x008CE290 base call without derived members.
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CThing.h"
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase : public CThing { };
class CSoundPair {                                       // Ego_r.pdb: two sound ids, zeroed by the inline constructor
public:
    CSoundPair() : FirstSound(0), LastSound(0) { }
    long FirstSound;
    long LastSound;
};
class CCreatureAction_InterruptableMidAttack : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsPartOfComboChain() const;

public:
    CCreatureAction_InterruptableMidAttack(CThingCreatureBase& owner, CThing& target);
    virtual ~CCreatureAction_InterruptableMidAttack();
};
CCreatureAction_InterruptableMidAttack::CCreatureAction_InterruptableMidAttack(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
{
}