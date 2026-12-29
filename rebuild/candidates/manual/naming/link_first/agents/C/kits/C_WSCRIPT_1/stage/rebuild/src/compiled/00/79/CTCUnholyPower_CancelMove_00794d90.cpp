// CTCUnholyPower::CancelMove() -- cancel the spell: re-arm every creature hit last frame (ResetCreatureHitState on a copy of its pointer), then finish the move
// Leaf: ?CancelMove@CTCUnholyPower@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00794D90, 203 bytes (+ int3 padding to 208), __fastcall, plain `ret`,
//   8-aligned frame (`push ebp ; mov ebp,esp ; and esp,-8`). Byte twin of CTCDivineWrath::CancelMove 0x0078F820 (only the two callees differ).
// Identity: Ego_r.pdb `?CancelMove@CTCUnholyPower@@QAEXXZ` (donor 0x00799E60, 0xD0 bytes as here); its callees are the landed
//   CTCUnholyPower::ResetCreatureHitState 0x00793E00 and CTCUnholyPower::FinishMove 0x00794C10; three external callers. The
//   catalog's "CTCUnholyPower_CancelAbilities" is descriptive.
// Callees: CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90 (two inline copy constructors of
//   CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8), CTCUnholyPower::ResetCreatureHitState(CIntelligentPointer<
//   CThingCreatureBase>) 0x00793E00 (by value, destroyed by the callee), ~CBaseIntelligentPointer 0x00A01C10,
//   CTCUnholyPower::FinishMove() 0x00794C10.
// Layout: Ego_r.pdb CTCUnholyPower::LastFrameCreaturesHit at +0x7c, retail +0x78 (the 12-byte STLport map<CThingCreatureBase*,
//   PerCreatureInfo>: header pointer, count, empty comparator); node value: key +0x10, PerCreatureInfo +0x14 whose first
//   member is ActualCreature (CIntelligentPointer<CThingCreatureBase>).
// Shape: `end()` in a named local, the loop with `++it` = the expanded _Rb_global<bool>::_M_increment; per entry a named copy of
//   ActualCreature is copied again into the by-value argument and destroyed after the call.
// Two switches are scaffolding (size mode for one copy each; the unit is speed-optimized, so operator++ 0x00793A00 has its 62 bytes):
//   FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27: _Rb_global<bool>::_M_increment as at 0x004292C0 (44 bytes, 54 without it);
//   FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32: the deleting destructor of CIntelligentPointer<CThingCreatureBase> as at
//   0x004D6915 (28 bytes, 30 without it).
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ADDANDCOPYTC
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT
#define FABLE_RETAIL_CENVIRONMENT_DEFAULTTHEME
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "engine/CThingCreatureBase.h"
#include "engine/CTCUnholyPower.h"

void CTCUnholyPower::CancelMove()
{
    std::map<CThingCreatureBase*, PerCreatureInfo>::iterator end = LastFrameCreaturesHit.end();
    for (std::map<CThingCreatureBase*, PerCreatureInfo>::iterator it = LastFrameCreaturesHit.begin(); it != end; ++it) {
        CIntelligentPointer<CThingCreatureBase> creature = it->second.ActualCreature;
        ResetCreatureHitState(creature);
    }
    FinishMove();
}
