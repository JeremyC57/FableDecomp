#ifndef FABLE_ENGINE_CTCACTIONUSESCRIPTEDHOOK_H
#define FABLE_ENGINE_CTCACTIONUSESCRIPTEDHOOK_H
// CTCActionUseScriptedHook (chunk 849, row 0x00501450 CWorldMap::GenerateRegionConnectivityGraph): Ego_r.pdb members and order
// (struct_layouts_egor.tsv, sizeof 80; the retail size is the PDB's: CCharString is one word in both), the CTCBase base, interface type
// TCI_ACTION_USE_SCRIPTED_HOOK = 194 (the row's bit test `test byte ptr [eax+38h],4`, 0x0050163F, and the inline LowerBound compare
// with 0xC2). PEntranceConnectedTo +0x20 is the landed rows' offset (OnSerialise 0x00729CF0, GetRegionEntranceName 0x00729C50);
// GetPEntranceConnectedTo is the public const accessor the Codex pass 13 TPI read names, inline in retail (0x00501694: `add ecx,20h ;
// call 0x00A01B50`, CBaseIntelligentPointer::GetPItem). Needs FABLE_RETAIL_CTCBASE and FABLE_RETAIL_CINTELLIGENTPOINTER.
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CIntelligentPointer.h"
#include "fable_string.h"
class CThing;
#ifdef FABLE_RETAIL_VT_CTCACTIONUSESCRIPTEDHOOK
class CCharString; class CPersistContext; enum ETCInterfaceType;
#endif
class CTCActionUseScriptedHook : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCACTIONUSESCRIPTEDHOOK
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCActionUseScriptedHook(CThing &);
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCActionUseScriptedHook();
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsComponentSerialisable() const;
    virtual void OnInitialActivate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void GlobalUpdate(bool);
#endif
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_ACTION_USE_SCRIPTED_HOOK; }
#ifdef FABLE_RETAIL_MINIMAP_REGION_EXIT_MARKERS_PASS30
    bool IsHiddenOnMiniMap() const { return HiddenOnMiniMap; }
#endif
    CThing* GetPEntranceConnectedTo() const { return PEntranceConnectedTo.Get(); }
#ifdef FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISREVERSEDONMINIMAP
    // Retail opt-in (B12A run 14, row 0x005FE840 CTCInventoryMap::ConstructRegionExitMarkers): FableWin.pdb (one PDB set)
    // ?IsReversedOnMiniMap@CTCActionUseScriptedHook@@QBE_NXZ (FableWin 0x020994D0), inline in retail (the row reads byte +0x4C in
    // place, 0x005FEF6E). Body only; no layout change.
    bool IsReversedOnMiniMap() const { return ReversedOnMiniMap; }
#endif
    const CCharString& GetRegionEntranceName() const;                   // 0x00729C50
    const CCharString& GetRegionEntranceDisplayName() const;            // 0x00729CA0
#ifdef FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_ISUSABLE
    // Retail opt-in (chunk 867, row 0x0064BFBA NPlayerGui::CDrawHighlightingTargetingCursor::Draw): FableWin.pdb
    // ?IsUsable@CTCActionUseScriptedHook@@QBE_NXZ, inline in retail (`cmp byte [eax+0Ch],0`: the scripted hook that is not usable
    // gets no "use" cursor). No layout change.
    bool IsUsable() const { return Usable; }
#endif
#ifdef FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_STATCLASSTYPENAME
    // Opt-in (hand3c2, row 0x0064DD9A, for the visible CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook> body): FableWin.pdb
    // ?StatGetClassTypeName@CTCActionUseScriptedHook@@SI?AVCCharString@@XZ, inline in retail (the landed filter 0x00518DC0 builds the
    // literal 0x01239FE4 "CTCActionUseScriptedHook" in place), like CTCTargetingPlayer's. No layout change.
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCActionUseScriptedHook"); }
#endif
private:
    bool             Usable;                                             // +0x0c
    bool             ForceConfirmation;                                  // +0x0d
    bool             WaitingForConfirmation;                             // +0x0e
    bool             PerformAction;                                      // +0x0f
    bool             TeleportToRegionEntrance;                           // +0x10
    unsigned __int64 EntranceConnectedToUID;                             // +0x18
    CIntelligentPointer<CThing> PEntranceConnectedTo;                    // +0x20
    bool             EntranceLocked;                                     // +0x28
    unsigned __int64 CameraTrackUID;                                     // +0x30
    CIntelligentPointer<CThing> PCameraTrack;                            // +0x38
    CCharString      SoundName;                                          // +0x40
    CCharString      AnimationName;                                      // +0x44
    long             ReplacementObject;                                  // +0x48
    bool             ReversedOnMiniMap;                                  // +0x4c
    bool             HiddenOnMiniMap;                                    // +0x4d
#ifdef FABLE_RETAIL_CTCACTIONUSESCRIPTEDHOOK_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCACTIONUSESCRIPTEDHOOK
    virtual bool IsSerialiseCreatable() const;  // slot 19, 0x0072A410
#endif
public:
#ifndef FABLE_RETAIL_VT_CTCACTIONUSESCRIPTEDHOOK
    virtual bool IsComponentSerialisable() const;  // slot 23, 0x0072A420
#endif
public:
#endif
};
FABLE_STATIC_ASSERT_AT(52, sizeof(CTCActionUseScriptedHook) == 0x50);
#endif
