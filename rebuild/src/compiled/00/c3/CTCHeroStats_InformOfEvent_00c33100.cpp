// CCodaObjectBase::operator delete(void*) -- the out-of-line copy of the GameCODA root class's inline operator delete: jmp _CodaFree
// Leaf: ??3CCodaObjectBase@@SAXPAX@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C33100, 5 bytes: jmp _CodaFree (0x00C3C370).
// Retail references: 32 call sites, every one in an EH unwind funclet (0x01214F40 .. 0x01216290): the cleanup of a `new` expression whose
//   constructor throws. An inline function is not inlined into a funclet, so each such TU emits this pick-any copy and the linker keeps one.
// Name: best-evidence, one-source:gamecoda-sdk (F-NFB24-10). engine/CCodaObjectBase.h declares the SDK's inline
//   `static void operator delete(void* p) { CodaFree(p); }`; GameCODA SDK 2.10 CODAApi.lib Release ApiGlobal.obj carries the COMDAT
//   ??3CCodaObjectBase@@SAXPAX@Z with the same 5 bytes (jmp _CodaFree). The funclets 0x01215020 / 0x01215040 of the two CCodaObject factories
//   0x00C3DCD0 / 0x00C3DDE0 call 0x00C33100 where their objects reference this symbol. No PDB set names it. Was the stand-in _Forward.
//   (Its neighbours 0x00C330F0 = jmp _CodaMalloc and 0x00C33110 = jmp _CodaFree, 6 funclet call sites, fit ??2CCodaObjectBase@@SAPAXI@Z and
//   ??_VCCodaObjectBase@@SAXPAX@Z; not part of this row: F-NFB25-2.)
// An inline's out-of-line copy has no source of its own: it is produced by any translation unit with a `new` of a CCodaObjectBase class under
//   C++ EH. This row takes it from the TU of CAudioSystem::CreateListenerState 0x00C3DDE0, included below (thin row).
#include "../src/compiled/00/c3/CAudioSystem_CreateListenerState_00c3dde0.cpp"
