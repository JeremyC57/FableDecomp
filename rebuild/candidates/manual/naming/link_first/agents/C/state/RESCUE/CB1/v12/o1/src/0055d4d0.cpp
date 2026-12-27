// CTCPhotojournalCapture::GlobalUpdate(bool) -- counts the frames to the screenshot, takes it, and opens the HUD again when it was open
// Leaf: ?GlobalUpdate@CTCPhotojournalCapture@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055D4D0, thiscall, `ret 4`; slot 26 of the class table 0x0124C4B4. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCPhotojournalCapture::TakeQuickScreenshot 0x0055D180, CPlayerGui::Open 0x004374B0. Data: the instance pointer of CPlayerGui 0x013B8790.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_VTABLE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_OPEN
#include "engine/CTCPhotojournalCapture.h"
#include "engine/CPlayerGui.h"

void CTCPhotojournalCapture::GlobalUpdate(bool)
{
    if (FrameCounter < 20) {
        if (++FrameCounter == 18) {
            TakeQuickScreenshot();
            if (WasPlayerGuiOpen)
                CPlayerGui::Get().Open();
        }
    }
    if (TakeScreenshotAfterFrames > -1)
        --TakeScreenshotAfterFrames;
    if (TakeScreenshotAfterFrames == 0)
        TakeQuickScreenshot();
}
