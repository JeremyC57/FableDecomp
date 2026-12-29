// CAIStateGroup_MazeTutorialBattleTeleport::Alloc() -- the AI state-group factory: new CAIStateGroup_MazeTutorialBattleTeleport (operator new 0x00BFEA1A, 0x30 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MazeBase::CAIStateGroup_MazeBase 0x00900720, then the CAIStateGroup_MazeTutorialBattleTeleport vftable 0x0128C2D8
// Leaf: ?Alloc@CAIStateGroup_MazeTutorialBattleTeleport@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902777, 36 bytes (/Os: push esi ; push 0x30 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MazeTutorialBattleTeleport@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_MazeTutorialBattleTeleport) (Ego_r.pdb, header assert); vftable 0x0128C2D8 (RTTI .?AVCAIStateGroup_MazeTutorialBattleTeleport@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MazeTutorialBattleTeleport's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MazeTutorialBattleTeleport` inlines the implicit one, as retail does. Header: the add-only FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT_VIRTUAL_MODEL
//   opt-in (agent BEH59). Preamble: the landed sibling CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc 0x0090279B's.
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing;                                     // CAIStateGroup_MazeBase.h names CIntelligentPointer<CThing> (forward declaration only)
#include "engine/CAIStateGroup_MazeTutorialBattleTeleport.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MazeTutorialBattleTeleport::Alloc()
{
    return new CAIStateGroup_MazeTutorialBattleTeleport;
}

#ifdef _MSC_VER
#pragma optimize("", on)     // ??_G of CIntelligentPointer<CThing> (0x004A9710) is speed code in Fable.exe; VC7.1 gives a template copy the mode at the end of the file
#endif
