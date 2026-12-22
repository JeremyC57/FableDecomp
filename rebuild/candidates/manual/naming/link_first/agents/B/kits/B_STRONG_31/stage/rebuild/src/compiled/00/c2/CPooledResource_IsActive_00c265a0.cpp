// CPooledResource::IsActive() -- whether the resource's state word (+0x74) is 1 (active)
// Leaf: ?IsActive@CPooledResource@@QAEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C265A0, 11 bytes: xor eax,eax ; cmp word ptr [ecx+74h],1 ; sete al ; ret
// Identity (descriptive): the landed CPooledResource::Release 0x00C265B0 binds ?IsActive@CPooledResource@@QAEJXZ to this
//   address (its state 1/2 setters are 0x00C26560 / 0x00C26580); slots 1 and 4 of vtable 0x012B3FDC (0x00C265E0,
//   0x00C26630) call it before deactivating. The catalog's "CManager::GetKeyPressed" is a propagated label.
// Shape: a long result of `==` gives `xor eax,eax ; cmp ; sete al`.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x00C265B0, whose file holds the body; this row adds no code. Likely one source file, not proven (libpk has no
//   PDB): one address run, and the callers only match when the compiler has seen this body.
#include "../src/compiled/00/c2/CPooledResource_Release_00c265b0.cpp"
