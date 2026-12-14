// Naming (wfr3 C06 u26): the callee 0x0085F010 is the static __fastcall ?IsKnockedDown@NCreatureMode@@YI_NABVCThing@@@Z (Ego_r.pdb /
//   FableWin.pdb; engine/NCreatureMode.h FABLE_RETAIL_NCREATUREMODE_QUERIES), was the stand-in member M::Check_0085f010 (thiscall):
//   both pass the thing in ecx, so the bytes are unchanged.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00954130 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?HasEnemyBeenKnockedDown@CAIStateGroup_MazeBase@@IAE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#include "engine/CThing.h"
#include "engine/CAIStateGroup_MazeBase.h"
#include "engine/NCreatureMode.h"

bool CAIStateGroup_MazeBase::HasEnemyBeenKnockedDown()
{
    if (NCreatureMode::IsKnockedDown(*PTargetThing)) return true;
    return false;
}
