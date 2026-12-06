#ifndef FABLE_ENGINE_CTCPHOTOJOURNALCAPTURE_H
#define FABLE_ENGINE_CTCPHOTOJOURNALCAPTURE_H
#include "engine/CTCBase.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace NUISystem {class CComponent;}
// Both original complete records; native ctor/dtor/alloc confirm48-byte retail layout.
class CTCPhotojournalCapture : public CTCBase {
#ifdef FABLE_RETAIL_PHOTOJOURNAL_GET_DESCRIPTION
public:
 static CWideString FABLE_FASTCALL GetDescription(const CWideString& filename);
#endif
#ifdef FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_TAKETHEBLOODYSCREENSHOT
    // Opt-in (agent DEF, 2026-12-06, row 0x0062B550 CWorld::EATakeTheBloodyScreenshot): Ego_r.pdb + FableWin.pdb
    // ?TakeTheBloodyScreenshot@CTCPhotojournalCapture@@QAEXXZ (public), out of line at 0x0055D4C0 (landed). Declaration only.
public:
 void TakeTheBloodyScreenshot();                                   // 0x0055D4C0
#endif
#ifdef FABLE_RETAIL_PHOTOJOURNAL_CAPTION_PASS29
public:
 void OnCaptionEntered(const CWideString&);
 void ClosePhotojournalCapture();
#endif
private:
 void CreateScreen();
 CWideString Description;
 bool DiscardScreenShot;
 long FrameCounter;
 bool FirstRenderFrame,ScreenOpen;
 double LastRenderTime;
 CWideString FileName;
 std::vector<NUISystem::CComponent*> Components;
 CThing* PMannequin;
 bool WasPlayerGuiOpen;
 long TakeScreenshotAfterFrames;
};
FABLE_STATIC_ASSERT_AT(22, sizeof(CTCPhotojournalCapture)==0x48);
#endif
