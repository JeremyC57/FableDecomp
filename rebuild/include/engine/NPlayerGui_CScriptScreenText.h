#ifndef FABLE_ENGINE_NPLAYERGUI_CSCRIPTSCREENTEXT_H
#define FABLE_ENGINE_NPLAYERGUI_CSCRIPTSCREENTEXT_H
// NPlayerGui::CScriptScreenText (account C, 2026-12-27): one entry of CPlayerGui::ScriptScreenText (+0x324). All members are public in the class records
// of Ego_r.pdb (0x18 bytes, the size in Fable.exe too) and FableWin.pdb.
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CRGBColour.h"
namespace NPlayerGui {
class CScriptScreenText {
public:
    CWideString   Text;                                                  // +0x00
    C2DVector     VPos;                                                  // +0x04
    CRGBColour    Colour;                                                // +0x0c
    CCharString   FontName;                                              // +0x10
    unsigned long FrameAdded;                                            // +0x14
};
}
FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CScriptScreenText) == 0x18);
#endif // FABLE_ENGINE_NPLAYERGUI_CSCRIPTSCREENTEXT_H
