// CCreatureAction_CastWillGhostSwordSpell::CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase& creature, long spellLevel) -- CCombatActionBase(creature, 150, zeroed CSoundPair), SpellLevel, then the combat animation "ST_CAST_SUMMON_GHOST_SWORD"
// Leaf: ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008bbf90, 100 bytes, thiscall, `ret 8`.
// Identity (proven): it stores vtable 0x0127CE7C (RTTI .?AVCCreatureAction_CastWillGhostSwordSpell@@) after the CCombatActionBase constructor 0x00858030; Ego_r.pdb ??0CCreatureAction_CastWillGhostSwordSpell@@QAE@AAVCThingCreatureBase@@J@Z; Ego_r.pdb member SpellLevel (the last field; retail +0x114); animation literal 0x0127CFC0 "ST_CAST_SUMMON_GHOST_SWORD".
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, CCharString::CCharString(
//   const char*, long) 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0, ~CCharString 0x0099EAE0.
// Shape (family L091): the family L076 constructor with the one-creature base constructor and the member initialiser stored after
//   the vtable (retail +0x114, the class's only own member).
// Header debt: engine/CCreatureAction_CastWillGhostSwordSpell.h / CCombatActionBase.h are flat layouts without bases or methods; modelled locally.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;
class CSoundPair {                                       // Ego_r.pdb, 8 bytes
public:
    long FirstSound;                                     // +0x00
    long LastSound;                                      // +0x04
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
class CCreatureAction_CastWillGhostSwordSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;

public:
    CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase& creature, long value);
    virtual ~CCreatureAction_CastWillGhostSwordSpell();
    long SpellLevel;                                          // +0x114
};
CCreatureAction_CastWillGhostSwordSpell::CCreatureAction_CastWillGhostSwordSpell(CThingCreatureBase& creature, long value)
    : CCombatActionBase(creature, 150, CSoundPair()), SpellLevel(value)
{
    {
        CCharString name("ST_CAST_SUMMON_GHOST_SWORD", -1);
        SetCombatAnimation(name);
    }
}