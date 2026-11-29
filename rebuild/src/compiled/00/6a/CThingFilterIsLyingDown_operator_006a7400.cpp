
// Leaf: _Cons_val_pair_morph_c@4
// _Cons_val forwarding thunk: MSVC folded this pair-construction helper
// into a tail call to an identical-shape helper (linker/codegen ICF-style
// fold of two _Cons_val<...> instantiations with the same layout as the
// sibling at 006a7140).
// Bytes: mov ecx,[esp+4] ; call target ; ret 4
//
// The thunk itself is __stdcall taking one pointer argument (so the
// compiler loads that argument from the stack and cleans up 4 bytes on
// return), and it forwards that same pointer as the ecx ("this") argument
// of the real callee, which is __fastcall.

// Naming (NF481 gen): 0x0085F2B0 ?IsLyingDown@NCreatureMode@@YI_NABVCThing@@@Z (was @Real_Cons_val_pair_morph_c@4, FREE)
class CThing;  // NF481: forward declaration
namespace NCreatureMode { bool __fastcall IsLyingDown(CThing const &); }  /* NF481: PDB declaration (bodiless, r3) */

extern "C" void __stdcall Cons_val_pair_morph_c(void* ptr)
{
    NCreatureMode::IsLyingDown(*reinterpret_cast<CThing const*>(ptr));
}