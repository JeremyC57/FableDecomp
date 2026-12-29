// NUISystem::CIME::ResetToDefaultSettings() -- reset the IME UI appearance (colours, sizes, caret) to the built-in defaults
// Leaf: ?ResetToDefaultSettings@CIME@NUISystem@@SIXXZ
// Retail: Fable.exe @ 0x00404A90, 147 bytes, plain `ret`, no `this`. Catalog label `$E2` is wrong: the callers are the
// CIME constructor (0x00404F20 / 0x00405A30 zero EnableIME, WindowHandle, IsInitialised, the 16-dword Appearance and
// PEditBox, then tail-call / call this) and the global CIME's dynamic initializer 0x01219E90 (calls this with no ecx, then
// atexit). Ego_r.pdb names the static, no-argument CIME member ?ResetToDefaultSettings@CIME@NUISystem@@SIXXZ (`SI`: static
// __fastcall); CIME::LoadIMESettings (the "SymbolColor" / "CandColorBase" / ... / "CaretYMargin" readers at 0x004053F8 on)
// writes the same block.
// Body: writes the 0x40-byte IMEUI_APPEARANCE at 0x013B7CE4 member by member: the DirectX SDK ImeUi defaults
// (symbolColorOff 0x404040, symbolColorText 0xff000000, symbolHeight 24, symbolTranslucence 0xa0, candColorBase
// 0xffffffff, candColorBorder 0xff000000, compColorInput 0xffff00, ..., compTranslucence 0x80, caretWidth 2,
// caretYMargin 1), symbolFont NULL.
// Layout: Ego_r.pdb IMEUI_APPEARANCE (0x40, 19 members, symbolFont +0x10) in the shared fable_ime.h. The block is the member Appearance (+0x0C) of the
// global CIME object gIME at 0x013B7CD8 (?gIME@@3VCIME@NUISystem@@A in all three PDBs).
// Shape: /O2 (16-aligned entry).
#define FABLE_RETAIL_CIME
#include "fable_ime.h"
extern NUISystem::CIME gIME;                 // 0x013B7CD8

void FABLE_FASTCALL NUISystem::CIME::ResetToDefaultSettings()
{
    gIME.Appearance.symbolColor            = 0;
    gIME.Appearance.symbolColorOff         = 0x404040;
    gIME.Appearance.symbolColorText        = 0xff000000;
    gIME.Appearance.symbolHeight           = 24;
    gIME.Appearance.symbolTranslucence     = 0xa0;
    gIME.Appearance.symbolPlacement        = 0;
    gIME.Appearance.symbolFont             = 0;
    gIME.Appearance.candColorBase          = 0xffffffff;
    gIME.Appearance.candColorBorder        = 0xff000000;
    gIME.Appearance.candColorText          = 0;
    gIME.Appearance.compColorInput         = 0xffff00;
    gIME.Appearance.compColorTargetConv    = 0xff;
    gIME.Appearance.compColorConverted     = 0xff00;
    gIME.Appearance.compColorTargetNotConv = 0xff0000;
    gIME.Appearance.compColorInputErr      = 0xff0000;
    gIME.Appearance.compTranslucence       = 0x80;
    gIME.Appearance.compColorText          = 0;
    gIME.Appearance.caretWidth             = 2;
    gIME.Appearance.caretYMargin           = 1;
}
