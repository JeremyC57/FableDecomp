#ifndef FABLE_ENGINE_CTCREGIONDISPLAY_H
#define FABLE_ENGINE_CTCREGIONDISPLAY_H
// New header (wfE11, row 0x004A3740 CWorld::UpdateRegionLoad). Retail opt-in only: FABLE_RETAIL_CTCREGIONDISPLAY.
// Class: Ego_r.pdb CTCRegionDisplay : CTCBase; interface TCI_REGION_DISPLAY (142). Method: Ego_r.pdb
// ?SetCurrentAreaName@CTCRegionDisplay@@QAEXABVCWideString@@M_N11@Z / ..ABVCCharString@@M_N11@Z (out of line). Members are not modelled.
#ifdef FABLE_RETAIL_CTCREGIONDISPLAY
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "rebuild_abi.h"
#include "engine/CTCBase.h"
class CCharString;
class CWideString;
class CTCRegionDisplay : public CTCBase {
public:
#ifdef FABLE_RETAIL_CTCREGIONDISPLAY_VTABLE
    // Opt-in: the class with its virtual functions and members, table 0x0125A0EC (28 slots; access and order of Ego_r.pdb and FableWin.pdb).
    CTCRegionDisplay(CThing& thing);                                    // 0x006398B0
    virtual ETCInterfaceType GetInterfaceType() const;                  // slot 21
    virtual CCharString GetClassTypeName() const;                       // slot 22
    virtual ~CTCRegionDisplay();                                        // 0x00639900; slot 0 is the deleting destructor 0x0063A230
    virtual void GlobalUpdate(bool paused);                             // slot 26
    virtual bool HasFrameUpdate() const;                                // slot 8
private:
    CWideString CurrentAreaName;                                        // +0x0C
    CWideString CurrentAreaNameExtra;                                   // +0x10
    long FrameNameChanged;                                              // +0x14
    long CurrentAlpha;                                                  // +0x18
    long LastAlpha;                                                     // +0x1C
    float DisplayTime;                                                  // +0x20
    bool TimeOut;                                                       // +0x24
    bool InfoDisplay;                                                   // +0x25
    bool UpdateWhilePaused;                                             // +0x26
public:
#endif
#if defined(FABLE_RETAIL_CTCREGIONDISPLAY_ISDRAWING_PASS26) && !defined(FABLE_RETAIL_REGION_DRAW_PASS29)
    // Retail opt-in (wfE9, row 0x00648820 NPlayerGui::CDrawMiniMap::Draw): Ego_r.pdb ?IsDrawing@CTCRegionDisplay@@QBE_NXZ, out of line at
    // 0x00639B70 (landed row CTCRegionDisplay_IsDrawing_00639b70.cpp). Declaration only.
    bool IsDrawing() const;                                             // 0x00639B70
#endif
#ifdef FABLE_RETAIL_REGION_DRAW_PASS29
    void GlobalDraw(const class CInterpolationInfo& interp) const;
    bool IsDrawing() const { return CurrentAlpha > 0 && CurrentAreaName != L""; }
private:
    CWideString CurrentAreaName;
    CWideString CurrentAreaNameExtra;
    long FrameNameChanged, CurrentAlpha, LastAlpha;
    float DisplayTime;
    bool TimeOut, InfoDisplay, UpdateWhilePaused;
public:
#endif
#ifdef FABLE_RETAIL_CTCREGIONDISPLAY_SETCURRENTAREANAMEEXTRA
    // Opt-in (row 0x004A0370; needs FABLE_RETAIL_REGION_DRAW_PASS29 for the members): FableWin.pdb
    // ?SetCurrentAreaNameExtra@CTCRegionDisplay@@QAEXABVCWideString@@@Z, inline in retail (0x004A04CE lea ecx,[esi+10h] ; call 0x0099B7D0).
    void SetCurrentAreaNameExtra(const CWideString& extra) { CurrentAreaNameExtra = extra; }
#endif
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType() { return TCI_REGION_DISPLAY; }
#ifdef FABLE_RETAIL_TARGETING_PLAYER_TEST_PASS27
    CTCRegionDisplay(CThing& thing);
#endif
#ifdef FABLE_RETAIL_CTCREGIONDISPLAY_FINISHSHOWINGREGIONNAME
    // Opt-in (row 0x007795A0 CTCDRegionExit::~CTCDRegionExit): FableWin.pdb ?FinishShowingRegionName@CTCRegionDisplay@@QAEXXZ. Declaration only.
    void FinishShowingRegionName();                                     // 0x00639930
#endif
    void SetCurrentAreaName(const CCharString&, float, bool, bool, bool);
    void SetCurrentAreaName(const CWideString&, float, bool, bool, bool);
};
#endif
#endif // FABLE_ENGINE_CTCREGIONDISPLAY_H
