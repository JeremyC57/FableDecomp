#ifndef FABLE_ENGINE_CTCDREGIONEXIT_H
#define FABLE_ENGINE_CTCDREGIONEXIT_H
// CTCDRegionExit (chunk 849, row 0x00501450 CWorldMap::GenerateRegionConnectivityGraph): Ego_r.pdb members and order
// (struct_layouts_egor.tsv, sizeof 56: no containers, so the retail size is the PDB's), the CTCDriverBase base (Codex pass 13 TPI
// read; ??$PeekTCDriver@$$CBVCTCDRegionExit@@@CThing@@ in Ego_r.pdb), interface type TCI_REGION_EXIT = 100 (the row's UsingComponents
// bit test `test dl,10h` on byte +0x2C, 0x00501580, then the const LowerBound with key 0x64). PEntranceConnectedTo sits at the PDB's
// +0x2A only with the byte-packed pointer classes (FABLE_RETAIL_CINTELLIGENTPOINTER); otherwise it is opaque bytes.
#include "engine/CTCDriverBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
class CThing;
class CCharString;
class CTCDRegionExit : public CTCDriverBase {
public:
#ifdef FABLE_RETAIL_VT_CTCDREGIONEXIT
    // Opt-in of the row that stores the class table 0x0126AB54: every virtual function as FableWin.pdb lists it for the class, and the constructor.
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual ~CTCDRegionExit();                                           // 0x007795A0
    virtual void CreateAdditionalTCs();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext&, bool);
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    CTCDRegionExit(CThing& thing);                                       // 0x00778FA0
#endif
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_REGION_EXIT; }
#ifdef FABLE_RETAIL_CTCD_STATGETDRIVERTYPE
    // Retail opt-in (chunk 864, row 0x0050A650): the driver type this class registers with (CTCBase::StatGetDriverType 0x006869C0 is
    // the non-driver default 0; drivers hide it): 25, the value its slot-28 virtual 0x00779940 compares with (`cmp ecx,19h`) and the
    // rough-area TCD scan 0x00518900 pushes (`push 19h`). The static itself is inlined everywhere in retail.
    static unsigned long __fastcall StatGetDriverType() { return 25; }
#endif
    // ?GetNameOfRegionConnectingTo@CTCDRegionExit@@QBEABVCCharString@@XZ is 0x007792D0 (the row calls it); its byte-identical twin
    // 0x007791F0 is ?GetRegionName@CTCDRegionExit@@QBEABVCCharString@@XZ (Ego_r / FableWin TU order; Account B's hand3c2 b2 audit).
    const CCharString& GetNameOfRegionConnectingTo() const;
#ifdef FABLE_RETAIL_CTCDREGIONEXIT_MINIMAPLABEL
    // Nested opt-in (hand3c2, row 0x0064DD9A NPlayerGui::CDrawMiniMap::UpdateRegionExitNames): Ego_r.pdb / FableWin.pdb
    // ?IsActive@CTCDRegionExit@@QBE_NXZ (inline in retail: `cmp byte ptr [ecx+0Ch],0` at 0x0064DE34) and
    // ?GetDisplayName@CTCDRegionExit@@QBEABVCCharString@@XZ (out of line, 0x00779260). No layout change.
    // (GetRegionName 0x007791F0 is declared above, outside this opt-in, since Account A's respell.)
#ifdef FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
    bool IsHiddenOnMiniMap() const { return HiddenOnMiniMap; }
#endif
    bool IsActive() const { return Active; }
    const CCharString& GetDisplayName() const;                           // 0x00779260
#endif
#ifdef FABLE_RETAIL_AVOID_REGION_FRAME_PASS29
    float GetRadius() const {return Radius;}
#endif
    const CCharString& GetRegionName() const;
#ifdef FABLE_RETAIL_CTCDREGIONEXIT_ISREVERSEDONMINIMAP
    // Retail opt-in (B12A run 14, row 0x005FE840 CTCInventoryMap::ConstructRegionExitMarkers): FableWin.pdb (one PDB set)
    // ?IsReversedOnMiniMap@CTCDRegionExit@@QBE_NXZ (FableWin 0x02099490), inline in retail (the row reads byte +0x28 in place
    // after the first SetAngle, 0x005FEBFF). Body only; no layout change.
    bool IsReversedOnMiniMap() const { return ReversedOnMiniMap; }
#endif
private:
    bool             Active;                                             // +0x0c
    bool             InLetterBoxMode;                                    // +0x0d
    bool             WaitingForConfirmation;                             // +0x0e
    bool             WaitingForActivationOrPlayerToLeave;                // +0x0f
    bool             WaitingForPlayerToLeaveMessageArea;                 // +0x10
    float            Radius;                                             // +0x14
    float            MessageRadius;                                      // +0x18
    unsigned __int64 EntranceConnectedToUID;                             // +0x20
    bool             ReversedOnMiniMap;                                  // +0x28
    bool             HiddenOnMiniMap;                                    // +0x29
#ifdef FABLE_RETAIL_CINTELLIGENTPOINTER
    CIntelligentPointer<CThing> PEntranceConnectedTo;                    // +0x2a
#else
    unsigned char    PEntranceConnectedTo[0x8];                          // +0x2a CIntelligentPointer<CThing>
#endif
#ifdef FABLE_RETAIL_CTCDREGIONEXIT_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual bool HasFrameUpdate() const;  // slot 8, 0x00779960
public:
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x00779950
public:
#endif
#ifdef FABLE_RETAIL_CTCDREGIONEXIT_DRIVERSLOTS
// agentFAM13 (2026-11-12): CTCDriverBase virtuals this driver overrides but this declaration lacks (TLC vtable slot 28 IsDriverType,
// slot 29 CreateAdditionalTCs, as engine/CTCDriverBase.h); spellings from the Ego_r / FableWin name sets. Declaration only.
public:
    virtual bool IsDriverType(long type) const;
    virtual void CreateAdditionalTCs();
#endif // FABLE_RETAIL_CTCDREGIONEXIT_DRIVERSLOTS
};
FABLE_STATIC_ASSERT_AT(58, sizeof(CTCDRegionExit) == 0x38);
#endif
