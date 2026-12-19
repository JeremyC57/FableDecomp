// CGameScriptInterface::StartLetterBox(float, float, float) -- forward to the display engine (DisplayEngine, +0x0C)
// Leaf: ?StartLetterBox@CGameScriptInterface@@IAEXMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7280, 8 bytes: `mov ecx,[ecx+0Ch] ; jmp 0x00434BA0` (the three floats pass through).
// CX1 (link-first group 1): moved off its pad forwarder stand-in onto the shared engine/CGameScriptInterface.h (the form of the next row
//   0x006E7290 EndLetterBox; opt-ins FABLE_RETAIL_CGAMESCRIPTINTERFACE_STARTLETTERBOX and FABLE_RETAIL_CDISPLAYENGINE_STARTLETTERBOXMODE).
//   Name: Ego_r.pdb 0x007104A0 + FableWin.pdb 0x02467450; the retail run Rest 0x006E71F0, EndFadeScreen 0x006E7270, this row, EndLetterBox
//   0x006E7290, Validate 0x006E72A0 is the Ego_r run 0x00710400, 0x00710490, 0x007104A0, 0x007104D0, 0x007104E0. The callee 0x00434BA0 is
//   Ego_r.pdb CDisplayEngine::StartLetterBoxMode (same parameters).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CGAMESCRIPTINTERFACE_STARTLETTERBOX
#define FABLE_RETAIL_CDISPLAYENGINE_STARTLETTERBOXMODE
#include "engine/CGameScriptInterface.h"
#include "engine/CDisplayEngine.h"

void CGameScriptInterface::StartLetterBox(float fade_in_time, float fade_out_time, float ratio)
{
    DisplayEngine->StartLetterBoxMode(fade_in_time, fade_out_time, ratio);
}
