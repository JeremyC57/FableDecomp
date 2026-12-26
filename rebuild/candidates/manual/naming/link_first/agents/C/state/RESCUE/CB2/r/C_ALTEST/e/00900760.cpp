// Leaf: ??0CAIStateGroup_MazeRangedCombat@@QAE@XZ
// CAIStateGroup_MazeRangedCombat::Alloc() -- the AI state-group factory: new CAIStateGroup_MazeRangedCombat (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MazeBase::CAIStateGroup_MazeBase 0x00900720 (out of line), then the CAIStateGroup_MazeRangedCombat vftable 0x0128C1E8
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009026E7, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MazeRangedCombat@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MazeRangedCombat) (Ego_r.pdb, header assert); vftable 0x0128C1E8 (RTTI .?AVCAIStateGroup_MazeRangedCombat@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MazeRangedCombat's default ctor compiler-generated, so the header declares none and
//   `new CAIStateGroup_MazeRangedCombat` inlines the implicit one, as retail does. Layout: engine/CAIStateGroup_MazeRangedCombat.h, new add-only
//   branch FABLE_RETAIL_CAISTATEGROUP_MAZERANGEDCOMBAT_VIRTUAL_MODEL on the MazeBase VIRTUAL_MODEL branch (the landed MazeTutorialBattle 0x00902753 form;
//   FABLE_RETAIL_MAZE_TUTORIAL_PASS29 gives MazeBase its real CIntelligentPointer<CThing> PTargetThing, so the base ctor stays out of line, 0x00900720).
// BEST AFTER run rs1 (agent BEH9): vftable slot 11 0x00954470 binds ?IsRunnable@CAIStateGroup_MazeRangedCombat@@UAE_NXZ, rs1's respelling of the landed row.
#define FABLE_RETAIL_CAISTATEGROUP_MAZERANGEDCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing;                                                            // PTargetThing's pointee (CIntelligentPointer<CThing>)
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MazeRangedCombat.h"


#pragma optimize("",on)
namespace {
void* ReferenceConstructor() { return new CAIStateGroup_MazeRangedCombat; }   // Fidelity: scaffolding, not retail; unused: a use of the constructor in speed mode
}
#pragma optimize("s",on)
