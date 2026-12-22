// CIDrawEnvironmentTextureSet::~CIDrawEnvironmentTextureSet() -- free the blend array, then the texture array
// Leaf: ??1CIDrawEnvironmentTextureSet@@QAE@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B5B00, length 36 bytes.
// Callee: free @ 0x00BFEA14 (twice).
// Identity: the manifest label "CSystemRegistry::~CSystemRegistry" is propagated over byte-identical
// bodies. This one is the element destructor that 0x006B6390 hands to `eh vector destructor iterator`
// (0x00401400: element size 0x18, 3 elements, 6 rows of 0x1F4 bytes) inside the environment-theme code
// (0x006B63C0 is CEnvironmentThemeDef::operator=). The PDB class with that layout is
// CIDrawEnvironmentTextureSet { CArray<long> Textures; CArray<float> Blends; } -- the PDB's 16-byte
// CArray puts Blends at +0x10; the retail CArray is three pointers, so Blends sits at +0x0c and the
// record is 0x18 bytes, matching the iterator's element size.
//
// Shape: two member objects with the inline CArray destructor (`if (first) free(first)`), destroyed in
// reverse declaration order (+0x0c, then +0x00 -- the last one through `mov esi,[esi]`).
extern "C" void __cdecl free(void* block);       // 0x00BFEA14

#include "rebuild_abi.h"
#include "engine/CIDrawEnvironmentTextureSet.h"

// Implicit destructor (owner decision 2026-12-19, all four conditions):
//   1. PDB flag: Ego_r.pdb and FableWin.pdb both list ~CIDrawEnvironmentTextureSet as compiler-generated (compgen=1), so the class declares none.
//   2. Retail bytes: 0x006B5B00 stores no vftable; it is two null-tested frees.
//   3. Match: the implicit form is RELOCATION_MATCH, 36 bytes, identical to the copies the shared headers emit in other rows.
//   4. Name: ??1CIDrawEnvironmentTextureSet@@QAE@XZ is in the FableWin.pdb name set. The class has no virtual function, hence no vftable to check.
// Fidelity: scaffolding, not retail: the harness only makes VC7.1 emit the destructor out of line, through the
// `eh vector destructor iterator` call that 0x006B6390 also makes. It has no retail address.
void DestroyTextureSets_006b5b00(CIDrawEnvironmentTextureSet* p) { delete[] p; }
