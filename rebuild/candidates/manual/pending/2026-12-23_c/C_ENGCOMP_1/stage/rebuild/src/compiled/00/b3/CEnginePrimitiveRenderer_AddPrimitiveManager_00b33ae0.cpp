// CEnginePrimitiveRenderer::AddPrimitiveManager(const CCountedPointer<CEnginePrimitiveManager>& manager) -- append the counted manager pointer to PrimitiveManagers (STLport push_back: copy-construct in place with the reference-count bump, or _M_insert_overflow when full), then register the raw manager with the global primitive type info
// Leaf: ?AddPrimitiveManager@CEnginePrimitiveRenderer@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B33AE0, 103 bytes, __fastcall `ret 4` (through the tail jump: the manager's Data is
//   written over the dead argument slot and RegisterPrimitiveManager pops it).
// Identity: Ego_r.pdb ?AddPrimitiveManager@CEnginePrimitiveRenderer@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z
//   at donor 0x009D44D0, immediately before ??0CEnginePrimitiveRenderer@@QAE@XZ (0x009D4550); retail has the same pair: this
//   row, then the 21 call sites all inside the next function 0x00B33B50 (the renderer ctor: each passes a copy of one of
//   the CCountedPointer manager members +0x280.. and releases it after). PrimitiveManagers = CArray<CCountedPointer<
//   CEnginePrimitiveManager> > at Ego_r +0x274 (the 12-byte STLport vector here; struct_layouts_egor.tsv).
// Callees: std::vector<CCountedPointer<CEnginePrimitiveManager> >::_M_insert_overflow 0x00B38BB0 (out of line, the
//   __false_type overload: CCountedPointer has a user copy ctor); CEnginePrimitiveTypeInfo::RegisterPrimitiveManager(
//   CEnginePrimitiveManager*) 0x00B8FAD0 (FableWin.pdb ?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo@@QAEXPAVCEngine
//   PrimitiveManager@@@Z) on the global 0x01436E84 (the established landed spelling NEngineInternal::GPPrimitiveTypeInfo; no PDB data
//   symbol).
// Shape: STLport 4.6 inline push_back (placement new with its null test, the copy ctor's `if (Info) ++Info->RefCount`),
//   CArray<T> = the engine's empty wrapper over std::vector<T>.
// TU: the file of the constructor 0x00B33B50 defines this function in front of the constructor, as retail has the two; that file is included with no code of its own.
#include "../src/compiled/00/b3/CEnginePrimitiveRenderer_CEnginePrimitiveRenderer_00b33b50.cpp"
