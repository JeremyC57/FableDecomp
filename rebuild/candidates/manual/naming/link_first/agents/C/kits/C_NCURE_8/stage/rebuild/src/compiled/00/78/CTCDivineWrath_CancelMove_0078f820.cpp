// CTCDivineWrath::CancelMove() -- cancel the spell: re-arm every creature hit last frame (ResetCreatureHitState on a copy of its pointer), then finish the move
// Leaf: ?CancelMove@CTCDivineWrath@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0078F820, 203 bytes (+ int3 padding to 208), __fastcall, plain `ret`,
//   8-aligned frame (`push ebp ; mov ebp,esp ; and esp,-8`). Byte twin of CTCUnholyPower::CancelMove 0x00794D90 (only the two callees differ).
// Identity: Ego_r.pdb `?CancelMove@CTCDivineWrath@@QAEXXZ` (donor 0x00795500, 0xD0 bytes as here); its callees are the landed
//   CTCDivineWrath::ResetCreatureHitState 0x0078E900 and CTCDivineWrath::FinishMove 0x0078F6E0; three external callers. The
//   catalog's "CTCDivineWrath_CancelAbilities" is descriptive.
// Callees: CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90 (two inline copy constructors of
//   CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8), CTCDivineWrath::ResetCreatureHitState(CIntelligentPointer<
//   CThingCreatureBase>) 0x0078E900 (by value, destroyed by the callee), ~CBaseIntelligentPointer 0x00A01C10,
//   CTCDivineWrath::FinishMove() 0x0078F6E0.
// Layout: Ego_r.pdb CTCDivineWrath::LastFrameCreaturesHit at +0x7c, retail +0x78 (the 12-byte STLport map<CThingCreatureBase*,
//   PerCreatureInfo>: header pointer, count, empty comparator); node value: key +0x10, PerCreatureInfo +0x14 whose first
//   member is ActualCreature (CIntelligentPointer<CThingCreatureBase>).
// Shape: `end()` in a named local (spilled to the aligned frame: ebp is the frame pointer), the loop rotated with `++it`
//   the inlined STLport `_Rb_global<bool>::_M_increment`; per entry a named copy of ActualCreature is copied again into
//   the by-value argument and destroyed after the call. The `and esp,-8` frame needs `__declspec(align(8))` on the loop
//   copy (a plain copy, a default-constructed local assigned, or a temporary argument all give an ebp-allocated `end`
//   and no aligned frame; the temporary is also elided into the argument slot).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32       // the ??_G copy 0x004D6915 is size code
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27  // the _M_increment copy 0x004292C0 is size code
#define FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"

void CTCDivineWrath::CancelMove()
{
    MapOfCreaturesToPerCreatureInfo::iterator end = LastFrameCreaturesHit.end();
    for (MapOfCreaturesToPerCreatureInfo::iterator it = LastFrameCreaturesHit.begin(); it != end; ++it) {
        __declspec(align(8)) CIntelligentPointer<CThingCreatureBase> creature = (*it).second.ActualCreature;
        ResetCreatureHitState(creature);
    }
    FinishMove();
}
