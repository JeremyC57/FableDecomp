// CMapNodeAllocator::Release(PKCTRRedblackNode** node) -- hand the node to the allocator's virtual Free (slot 0) and clear the caller's pointer
// Leaf: ?Release@CMapNodeAllocator@@QAEXPAPAUPKCTRRedblackNode@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1B1E0, 22 bytes (`mov eax,[ecx] ; push esi ; mov esi,[esp+8] ; mov edx,[esi]
//   ; push edx ; call [eax] ; mov dword ptr [esi],0 ; pop esi ; ret 4`), thiscall.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 433 "0xC1B1E0 CTexture::GetNoLevels = node allocator Release"): the only
//   caller is PKCTRRedblackMap::Remove 0x00C1B7D0 (agent433), which loads the map's allocator (`mov ecx,[edi]`, the map's
//   +0 PAllocator) and passes the address of the unlinked node (`lea edx,[esp+0Ch] ; push edx ; call 0x00C1B1E0`); slot
//   0 of the allocator vtable 0x012B30EC is Free 0x00C1B320 (operator delete). Descriptive names (no PDB covers libpk).
// Label correction: the landed row was a free `long __fastcall GetNoLevels(CTexture*, int, void*)` with a dummy edx
//   (catalog "CTexture::GetNoLevels", propagated).
// TU: VC7.1 emits ?Release@CMapNodeAllocator@@QAEXPAPAUPKCTRRedblackNode@@@Z as a pick-any COMDAT in the landed row 0x00C1B7D0 (PKCTRRedblackMap_Remove_00c1b7d0.cpp), whose own TU
//   defines the body in place as `inline`; included below with no code of its own (the 0x004FB310 precedent). Owner rule 3
//   (2026-12-18, strong local copies) in its tested in-place form; the owner described the header-body form. Option S: one
//   retail compiland.
#include "../src/compiled/00/c1/PKCTRRedblackMap_Remove_00c1b7d0.cpp"
