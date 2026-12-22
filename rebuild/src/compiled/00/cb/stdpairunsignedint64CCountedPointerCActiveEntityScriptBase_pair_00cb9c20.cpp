// Leaf: ??0?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@QAE@ABU01@@Z
// SCountedRecord_00cb9c20::SCountedRecord_00cb9c20(const SCountedRecord_00cb9c20& other) -- copy a 0x10-byte record: two words, the object pointer at +8 and the count block at +0xc (its reference count incremented when present)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB9C20, length 48 bytes.
// The chunk label "CItem::CItem" is propagated (a CItem-like record without the +0x10 word); named by address. Shape: `this` returned in eax, `other` in ecx, `inc dword ptr [ecx]`, `ret 4`.
// TU: VC7.1 emits ??0?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@QAE@ABU01@@Z as a pick-any COMDAT in the landed row 0x00CBD700 (std_introsortloop_00cbd700.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/cb/std_introsortloop_00cbd700.cpp"
