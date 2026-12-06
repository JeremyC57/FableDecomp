// CTCPhotojournalCapture::OpenPhotojournalCapture() -- open the photojournal capture screen: keep the next screenshot (DiscardScreenShot
// = false), then build the screen
// Leaf: ?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055DDF0, 9 bytes, thiscall: `mov byte ptr [ecx+10h],0 ; jmp CreateScreen`.
// Name: Ego_r.pdb 0x005D7190 ?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ (one PDB; Ego_r orders ClosePhotojournalCapture /
//   OnCaptionEntered / OpenPhotojournalCapture with the same body); its caller CPlayer::InitModeTakePhotojournalScreenshot 0x00636A80 reaches
//   it on the hero's CTCPhotojournalCapture. Was the free stand-in ?CEditInputProcessCopyPaste_AddToInterface@@YIXPAVCEditInputProcessCopyPaste@@@Z
//   under a propagated catalog label (CEditInputProcessCopyPaste::AddToInterface).
// Member: DiscardScreenShot +0x10 (Ego_r.pdb CTCPhotojournalCapture, after CTCBase and Description; engine/CTCPhotojournalCapture.h).
// Callee: ?CreateScreen@CTCPhotojournalCapture@@AAEXXZ 0x0055DC00 (private; the landed row's Leaf).
#define FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_OPENPHOTOJOURNALCAPTURE
#include "engine/CTCPhotojournalCapture.h"

void CTCPhotojournalCapture::OpenPhotojournalCapture()
{
    DiscardScreenShot = false;
    CreateScreen();
}
