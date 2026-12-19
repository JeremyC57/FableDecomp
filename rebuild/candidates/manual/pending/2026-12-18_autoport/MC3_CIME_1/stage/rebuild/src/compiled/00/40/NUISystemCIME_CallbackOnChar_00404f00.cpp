// NUISystem::CIME::Callback_OnChar(wchar_t character) -- ImeUi character hook: give the character to the edit box the IME is attached to
// Leaf: ?Callback_OnChar@CIME@NUISystem@@SIX_W@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404F00, 21 bytes, static __fastcall (character in ecx):
//   `mov eax,[gIME+0x4C] ; test ; je ; mov edx,[eax] ; push ecx ; mov ecx,eax ; call [edx+0x244] ; ret`.
// Identity: Ego_r.pdb + FableWin.pdb ?Callback_OnChar@CIME@NUISystem@@SIX_W@Z (public static; `_W` is the native wchar_t, spelled
//   __wchar_t here). The only reference is CIME::Initialise 0x00405650 (ImeUi OnChar hook 0x0143E630).
// Layout: fable_ime.h (Ego_r.pdb CIME: PEditBox +0x4C; gIME 0x013B7CD8, so the load reads 0x013B7D24); the call is slot 145
//   (+0x244) of engine/NUISystem_CEditBox.h, AddCharacter (Ego_r.pdb ?AddCharacter@CEditBox@NUISystem@@UAEX_W@Z 0x005B94C0).
//   New manifest row (missing-code round, kit MC3_CIME_1).
#define FABLE_RETAIL_CIME
#define FABLE_RETAIL_CIME_CALLBACKS
#define FABLE_RETAIL_CIME_CALLBACKS_HOOKS
#include "fable_ime.h"
#include "engine/NUISystem_CEditBox.h"
extern NUISystem::CIME gIME;                             // 0x013B7CD8
namespace NUISystem {
void FABLE_FASTCALL CIME::Callback_OnChar(__wchar_t character)
{
    if (gIME.PEditBox)
        gIME.PEditBox->AddCharacter(character);
}
}
