// CTCActionUseBase::CTCActionUseBase(CThing&) -- CTCBase(owner), own class table, null action-use definition, usable
// Leaf: ??0CTCActionUseBase@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA939, 32 bytes, compiled for size. The constructors of the action-use components in the same object call it (19 calls);
//   0x0072A630 and 0x0072E690 stand in other objects and expand it, so its body was in the class header.
// Callee: CTCBase::CTCBase(CThing&) 0x00686800. Class table 0x0123F09C.
// TU: the function is inline in engine/CTCActionUseBase.h (FABLE_RETAIL_CTCACTIONUSEBASE_INLINE_CTOR). The file of 0x0072A630, which expands it, makes the copy; that file is included with no code of its own.
#include "../src/compiled/00/72/CTCActionUseBuyOrSteal_CTCActionUseBuyOrSteal_0072a630.cpp"
