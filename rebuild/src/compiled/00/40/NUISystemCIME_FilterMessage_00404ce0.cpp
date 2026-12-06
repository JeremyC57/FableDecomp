// NUISystem::CIME::FilterMessage(tagMSG* message) -- true when the IME UI swallows this message as a hot key (ImeUi_IgnoreHotKey)
// Leaf: ?FilterMessage@CIME@NUISystem@@SI_NPAUtagMSG@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00404CE0, 5 bytes: `jmp ImeUi_IgnoreHotKey 0x00CB2B90` (__fastcall, the message passed on in ecx).
// Identity: Ego_r.pdb 0x00404350 + FableWin.pdb 0x018BE070 ?FilterMessage@CIME@NUISystem@@SI_NPAUtagMSG@@@Z; the landed GFMain 0x00402510 binds it
//   (reloc_bindings.tsv); engine/NUISystem_CIME.h declares it.
// Callee: ImeUi_IgnoreHotKey(const MSG*) 0x00CB2B90 (Ego_r.pdb + FableWin.pdb ?ImeUi_IgnoreHotKey@@YI_NPBUtagMSG@@@Z; landed), declared by the
//   engine/ImeUi.h opt-in FABLE_RETAIL_IMEUI_IGNOREHOTKEY.
#define FABLE_RETAIL_IMEUI_IGNOREHOTKEY
#include "engine/NUISystem_CIME.h"

bool __fastcall NUISystem::CIME::FilterMessage(tagMSG* message)
{
    return ImeUi_IgnoreHotKey(message);
}