// CAIStateGroup_HoverKeepInArea::Alloc() -- the AI state-group factory: new CAIStateGroup_HoverKeepInArea (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase 0x008FF720 (out of line), then the CAIStateGroup_HoverKeepInArea vftable 0x0128C6F4
// Leaf: ?Alloc@CAIStateGroup_HoverKeepInArea@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009029C6, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_HoverKeepInArea@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_HoverKeepInArea) (Ego_r.pdb); vftable 0x0128C6F4 (RTTI .?AVCAIStateGroup_HoverKeepInArea@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_HoverKeepInArea's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_HoverKeepInArea` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_HoverKeepInArea.h.
//   Base chain: CAIStateGroup_HoverMovementBase (no members; its compiler-generated ctor inlines, as in retail) on CAIStateGroup_EnemyCreatureBase, whose
//     compiler-generated ctor (Ego_r + FableWin) constructs the real CIntelligentPointer<CThingCreatureBase> PTargetThing (+0x14) of the retail
//     branch (FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE), so cl keeps it out of line as retail does (0x008FF720); _VSLOTS / _RTTI_DECLS / _OVERRIDES /
//     HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS declare the bases' retail vftable slots (BEH8 vftable gate).
// Ruling 9 (BEH9): FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP declares the base slot 20 pure (retail 0x0128B8BC slot 20 = _purecall;
//   Ego_r + FableWin: protected pure intro virtual), so every emitted ??_7 (EnemyCreatureBase / HoverMovementBase included) relocates slot 20 to __purecall.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThingCreatureBase;
#include "engine/fable_ai_action_enums.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR
#define FABLE_RETAIL_CAISTATEGROUP_HOVERKEEPINAREA
#define FABLE_RETAIL_CAISTATEGROUP_HOVERKEEPINAREA_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERKEEPINAREA_R1_DECLS
#include "engine/CAIStateGroup_HoverKeepInArea.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_HoverKeepInArea::Alloc()
{
    return new CAIStateGroup_HoverKeepInArea;
}