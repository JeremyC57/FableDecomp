#ifndef FABLE_ENGINE_NUISYSTEM_CSCROLLINGVIEWPORT_H
#define FABLE_ENGINE_NUISYSTEM_CSCROLLINGVIEWPORT_H
// NUISystem::CScrollingViewport (new, chunk 726). Ego_r.pdb layout (464 bytes): ScrollingSpeed +424, Window +428 (C2DBoxF),
// PScrollBar +444, PScrollBarOutside +448, Changed +452, OffsetToUseAbove +456, OffsetToUseUnder +460; retail is the PDB
// minus 0x34 (CViewport 0x174, not 0x1A8): GetScrollingSpeed 0x0053FC00 `fld [ecx+174h]`, GetDataFromDef 0x0053ED40 stores
// +0x174 and the 16-byte window at +0x178, the constructor 0x0053F120 clears +0x188/+0x18C/+0x194/+0x198 and sets the
// byte +0x190, Update 0x0053F1C0 reads +0x178..+0x184 and the scroll bar at +0x188. Name set: Ego_r / FableWin
// (??0..QAE@J@Z, ??1..UAE@XZ, ChangeState, GetDataFromDef, GetPScrollBar, Get/SetPViewportListeningToMouse (static
// __fastcall), GetScrollingSpeed, Initialise, ProcessEvent, ScrollChildren, Update). New virtuals in vtable 0x012468D4
// order: ScrollChildren slot 143 (0x0053EDA0), GetScrollingSpeed slot 144 (0x0053FC00).
// The listening viewport is the global 0x013B8AAC: Ego_d ?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A (protected
// static; one PDB set), read and written inline by FableWin's static __fastcall Get/SetPViewportListeningToMouse. Default path since
// DEF24 (BRIEF_DEF24 scope 4): the made-up extern NUISystem::g_pActiveScrollingViewport is gone; DEF18's opt-in macro
// FABLE_RETAIL_NUISYSTEM_CSCROLLINGVIEWPORT_PVIEWPORTLISTENINGTOMOUSE is still accepted and changes nothing.
#include "engine/NUISystem_CViewport.h"
#include "engine/C2DBoxF.h"
namespace NUISystem {
class CScrollingViewport;
class CScrollingViewport : public CViewport {
public:
    CScrollingViewport(long);
    CScrollingViewport(const CScrollingViewport&);
    virtual ~CScrollingViewport();
    void GetDataFromDef();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ChangeState(unsigned long);
    virtual void ProcessEvent(EEvent);
    virtual void ScrollChildren(bool);                      // slot 143
    virtual float GetScrollingSpeed();                      // slot 144
    CComponent* GetPScrollBar() { return PScrollBar; }
    // Opt-in (agent DEF18, PRIORITY def8, 0x013B8AAC campaign run 2): the listening viewport is the protected static data member
    // Ego_d ?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A (one PDB set), read and written by FableWin.pdb's
    // static __fastcall accessors ?GetPViewportListeningToMouse@..@SIPAV12@XZ / ?SetPViewportListeningToMouse@..@SIXPAV12@@Z (inline
    // in retail). Same accessors, same code; only the global's spelling changes (the #else block keeps g_pActiveScrollingViewport).
    static CScrollingViewport* __fastcall GetPViewportListeningToMouse() { return PViewportListeningToMouse; }
    static void __fastcall SetPViewportListeningToMouse(CScrollingViewport* viewport) { PViewportListeningToMouse = viewport; }
protected:
    float ScrollingSpeed;                                   // +0x174
    C2DBoxF Window;                                         // +0x178
    CComponent* PScrollBar;                                 // +0x188
    CComponent* PScrollBarOutside;                          // +0x18c
    bool Changed;                                           // +0x190
    float OffsetToUseAbove;                                 // +0x194
    float OffsetToUseUnder;                                 // +0x198
    static CScrollingViewport* PViewportListeningToMouse;   // 0x013B8AAC (Ego_d; no instance storage)
};
FABLE_STATIC_ASSERT_AT(42, sizeof(CScrollingViewport)==0x19c);
}
#endif
