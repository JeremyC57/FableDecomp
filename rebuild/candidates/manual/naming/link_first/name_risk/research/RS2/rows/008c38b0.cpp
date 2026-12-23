// CCombatAction_WillForcePushInto::CCombatAction_WillForcePushInto(CThingCreatureBase& owner) -- the combat-action base for owner with action code 150 and the owner's "SWORD_SWING" sound pair, then this class's vtable
// Leaf: ??0CCombatAction_WillForcePushInto@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C38B0, 82 bytes, thiscall, `ret 4`, returns this. Vtable 0x012804FC.
// Identity (proven): it stores vtable 0x012804FC whose RTTI is .?AVCCombatAction_WillForcePushInto@@; FableWin.pdb ??0CCombatAction_WillForcePushInto@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x02A10D00); only caller CCombatAction_StrikeResponseMazeDoForcePush::FinishAction 0x008C2810 (landed).
// Callees: CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::GetSoundPair(const CThingCreatureBase&, const
//   CCharString&) 0x008561A0 (protected static `__fastcall`, Ego_r.pdb ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@...),
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, ~CCharString 0x0099EAE0.
//   Literal 0x0127AC80 "SWORD_SWING".
// Shape (family K041, representative 0x008C38B0): the landed H030 combat-action constructors (e.g. 0x008CA5A0) with the
//   owner-only base constructor: the literal converts to a CCharString temporary first, the CSoundPair comes back through
//   the hidden pointer, the string dies after the base call, then the vtable store.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase : public CThing { };

class CSoundPair { public:                               // a user constructor makes the 8-byte result return through the hidden pointer
    long FirstSound;
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};
class CCombatAction_WillForcePushInto : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsToFaceTarget() const;

public:
    CCombatAction_WillForcePushInto(CThingCreatureBase& owner);
    virtual ~CCombatAction_WillForcePushInto();
};
CCombatAction_WillForcePushInto::CCombatAction_WillForcePushInto(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 150, GetSoundPair(owner, "SWORD_SWING"))
{
}