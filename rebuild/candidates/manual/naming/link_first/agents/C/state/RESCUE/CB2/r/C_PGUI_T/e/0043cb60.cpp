// CTBaseSingletonNoDefaultAlloc<CPlayerGui>::`scalar deleting destructor'(unsigned int) -- the template's empty inline virtual destructor,
//   this copy from one translation unit
// Leaf: ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043CB60, oracle length 31 bytes: restores the class's vtable (0x01231720, RTTI
//   .?AV?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@), frees the object when bit 0 of the flag is set (operator delete 0x00BFE9BC) and
//   returns `this`; no ??1 call, so the destructor is inline and empty.
// Header port (NF524, 2026-11-30; R522-3): the template of engine/CTBaseSingletonNoDefaultAlloc.h under HP28's
//   FABLE_RETAIL_SINGLETON_INLINE_DTOR (the virtual destructor inline and empty). Self ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z
#include "../src/compiled/00/43/CPlayerGui_CPlayerGui_0043b570.cpp"
