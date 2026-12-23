// NUISystem::CDraggable::CDraggable(long) -- base CClickable(owner), the three vtables, drag position/flags/action lists reset (SnapBackIfDroppedNowhere = true), then GetDataFromDef()
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0055A9C0, length 91 bytes.
// Callees: CClickable::CClickable(long) @ 0x0055B460, CDraggable::GetDataFromDef @ 0x0055A890.
// Vtables 0x0124BA94 / 0x0124BA70 / 0x0124BA68 = NUISystem::CDraggable (rtti-vtables.tsv). The
// PositionBeforeDrag C2DVector's zero floats come from the shared zero register (plain dword stores);
// SnapBackIfDroppedNowhere is the only member set to true.
// Retail NUISystem component model (Ego_r.pdb minus 0x30: the retail CHoverable is 0x16c bytes, the
// PDB's 0x19c; engine/CHoverable.h and engine/CObserver.h therefore disagree with the bytes, hence the
// local models (retail names in NUISystem, the bytes' sizes). Three vtables are stored by every constructor in the chain: the primary
// component interface at +0 (135 slots), the CObserver base at +4 (6 slots, then its 12-byte event
// set and the PreventObservation flag -> 0x14 bytes) and a third 4-byte interface base at +0x18.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCLICKABLE
#include "engine/NUISystem_CClickable.h"
class C2DVector; template <class T> class CCountedPointer;
namespace NUISystem { class CAction; enum EEvent; }
namespace NUISystem {




struct CActionList;                                          // std::list<CCountedPointer<NUISystem::CAction>>



}


namespace NUISystem {

struct CDraggable : CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CDraggable();
    virtual void Initialise();
    virtual void Update(float);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void AddActionOnDropped(CCountedPointer<NUISystem::CAction> &);
    virtual void AddActionOnDroppedNowhere(CCountedPointer<NUISystem::CAction> &);
    virtual bool IsDragged();
    virtual void SetPositionBeforeDrag(C2DVector &);
    virtual void SetSnapBackIfDroppedNowhere(bool);
    virtual void ChangePosition(const C2DVector &, float, bool);
    virtual void OnLeftClicked();
    virtual bool IsClickable() const;
    virtual void OnLeftUnclicked();
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void UpdateMouseCursor();
public:               // retail 0x1ac bytes (PDB 0x1dc)
    C2DVector    PositionBeforeDrag;                         // +0x194
    bool         WasDragged;                                 // +0x19c
    CActionList* PActionsOnDropped;                          // +0x1a0
    CActionList* PActionsOnDroppedNowhere;                   // +0x1a4
    bool         SnapBackIfDroppedNowhere;                   // +0x1a8
    bool         ChangeLayer;                                // +0x1a9
    CDraggable(long owner);                           // 0x0055A9C0
    void GetDataFromDef();                                 // 0x0055A890 (label "SetupRumbleAction_Weak" is an auto-name)
};

}

NUISystem::CDraggable::CDraggable(long owner)
    : CClickable(owner)
    , PositionBeforeDrag(0.0f, 0.0f)
    , WasDragged(false)
    , PActionsOnDropped(0)
    , PActionsOnDroppedNowhere(0)
    , SnapBackIfDroppedNowhere(true)
    , ChangeLayer(false)
{
    GetDataFromDef();
}