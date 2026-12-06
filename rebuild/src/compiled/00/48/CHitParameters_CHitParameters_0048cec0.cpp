// CInputProcessZTarget::~CInputProcessZTarget() -- the compiler-generated virtual destructor: destroys PTarget (+0x38, CIntelligentPointer
//   0x00A01C10), releases PHeroCombatDef (+0x30, CDefPointer), destroys PCreature (+0x28), then the base ~CAInputProcess (0x00A0D3D0, a tail jump)
// Leaf: ??1CInputProcessZTarget@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0048CEC0, 51 bytes, thiscall; called by ??_GCInputProcessZTarget@@UAEPAXI@Z 0x0048CEA0 (vftable slot 0).
// Identity (agent DEF, 2026-12-06): FableWin.pdb ??1CInputProcessZTarget@@UAE@XZ (player.obj, the CPlayer TU); the members it destroys are
//   Ego_r.pdb CInputProcessZTarget (64 bytes): PCreature CIntelligentPointer +0x28, PHeroCombatDef CDefPointer +0x30, PTarget
//   CIntelligentPointer +0x38, last to first. Was ??1CHitParameters@@QAE@XZ on a row-local model whose base dtor was bound through
//   the stand-in ??1CHitParametersBase_00a0d3d0@@QAE@XZ (nf303 census entry 51, STANDIN); the real CHitParameters has its intelligent
//   pointers at +0x50 / +0x58 (Ego_r.pdb), not +0x28 / +0x38.
// TU: VC7.1 emits the implicit ??1CInputProcessZTarget@@UAE@XZ as a pick-any COMDAT beside ??_G, only in a TU whose code stores the vptr.
//   0x00488D10 ?InitInterfaces@CPlayer@@AAEXXZ constructs CInputProcessZTarget (vftable store), so this function is produced by that
//   translation unit, included below with no code of its own (the nf251 0x00B2AB10 / Option S thin-row pattern, as 0x0048B560).
#include "../src/compiled/00/48/CPlayer_InitInterfaces_00488d10.cpp"
