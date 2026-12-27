// CAIStateGroup_MazeDefensiveMeleeCombat::Alloc() -- the AI state-group factory: new CAIStateGroup_MazeDefensiveMeleeCombat (operator new 0x00BFEA1A, 0x24 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MazeBase::CAIStateGroup_MazeBase 0x00900720, then the CAIStateGroup_MazeDefensiveMeleeCombat vftable 0x0128C224
// Leaf: ?Alloc@CAIStateGroup_MazeDefensiveMeleeCombat@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090270B, 36 bytes (/Os: push esi ; push 0x24 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MazeDefensiveMeleeCombat@@SIPAVCAIStateGroupBase@@XZ; push 0x24 = sizeof(CAIStateGroup_MazeDefensiveMeleeCombat) (Ego_r.pdb, header assert); vftable 0x0128C224 (RTTI .?AVCAIStateGroup_MazeDefensiveMeleeCombat@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MazeDefensiveMeleeCombat's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MazeDefensiveMeleeCombat` inlines the implicit one, as retail does. Preamble: the landed includer CAIStateGroupMazeDefensiveMeleeCombat_GetStateGroupType_009007a4.cpp, minimised (each dropped line leaves the preprocessed class unchanged).
//   Base: CAIStateGroup_MazeBase (its ctor is compiler-generated in Ego_r + FableWin too) constructs a real CIntelligentPointer<CThing>
//   PTargetThing (+0x14), so retail calls it out of line (0x00900720); FABLE_RETAIL_MAZE_TUTORIAL_PASS29 gives the base that real member
//   (the opaque default lets cl inline it to CAIStateGroupBase(): same bytes, wrong call target -- strict leaf RELOC_CONFLICT, attempt 1).
#define FABLE_RETAIL_CAISTATEGROUP_MAZEDEFENSIVEMELEECOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CThing;                                                            // PTargetThing's pointee (CIntelligentPointer<CThing>)
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MazeDefensiveMeleeCombat.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MazeDefensiveMeleeCombat::Alloc()
{
    return new CAIStateGroup_MazeDefensiveMeleeCombat;
}