// CAIStateGroup_MazeTutorialBattleUseShield::Alloc() -- the AI state-group factory: new CAIStateGroup_MazeTutorialBattleUseShield (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MazeBase::CAIStateGroup_MazeBase 0x00900720, then the CAIStateGroup_MazeTutorialBattleUseShield vftable 0x0128C350
// Leaf: ?Alloc@CAIStateGroup_MazeTutorialBattleUseShield@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009027BF, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MazeTutorialBattleUseShield@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MazeTutorialBattleUseShield) (Ego_r.pdb, header assert); vftable 0x0128C350 (RTTI .?AVCAIStateGroup_MazeTutorialBattleUseShield@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MazeTutorialBattleUseShield's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MazeTutorialBattleUseShield` inlines the implicit one, as retail does. Preamble: the landed sibling CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc 0x0090279B's (same base, same form).
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLEUSESHIELD_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CThing;                                     // CAIStateGroup_MazeBase.h names CIntelligentPointer<CThing> (forward declaration only)
#include "engine/CAIStateGroup_MazeTutorialBattleUseShield.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MazeTutorialBattleUseShield::Alloc()
{
    return new CAIStateGroup_MazeTutorialBattleUseShield;
}
#ifdef _MSC_VER
#pragma optimize("", on)     // the copy of ??_GCIntelligentPointer<CThing> (0x004A9710) is SPEED code in Fable.exe; VC7.1 gives it the mode at the end of the file
#endif
