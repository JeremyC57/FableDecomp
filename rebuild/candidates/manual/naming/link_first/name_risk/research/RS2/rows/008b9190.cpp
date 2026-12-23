// CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& owner, CThing& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_ScreamerDrainOutOf@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B9190, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x012620C4.
// Identity (proven): it stores vtable 0x012620C4 whose RTTI is .?AVCCreatureAction_ScreamerDrainOutOf@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_ScreamerDrainOutOf@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (donor 0x029F4D50);
//   no direct callers (an out-of-line inline COMDAT).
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
class CCreatureAction_ScreamerDrainOutOf : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;

public:
    CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& owner, CThing& target);
    virtual ~CCreatureAction_ScreamerDrainOutOf();
};
CCreatureAction_ScreamerDrainOutOf::CCreatureAction_ScreamerDrainOutOf(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
{
}