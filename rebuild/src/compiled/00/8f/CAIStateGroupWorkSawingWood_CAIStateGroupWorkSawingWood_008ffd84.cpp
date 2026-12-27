// CAIStateGroup_WorkSawingWood::CAIStateGroup_WorkSawingWood() -- base CAIStateGroupBase(), own vtable, then the PSawhorse member (CIntelligentPointer<CThingObject>, +0x15)
// Leaf: ??0CAIStateGroup_WorkSawingWood@@QAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FFD84, 36 bytes, thiscall, `ret'. A real function in the AI state-group TU, which
//   retail compiled without function alignment (odd start addresses, `pop ecx' cleanups throughout 0x008FD000..0x00903xxx); the
//   catalog's "CAIStateGroupBehaviourBase::CAIStateGroupBehaviourBase" is propagated across the byte-identical ctor bodies.
// Identity: stores own vtable 0x0128BCBC (RTTI .?AVCAIStateGroup_WorkSawingWood@@, rtti-vtables.tsv; its slot 0 is the landed scalar deleting
//   destructor right after this body); member vtable 0x0125A858 = RTTI .?AV?$CIntelligentPointer@VCThingObject@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_WorkSawingWood@@QAE@XZ. Sole caller: the factory thunk 0x009024D2 (`operator new(0x48)` then `jmp` here; 0x48 = the Ego_r.pdb class size).
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255 (??0CAIStateGroupBase@@QAE@XZ), CBaseIntelligentPointer::CBaseIntelligentPointer
//   0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of CAIStateGroup_WorkSawingWood::Alloc 0x009024C4 writes it, together with
//   the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupWorkSawingWood_Alloc_009024c4.cpp"
