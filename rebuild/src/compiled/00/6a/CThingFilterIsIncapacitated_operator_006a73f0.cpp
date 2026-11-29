// Cons_val_pair_morph_b (retail 0x006a73f0)
// Leaf: _Cons_val_pair_morph_b@4
// Thiscall-forwarding thunk: takes a single pointer argument off the stack
// (as pushed by the caller), moves it into ECX, and tail-calls the real
// pair-value constructor helper at retail 0x0085f0c0 (this-in-ecx), then
// pops the one stack argument (ret 4).
//
// Retail bytes: 8b 4c 24 04   mov ecx,[esp+4]
//               e8 c7 7c 1b 00 call 0x0085f0c0
//               c2 04 00      ret 4

struct MorphPair; // opaque; only address is ever touched by this thunk

// Real constructor helper, __fastcall (this in ECX, no stack args) so the
// call site matches the retail `call` + no extra pushes, and the callee's
// own `ret` (not modeled here) cleans nothing else up.
// Naming (NF481 gen): 0x0085F0C0 ?IsIncapacitated@NCreatureMode@@YI_NABVCThing@@@Z (was @MorphPair_CtorHelper@4, FREE)
class CThing;  // NF481: forward declaration
namespace NCreatureMode { bool __fastcall IsIncapacitated(CThing const &); }  /* NF481: PDB declaration (bodiless, r3) */

extern "C" void __stdcall Cons_val_pair_morph_b(MorphPair* _Ptr)
{
    NCreatureMode::IsIncapacitated(*reinterpret_cast<CThing const*>(_Ptr));
}