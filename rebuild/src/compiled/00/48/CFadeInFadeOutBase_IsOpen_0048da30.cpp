// CFadeInFadeOutBase::IsOpen() const -- fully open: active and neither fading in (Opening) nor fading out (Closing)
// Leaf: ?IsOpen@CFadeInFadeOutBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0048DA30, oracle length 28 bytes.
// Retail bytes:  cmp byte ptr [ecx],0 ; je F ; mov al,[ecx+0Dh] ; test al,al ; jne F ; mov al,[ecx+0Ch] ; test al,al ; jne F ; mov eax,1 ; ret ; F: xor eax,eax ; ret
// engine/CFadeInFadeOutBase.h (PDB): +0x00 bool Active, +0x0C bool Closing, +0x0D bool Opening.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x00496B10 + FableWin.pdb 0x01A688F0 ?IsOpen@CFadeInFadeOutBase@@QBE_NXZ, the spelling all ten retail
//   call sites bind at 0x0048DA30 (header note: 0x0048E81F ... 0x00788858); was the same test on a made-up derived view with a `long` result.
// Form: the in-class body of engine/CFadeInFadeOutBase.h (FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN branch, as the landed caller 0x0082B7E0 includes
//   it), emitted here as a pick-any COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES
//   home", the r16 / 0x008C3510 form). 0x0082B7E0 emits the same copy (comdat_cmp IDENTICAL).
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#include "engine/CFadeInFadeOutBase.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CFadeInFadeOutBase::*IsOpenPtr)() const;
IsOpenPtr AddressOfIsOpen() { return &CFadeInFadeOutBase::IsOpen; }
}
