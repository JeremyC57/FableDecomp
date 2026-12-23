// CTCDRegionExit::CTCDRegionExit(CThing&) -- CTCDriverBase(thing), own vtable, the exit flags (active, waiting for activation / for the player to leave the message area), unit radius, no connected entrance, the entrance intelligent pointer constructed, then the parent thing's cutscene pause behaviour set to 2
// Leaf: ??0CTCDRegionExit@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCDriverBase(CThing&) (0x00771200, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00778FA0, length 94 bytes (+ int3 padding).
// Callees: CTCDriverBase::CTCDriverBase(CThing&) @ 0x00771200 (installs vtable 0x0126A79C = CTCDriverBase),
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (then the CIntelligentPointer vtable
// 0x01238C6C), CThing::SetCutscenePauseBehaviour @ 0x004C78A0. Vtable 0x0126AB54 = CTCDRegionExit
// (rtti-vtables.tsv): the chunk label "CTCChest::CTCChest" is propagated.
// Layout = Ego_r.pdb CTCDRegionExit (0x38 bytes, no retail shift): Active +0xc, InLetterBoxMode +0xd,
// WaitingForConfirmation +0xe, WaitingForActivationOrPlayerToLeave +0xf,
// WaitingForPlayerToLeaveMessageArea +0x10, Radius +0x14, MessageRadius +0x18,
// EntranceConnectedToUID +0x20, ReversedOnMiniMap +0x28, HiddenOnMiniMap +0x29, PEntranceConnectedTo
// +0x2a (CIntelligentPointer has alignment 1: it is declared under pack(1)).
// Shape: plain initialisers (the three `true` bytes share cl and are scheduled before the vtable store,
// the zeroes share eax, the 1.0f radius is an immediate), the pointer member addressed once in edi,
// the cutscene call is the constructor body.
#define FABLE_ONHIT_TEST_ACCESS
#define FABLE_RETAIL_CTCDRIVERBASE_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#include "engine/ECutsceneBehaviour.h"
#include "engine/CTCDriverBase.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
class CThing;
class CThing { public:
    void SetCutscenePauseBehaviour(ECutsceneBehaviour behaviour);   // 0x004C78A0 (Ego_r + FableWin: ECutsceneBehaviour)
};

#pragma pack(push, 1)
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)


class CTCDRegionExit : public CTCDriverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool IsDriverType(long) const;
    virtual ~CTCDRegionExit();
    virtual void CreateAdditionalTCs();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
 public:               // vtable 0x0126AB54
    bool                Active;                             // +0x0c
    bool                InLetterBoxMode;                    // +0x0d
    bool                WaitingForConfirmation;             // +0x0e
    bool                WaitingForActivationOrPlayerToLeave;// +0x0f
    bool                WaitingForPlayerToLeaveMessageArea; // +0x10
    float               Radius;                             // +0x14
    float               MessageRadius;                      // +0x18
    unsigned __int64    EntranceConnectedToUID;             // +0x20
    bool                ReversedOnMiniMap;                  // +0x28
    bool                HiddenOnMiniMap;                    // +0x29
    CIntelligentPointer<CThing> PEntranceConnectedTo;               // +0x2a
    CTCDRegionExit(CThing& thing);
};

CTCDRegionExit::CTCDRegionExit(CThing& thing)
    : CTCDriverBase(thing)
    , Active(true)
    , InLetterBoxMode(false)
    , WaitingForConfirmation(false)
    , WaitingForActivationOrPlayerToLeave(true)
    , WaitingForPlayerToLeaveMessageArea(true)
    , Radius(1.0f)
    , MessageRadius(0.0f)
    , EntranceConnectedToUID(0)
    , ReversedOnMiniMap(false)
    , HiddenOnMiniMap(false)
    , PEntranceConnectedTo()
{
    ParentThing->SetCutscenePauseBehaviour(CUTSCENE_BEHAVIOUR_NOT_PAUSED);
}