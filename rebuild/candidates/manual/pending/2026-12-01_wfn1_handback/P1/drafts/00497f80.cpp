// CProgressDisplay::FormatTextForVWindow(const C2DBoxF& window, const CFontBank& font, const CWideString& text, CWideString& formatted_text,
//   C2DBoxF& formatted_window) const -- word-wrap the text for the window and return the window unchanged (false: no resize)
// Leaf: ?FormatTextForVWindow@CProgressDisplay@@ABE_NABVC2DBoxF@@ABVCFontBank@@ABVCWideString@@AAV4@AAV2@@Z
// wfn1 WN1A (2026-12-01): ported onto engine/CProgressDisplay.h (FableWin.pdb private const ?FormatTextForVWindow@CProgressDisplay@@ABE..
//   and ?WordWrapText@CProgressDisplay@@ABE?AVCWideString@@ABVC2DBoxF@@ABVCFontBank@@ABV2@@Z, 0x00497A60); was the made-up public
//   CProgressDisplayFormatTextView (QBE) model. The member functions touch no field; C2DBoxF comes from engine/C2DBoxF.h.
#include "engine/C2DBoxF.h"
#include "engine/CProgressDisplay.h"

bool CProgressDisplay::FormatTextForVWindow(
    const C2DBoxF& window,
    const CFontBank& font,
    const CWideString& text,
    CWideString& formatted_text,
    C2DBoxF& formatted_window) const
{
    formatted_text = WordWrapText(window, font, text);
    formatted_window = window;
    return false;
}
