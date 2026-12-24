// CGPUScratchBufferTextureManager::CResourceEntry::CResourceEntry(const CResourceEntry&) -- memberwise copy constructor of the 44-byte scratch-buffer resource entry
// Leaf: ??0CResourceEntry@CGPUScratchBufferTextureManager@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F37970, length 73 bytes.
// Callees: none.
// Identity: the manifest label CPreTransposedBoneMatrix::Set is propagated (that class is 48 bytes). The only
// caller is the vector fill-insert 0x00F381F0 (`T tmp(value)` into its frame, 44-byte elements by the
// 0x2E8BA2E9 reciprocal), reached from CGPUScratchBufferTextureManager::AllocResourceEntry 0x00F372B0; the
// Ego_r.pdb CResourceEntry is 0x2c bytes: ResourceType, Texture, Surface, PageIndex, Dimensions (C2DExtentsI),
// NoLevels, PixelFormat, MultiSampleType, UseageFlags, MemoryPool.
// Shape: `mov eax,ecx` (returns this) then eleven dword moves through edx in member order.
// TU: the class records of Ego_r.pdb and FableWin.pdb flag this constructor as compiler-generated, so the class declares none and the compiler writes the
//   member-wise copy (member by member, since C2DExtentsI has a user-declared copy constructor in the PDB), a pick-any COMDAT that each user emits. This row is an
//   Option S thin row of the unit std::uninitialized_fill_n<CResourceEntry*> 0x00F37AD0, whose object emits it out of line (73 bytes, equal to
//   retail). The former standalone model spelled it out as an ordinary (strong) definition, which clashes with that copy (LNK2005).
#include "../src/compiled/00/f3/std_uninitializedfilln_00f37ad0.cpp"
