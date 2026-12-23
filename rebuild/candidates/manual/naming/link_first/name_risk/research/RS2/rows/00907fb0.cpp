// CCreatureAction_TrollWhackGroundBase::CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& owner, CThingCreatureBase& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00907FB0, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x0128E0EC.
// Identity (proven): it stores vtable 0x0128E0EC whose RTTI is .?AVCCreatureAction_TrollWhackGroundBase@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@0@Z (donor 0x02B415C0);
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
class CCharString;
class CThingCreatureBase : public CThing { };
class CSoundPair {                                       // Ego_r.pdb: two sound ids, zeroed by the inline constructor
public:
    CSoundPair() : FirstSound(0), LastSound(0) { }
    long FirstSound;
    long LastSound;
};
class CCreatureAction_TrollWhackGroundBase : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
protected:
    virtual void InitAnimation();
    virtual bool GetEffectName(CCharString &) const;

public:
    CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& owner, CThingCreatureBase& target);
    virtual ~CCreatureAction_TrollWhackGroundBase();
};
CCreatureAction_TrollWhackGroundBase::CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
{
}