// CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc() -- the AI state-group factory: new CAIStateGroup_MazeTutorialBattleRespondToLightning (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MazeBase::CAIStateGroup_MazeBase 0x00900720, then the CAIStateGroup_MazeTutorialBattleRespondToLightning vftable 0x0128C314
// Leaf: ?Alloc@CAIStateGroup_MazeTutorialBattleRespondToLightning@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090279B, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MazeTutorialBattleRespondToLightning@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MazeTutorialBattleRespondToLightning) (Ego_r.pdb, header assert); vftable 0x0128C314 (RTTI .?AVCAIStateGroup_MazeTutorialBattleRespondToLightning@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MazeTutorialBattleRespondToLightning's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MazeTutorialBattleRespondToLightning` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMazeTutorialBattleRespondToLightning_GetStateGroupType_0090086f.cpp, minimised, plus the landed sibling 0x0090270B's FABLE_RETAIL_MAZE_TUTORIAL_PASS29 + FABLE_RETAIL_CINTELLIGENTPOINTER (CAIStateGroup_MazeBase's real CIntelligentPointer<CThing> member: its implicit ctor is the out-of-line ??0CAIStateGroup_MazeBase@@QAE@XZ 0x00900720, as retail calls).
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CThing;                                     // CAIStateGroup_MazeBase.h names CIntelligentPointer<CThing> (forward declaration only)
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MazeTutorialBattleRespondToLightning.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MazeTutorialBattleRespondToLightning::Alloc()
{
    return new CAIStateGroup_MazeTutorialBattleRespondToLightning;
}