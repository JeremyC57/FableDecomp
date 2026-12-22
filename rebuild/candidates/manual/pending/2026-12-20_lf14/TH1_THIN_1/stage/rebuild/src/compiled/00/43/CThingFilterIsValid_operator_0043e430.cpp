// Leaf: ??_9@$B3AE
// CThingFilter_IsValid::operator()() -- no-argument forwarder to the object's own virtual slot 1 (tail jump); returns its pointer result
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043E430, 5 bytes. Callees: virtual slot 1 (+4) of `this`.
// Label note: the propagated label says operator()(CThing*) returning bool, but every caller (0xC09D25,
// 0xC09D30, 0xC09D55 ... sort comparators) calls it with ecx only, no stack argument, and dereferences
// the returned eax as a pointer; 0x004382CD also passes its address as a callback. It is an ICF-folded
// "call virtual slot 1" body shared by several classes.
// TU: VC7.1 emits ??_9@$B3AE as a pick-any COMDAT in the landed row 0x004382C0 (CPlayerGui_PrepareForLoad_004382c0.cpp), whose unit
//   compiles the function from an in-class or header-inline body; no row is edited for it. Included below with no code of
//   its own (the Option S thin home, EXTRA_RULES 2026-12-19 night; the 0x004FB310 precedent). Option S: one retail compiland.
#include "../src/compiled/00/43/CPlayerGui_PrepareForLoad_004382c0.cpp"
