#ifndef FABLE_ENGINE_NPLAYERGUI_CDRAWNPCNAME_H
#define FABLE_ENGINE_NPLAYERGUI_CDRAWNPCNAME_H
// NPlayerGui::CDrawNPCName (new, chunk 765): RTTI .?AVCDrawNPCName@NPlayerGui@@, single base NPlayerGui::CDrawBase at +0 (rtti_bases.tsv).
// Ego_r.pdb members (52 bytes): Name (CWideString) +0x2C, ScreenShotMessageCounter +0x30, 4 lower in retail on the 0x28-byte CDrawBase:
// Name +0x28, ScreenShotMessageCounter +0x2C; sizeof 0x30. Ego_r donor order SetName 0x00699420, IsShowingScreenshotMessage 0x00699430,
// ShowScreenshotMessage 0x00699480, Draw 0x006994A0 = retail 0x00657230, 0x00657240, 0x00657280, 0x006572A0. CPlayerGui holds it as the
// counted pointer +0x248 (engine/CPlayerGui.h).
#include "engine/NPlayerGui_CDrawBase.h"
#include "fable_string.h"
namespace NPlayerGui {
class CDrawNPCName : public CDrawBase {
public:
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_CTOR
    // Retail opt-in (chunk 863, row 0x0043B570 CPlayerGui::CPlayerGui): Ego_r.pdb / FableWin.pdb
    // ??0CDrawNPCName@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z,
    // inline in retail: the CPlayerGui ctor expands it (0x0043C32D..0x0043C340: CDrawBase ctor, vptr 0x01231770, CWideString() 0x0099AED0
    // on Name +0x28, ScreenShotMessageCounter +0x2C = -1). Needs FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR.
    CDrawNPCName(CPlayerGui& playerGui, std::vector<CDrawBase*>& illustrators)
        : CDrawBase(playerGui, illustrators), ScreenShotMessageCounter(-1) { }
#endif
    void SetName(const CWideString& name);                               // 0x00657230
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HP15_DECLS
    // HP15 opt-in (2026-11-29, RHP7-6 / RHP12-3): add-only, non-virtual, both PDB sets: ?IsShowingScreenshotMessage@CDrawNPCName@NPlayerGui@@QAE_NXZ
    // (the CPlayerGui::IsShowingScreenshotMessage 0x00437A00 forward's callee). Declaration only.
    bool IsShowingScreenshotMessage();                                   // 0x00657240
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_SHOWSCREENSHOTMESSAGE
    // Opt-in (NF33, row 0x004379E0 CPlayerGui::ShowScreenshotMessage): Ego_r.pdb 0x00699480 ?ShowScreenshotMessage@CDrawNPCName@NPlayerGui@@QAEXXZ
    // (retail 0x00657280, Ego_r donor order above; CPlayerGui::ShowScreenshotMessage forwards to it through PDrawNPCName +0x248).
    // Declaration only: no layout change.
    void ShowScreenshotMessage();                                        // 0x00657280
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HIDESCREENSHOTMESSAGE
    // Opt-in (row 0x004379F0): FableWin.pdb and Ego_d.pdb, public, expanded in Fable.exe (0x004379F6). No layout change.
    void HideScreenshotMessage() { ScreenShotMessageCounter = -1; }
#endif
#ifdef FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_DRAW
    // Retail opt-in (wfA2, row 0x00439070 CPlayerGui::DrawPreparePrimitivesForEngine): Ego_r.pdb / FableWin.pdb
    // ?Draw@CDrawNPCName@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (retail 0x006572A0, landed; Ego_r order SetName / ... / Draw,
    // this header's comment). Declaration only: no layout change.
    void Draw(const class CEnginePrimitivePrepareInfo& info);           // 0x006572A0
#endif
protected:
    CWideString Name;                                                    // +0x28
    long ScreenShotMessageCounter;                                       // +0x2c
};
}
FABLE_STATIC_ASSERT_AT(27, sizeof(NPlayerGui::CDrawNPCName) == 0x30);
#endif
