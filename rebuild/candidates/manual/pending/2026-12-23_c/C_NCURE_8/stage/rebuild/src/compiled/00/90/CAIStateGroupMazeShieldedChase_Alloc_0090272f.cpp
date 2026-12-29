// CAIStateGroup_MazeShieldedChase::Alloc() -- the AI state-group factory: new CAIStateGroup_MazeShieldedChase (operator new 0x00BFEA1A, 0x20 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MazeBase::CAIStateGroup_MazeBase 0x00900720, then the CAIStateGroup_MazeShieldedChase vftable 0x0128C260
// Leaf: ?Alloc@CAIStateGroup_MazeShieldedChase@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090272F, 36 bytes (/Os: push esi ; push 0x20 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MazeShieldedChase@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MazeShieldedChase) (Ego_r.pdb, header assert); vftable 0x0128C260 (RTTI .?AVCAIStateGroup_MazeShieldedChase@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MazeShieldedChase's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the header declares none and
//   `new CAIStateGroup_MazeShieldedChase` inlines the implicit one, as retail does. Header: FABLE_RETAIL_CAISTATEGROUP_MAZESHIELDEDCHASE_VIRTUAL_MODEL (the landed Maze sibling Allocs' preamble,
//   e.g. MazeRangedCombat::Alloc 0x009026E7) plus FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC for the Alloc declaration.
#define FABLE_RETAIL_CAISTATEGROUP_MAZESHIELDEDCHASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CThing;                                     // CAIStateGroup_MazeBase.h names CIntelligentPointer<CThing> (forward declaration only)
#include "engine/CAIStateGroup_MazeShieldedChase.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MazeShieldedChase::Alloc()
{
    return new CAIStateGroup_MazeShieldedChase;
}

#ifdef _MSC_VER
#pragma optimize("", on)     // ??_G of CIntelligentPointer<CThing> (0x004A9710) is speed code in Fable.exe; VC7.1 gives a template copy the mode at the end of the file
#endif
