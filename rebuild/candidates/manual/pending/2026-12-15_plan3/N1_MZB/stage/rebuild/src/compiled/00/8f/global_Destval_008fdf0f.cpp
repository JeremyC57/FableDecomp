// CAIStateGroup_MazeBase::~CAIStateGroup_MazeBase() -- the implicit destructor: PTargetThing (CIntelligentPointer<CThing> +0x14, the inline
//   ~CIntelligentPointer: ~CBaseIntelligentPointer 0x00A01C10), then the base ~CAIStateGroupBase (tail jump 0x008FD288); no vtable store.
// Leaf: ??1CAIStateGroup_MazeBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FDF0F, 19 bytes: push esi ; mov esi,ecx ; lea ecx,[esi+14h] ; call 0x00A01C10 ; mov ecx,esi ; pop esi ;
//   jmp 0x008FD288.
// Identity: Ego_r.pdb ai_brain_tables.obj proc 33 CAIStateGroup_MazeBase::~CAIStateGroup_MazeBase (27 B) and FableWin.pdb Debug ai_brain_tables.obj
//   proc 644 ??1CAIStateGroup_MazeBase@@UAE@XZ; the class declares no destructor (implicit, public virtual through CAIStateGroupBase). Its
//   callers are the deleting destructors of CAIStateGroup_MazeBase (0x00900744) and of its eight derived maze state groups (0x00900776,
//   0x009007AB, 0x009007DD, 0x0090080F, 0x00900841, 0x00900873, 0x009008A5, 0x009026CB; vftable slot 0 of each, RTTI), whose implicit
//   destructors add no member. Kit N1_MZB respelt it from @FableDestVal_008fdf0f@4 (a free fastcall stand-in with a flat host model).
// TU: VC7.1 emits the implicit destructor as a pick-any COMDAT in a TU that destroys a CAIStateGroup_MazeBase out of line. 0x00900744 does so on
//   the shared header, byte- and relocation-equal to retail, so this row is an Option S thin row of it, included below by its exact-case file
//   name with no code of its own (the 0x0090010E pattern, r470a).
#include "../src/compiled/00/90/CAIStateGroupMazeBase_scalardeletingdestructor_00900744.cpp"
