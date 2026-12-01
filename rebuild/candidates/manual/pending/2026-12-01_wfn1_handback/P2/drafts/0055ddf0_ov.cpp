// CTCPhotojournalCapture::OpenPhotojournalCapture() -- keep the next screenshot (DiscardScreenShot = false), then build the capture screen
// Leaf: ?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055DDF0, 9 bytes: `mov byte ptr [ecx+10h],0 ; jmp CreateScreen 0x0055DC00`.
// Identity (WN1B, 2026-12-01; header-lane probe on an overlay): Ego_r.pdb ?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ
//   (donor 0x005D7190, directly before GetInterfaceType 0x005D71A0, as retail 0x0055DDF0 sits directly before GetInterfaceType
//   0x0055DE00) and FableWin.pdb (0x023E2BC0, directly before CreateScreen); the body writes DiscardScreenShot (+0x10, engine/
//   CTCPhotojournalCapture.h: CTCBase 0xC + CWideString Description) and tail-calls the private CreateScreen (?CreateScreen@
//   CTCPhotojournalCapture@@AAEXXZ, 0x0055DC00's self), which only a member can call. Was the free stand-in
//   ?CEditInputProcessCopyPaste_AddToInterface@@YIXPAVCEditInputProcessCopyPaste@@@Z calling ?AddToInterfaceBase@@YIX...@Z.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_PHOTOJOURNAL_OPEN
#include "engine/CTCPhotojournalCapture.h"

void CTCPhotojournalCapture::OpenPhotojournalCapture()
{
    DiscardScreenShot = false;
    CreateScreen();
}
