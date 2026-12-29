// Leaf: ?IsDummyTypeLegal@CAIStateGroup_ApprenticeHero@@IAE_NJ@Z
// CAIStateGroup_ApprenticeHero::IsDummyTypeLegal(long dummy_type) -- is the practice dummy of this type free?
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00929F70, length 68 bytes (+ int3 padding).
// No callees. Globals: three "dummy in use" bools @ 0x013BAE18 / 0x013BAE19 / 0x013BAE1A
// (one per dummy type 0..2). A three-case switch (`sub eax,0 ; je ; dec ; je ; dec ; je`)
// returns `!g_used` for each type (`xor eax,eax ; test cl,cl ; sete al`) and false for any
// other value (`xor al,al`), `ret 4`; `this` is not used.
// Unit: thin row of 0x0092A0C0: that file holds the three functions of the practice dummies, for retail expands IsDummyTypeLegal in the other two.
#include "../src/compiled/00/92/CAIStateGroupApprenticeHero_GetDummy_0092a0c0.cpp"
