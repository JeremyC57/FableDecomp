// Leaf: ??0CAnimComponentStrikeResponseAnim@@QAE@XZ
// CAnimComponentStrikeResponseAnim::CAnimComponentStrikeResponseAnim() -- root base count set to 1, own vtable (0x01255828), then the ResponseAnimName CCharString at +8 default-constructed (@ 0x0099E4B0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005DF900, length 28 bytes.
// Callees: CCharString::CCharString() @ 0x0099E4B0.
// Layout from engine/CAnimComponentStrikeResponseAnim.h (0xc bytes): vptr, +4 unnamed, +8
// ResponseAnimName. The +4 store of 1 precedes the vtable store, so it belongs to an inlined
// base constructor (a counted root whose own vtable store is dead and dropped).
// The body stands in the class (engine/CAnimComponentStrikeResponseAnim.h). FableWin.pdb has the function behind its first user
//   CAnimationEntry::StatRegisterClass, between the functions made on demand; in Fable.exe it stands among them too, before GetType 0x005DF920
//   and Alloc 0x005DF930.
// Thin row: the file of Alloc 0x005DF930 makes the function.
#include "../src/compiled/00/5d/CAnimComponentStrikeResponseAnim_Alloc_005df930.cpp"
