// CBlurredAttitudesDef::CBlurredAttitudesDef() -- the default constructor: the parent-def bases inline over CResource, the own vtable, the
//   empty Attitudes vector
// Leaf: ??0CBlurredAttitudesDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C4D0, 60 bytes, thiscall, plain `ret`; stores ??_7CBlurredAttitudesDef@@6B@ 0x0125B8AC.
// Name: Ego_r.pdb + FableWin.pdb ??0CBlurredAttitudesDef@@QAE@XZ. Both PDBs mark it compiler-generated (R1): the owner declares no ctor
//   (FABLE_RETAIL_CBLURREDATTITUDESDEF_IMPLICIT_CTOR, agent DEF14), so this is the implicit ctor's COMDAT, emitted by the owner TU.
// Model (agent DEF13, 2026-12-06; PRIORITY def14 blur, the last-but-one ??1CParentDefClassBase debt row): Option S thin row of the ported owner
//   TU 0x0067C520 (same unit), which emits this implicit ctor and every COMDAT of the CBlurredAttitudesDef definition TU in retail's form (see
//   its header). Was a second definition of the same ctor (attempt A of DEF12: the two-argument resize an unbound undefined reference).
#include "../src/compiled/00/67/CBlurredAttitudesDef_scalardeletingdestructor_0067c520.cpp"

#pragma optimize("s", on)
#pragma inline_depth(0)
template std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector();
#pragma inline_depth()
#pragma optimize("", on)
