// Leaf: ??4?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@QAEAAU01@ABU01@@Z
// SCountedRecord_00b8ec90::operator=(const SCountedRecord_00b8ec90& other) -- copy the word at +0 and, when the count block (+8) differs, release the old one (destroy and delete at zero) and take the other's object (+4) and block (counted up)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8EC90, length 78 bytes.
// The chunk label "CItem::operator=" is propagated (two byte-identical bodies); named by address. Shape: the other's object in ebx and block in edi, `this` in esi, `mov eax,esi`, `ret 4`.
// TU: VC7.1 emits ??4?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@QAEAAU01@ABU01@@Z as a pick-any COMDAT in the landed row 0x00B8F950 (stdvector_insert_00b8f950.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/b8/stdvector_insert_00b8f950.cpp"
