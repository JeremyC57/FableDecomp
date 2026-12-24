// CScreenFilterSThingByPass::CScreenFilterSThingByPass(const CScreenFilterSThingByPass&) -- copy the script thing (its handle copy ctor), then the bypass flag
// Leaf: ??0CScreenFilterSThingByPass@@QAE@ABU0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CD2AE2, 27 bytes, thiscall, `ret 4`: `push esi ; push edi ; mov edi,[esp+0Ch] ;
//   push edi ; mov esi,ecx ; call 0x004ABE90 ; mov al,[edi+0Ch] ; mov [esi+0Ch],al ; pop edi ; mov eax,esi ; pop esi`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 452 callee "0xCD2AE2 CScreenFilterSThingByPass copy ctor"; hand452 README
//   "operator=" -> copy ctor): Ego_r.pdb CScreenFilterSThingByPass (struct, 16 bytes) = CScriptThing thing +0, bool
//   bypassSet +0xC; the callee 0x004ABE90 is the landed CScriptThing copy constructor (Ego_r ??0CScriptThing@@QAE@ABV0@@Z);
//   callers are placement copies: the landed vector<CScreenFilterSThingByPass>::push_back 0x00CD3E7B (calls at 0x00CD3E2B /
//   0x00CD3E90, which already binds ??0CScreenFilterSThingByPass@@QAE@ABU0@@Z -> 00cd2ae2) and the uninitialized-copy loop
//   0x00CD2E65 (0x00CD2E5F). It returns `this` and has no operator= return path: the landed CTavernTableDef::operator= label
//   is propagated.
// TU: the class records of Ego_r.pdb and FableWin.pdb flag this constructor as compiler-generated and retail's bytes are the member-wise copy, so it is
//   the compiler's own (engine/CScreenFilterSThingByPass.h declares none), a pick-any COMDAT that each user emits.
//   This row is an Option S thin row of the unit std::__uninitialized_copy<CScreenFilterSThingByPass*> 0x00CD2E65, whose object emits it out of
//   line (27 bytes, bytes and relocation equal to retail). The former standalone model spelled it out as an ordinary (strong) definition, which
//   clashes with the copies of 0x00CD2E65, 0x00CD2E90 and 0x00CD3DCD (LNK2005). Included below with no code of its own.
#include "../src/compiled/00/cd/global_UninitCopyCElement1600cd2ae200cd2e65_00cd2e65.cpp"
