// CCreatureAction_LeapLong::Clone() const -- a copy of the action
// Leaf: ?Clone@CCreatureAction_LeapLong@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B8900, 59 bytes, thiscall, slot 11 of the class table 0x0127A9EC (RTTI .?AVCCreatureAction_LeapLong@@).
// Name: Ego_r.pdb and FableWin.pdb. Callees: operator new (0x118 bytes), the base's copy constructor ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0.
// Shape: the class's implicit copy constructor, expanded in place: base copy, this class's table, then the one byte Landed at +0x114.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCREATUREACTION_LEAPLONG_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_LEAPLONG_NATURAL_TAIL
#include "engine/CCreatureAction_LeapLong.h"

CCreatureActionBase* CCreatureAction_LeapLong::Clone() const
{
    return new CCreatureAction_LeapLong(*this);
}
