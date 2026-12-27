#ifndef FABLE_ENGINE_CTCPHOTOJOURNALCAPTURE_H
#define FABLE_ENGINE_CTCPHOTOJOURNALCAPTURE_H
#include "engine/CTCBase.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace NUISystem {class CComponent;}
// Both original complete records; native ctor/dtor/alloc confirm48-byte retail layout.
class CTCPhotojournalCapture : public CTCBase {
#ifdef FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_VTABLE
    // Opt-in: the class with its virtual functions, table 0x0124C4B4 (29 slots; access and order of Ego_r.pdb and FableWin.pdb).
public:
    CTCPhotojournalCapture(CThing& thing);                               // 0x0055D520
    virtual ETCInterfaceType GetInterfaceType() const;                   // slot 21, 0x0055DE00
    virtual CCharString GetClassTypeName() const;                        // slot 22, 0x0055DE10
    virtual ~CTCPhotojournalCapture();                                   // 0x0055D590; slot 0 is the deleting destructor 0x0055DE40
    virtual void OnCreate();                                             // slot 4, 0x0055CFA0
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info);   // slot 11, 0x0055D5D0
    virtual void GlobalUpdate(bool paused);                              // slot 26, 0x0055D4D0
    virtual bool HasGlobalUpdate();                                      // slot 28, 0x0055DE30
    void TakeQuickScreenshot();                                          // 0x0055D180
#endif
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
#ifdef FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_OPENPHOTOJOURNALCAPTURE
    // Opt-in (agent DEF, 2026-12-06, row 0x00636A80 CPlayer::InitModeTakePhotojournalScreenshot): Ego_r.pdb 0x005D7190
    // ?OpenPhotojournalCapture@CTCPhotojournalCapture@@QAEXXZ (public), out of line at 0x0055DDF0 (9 bytes: DiscardScreenShot = false, then
    // `jmp` CreateScreen 0x0055DC00; Ego_r orders ClosePhotojournalCapture / OnCaptionEntered / OpenPhotojournalCapture, 16 bytes before
    // GetInterfaceType); one PDB (Ego_r). Landed under the free stand-in ?CEditInputProcessCopyPaste_AddToInterface@@YIXPAVCEditInputProcessCopyPaste@@@Z
    // (catalog "CEditInputProcessCopyPaste::AddToInterface", propagated): agent DEF NAME_FIXES.tsv. Declaration only.
public:
 void OpenPhotojournalCapture();                                   // 0x0055DDF0
#endif
#ifdef FABLE_RETAIL_CTCPHOTOJOURNALCAPTURE_DESTROYSCREEN
    // Opt-in (agent DEF, 2026-12-06, row 0x0062B4D0 CWorld::EAClosePhotoCapture): Ego_r.pdb 0x005D6910 + FableWin.pdb 0x023E2EB0
    // ?DestroyScreen@CTCPhotojournalCapture@@QAEXXZ (public), out of line at 0x0055D6C0 (landed, this spelling). Declaration only.
public:
 void DestroyScreen();                                             // 0x0055D6C0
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
