// CAIStateGroup_MazeTutorialBattleTeleport::CAIStateGroup_MazeTutorialBattleTeleport() -- compiler-generated default constructor: base CAIStateGroup_MazeBase() @ 0x00900720, then this class's vftable
// Leaf: ??0CAIStateGroup_MazeTutorialBattleTeleport@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090082B, 18 bytes: push esi ; mov esi,ecx ; call CAIStateGroup_MazeBase::CAIStateGroup_MazeBase ; mov dword ptr [esi],offset
//   CAIStateGroup_MazeTutorialBattleTeleport::`vftable' (0x0128C2D8) ; mov eax,esi ; pop esi ; ret.
// Binder port (agent DEF68, 2026-12-09, run maze3; PRIORITY beh60 line 0x0090082B / 0x0090088F / 0x009007C7): the row modelled its base as a row-local
//   `CAIStateGroupBehaviourBase` and so bound the base constructor call as ??0CAIStateGroupBehaviourBase@@QAE@XZ, which is the name of another function
//   (0x009009A7). The base is CAIStateGroup_MazeBase (RTTI .?AVCAIStateGroup_MazeTutorialBattleTeleport@@ : CAIStateGroup_MazeBase; constructor 0x00900720, landed self
//   ??0CAIStateGroup_MazeBase@@QAE@XZ).
// TU: the constructor is compiler-generated (no PDB lists a user constructor; engine/CAIStateGroup_MazeTutorialBattleTeleport.h declares none), emitted as a COMDAT by the
//   unit that constructs the class, CAIStateGroup_MazeTutorialBattleTeleport::Alloc 0x00902777, included below with no code of its own (the BEH66 uJB 0x008E3700 form).
#include "../src/compiled/00/90/CAIStateGroupMazeTutorialBattleTeleport_Alloc_00902777.cpp"
