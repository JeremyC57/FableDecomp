// CTCLook::FrameUpdate() -- per-frame look update: refresh the head position, run the stop-looking countdown, react to the creature's interface-8 / interface-0xAA look overrides, drive the body turning, then the head state machine (centre, interested, look at a position), and finally apply the head settings
// Leaf: ?FrameUpdate@CTCLook@@UAEXXZ
// Naming (NF173, 2026-11-20): q11927: FrameUpdate is the public virtual of both PDBs (Ego_r.pdb 0x00765FF0 / FableWin.pdb 0x025AD890
//   ?FrameUpdate@CTCLook@@UAEXXZ, CTCLook vtable 0x01269744 slot 9): declared virtual in the local model, whose CTCBase now carries the
//   vptr as a virtual instead of an explicit __vftable word (layout unchanged). q11928: SetHeadTurnState (and its same-TU copy) private
//   (?SetHeadTurnState@CTCLook@@AAEXJ@Z, both PDBs).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x00753C70, 544 bytes, plain `ret`. Vtable 0x01269744 (CTCLook) slot 9 (catalog "vfunc_9").
// Callees: CTCLook::UpdateHeadPos @ 0x00752000, LowerBound @ 0x0040F020 (interfaces 8 and 0xAA, inlined GetTC), CTCBase::PeekComponent
//   @ 0x00686D60 and CMainGameComponent::GetCurrentWorldFrame @ 0x004167C8 (the inlined UpdateLookTimer),
//   CThingCreatureBase::IsLookTurningOverridenByParent @ 0x0085F200, CTCLook::FrameUpdateOverriddenByParent @ 0x00753080,
//   ImplementHeadSettings @ 0x00753BA0, IsAbleToTurnDaBody @ 0x00751DA0, IsCurrentlyTurningViaAnimation @ 0x00753B40,
//   SetBodyMovingViaAnimation @ 0x00753930, UpdateLookTimer @ 0x00751AD0, SetBodyMoving @ 0x00752E00, CentreHead @ 0x007528A0,
//   IsLookTimeOver @ 0x00753AD0, SetHeadTurnState @ 0x007517B0, FrameUpdateHeadInterested @ 0x00753380,
//   FrameUpdateHeadLookAtPos @ 0x007530D0.
// Layout (retail, PDB minus 4 after the 12-byte TurningAnims vector): LookTimer +0x3C, HeadTurnState +0x48, BodyTurnState
//   +0x4C, CanTurnBody +0x50, PosToLookAt +0x68, TimeToStopLooking +0xB4, OneFrameDelay +0xB8. No engine header for CTCLook.
// Shape: the stop-looking reset and the interface-8 head state are written out inline (retail inlines those two state
//   setters and the first look-timer update; the later ones are calls).
// Name fix (agentNF6 2026-11-10): CTCLook::SetBodyMoving 0x00752E00 is private (?SetBodyMoving@CTCLook@@AAEXXZ, Ego_r.pdb / FableWin.pdb).
// NF93 (q11256): CTCLook::IsCurrentlyTurningViaAnimation is const (Ego_r.pdb / FableWin.pdb ?IsCurrentlyTurningViaAnimation@CTCLook@@QBE_NXZ,
//   engine/CTCLook.h); the local declaration respelled const.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
struct CTCBaseComponent;
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
// Naming (NF487 gen): 0x0085F200 ?IsLookTurningOverridenByParent@NCreatureMode@@YI_NABVCThing@@@Z (was ?IsLookTurningOverridenByParent@CThing@@QAE_NXZ, FREE+M2F)
class CThing;  // NF481: forward declaration
namespace NCreatureMode { bool __fastcall IsLookTurningOverridenByParent(CThing const &); }  // NF481: PDB declaration (bodiless, r3)
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                        // +0x20
    CInterfaceMap m_interfaces;                            // +0x44
    unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    template <class T> FABLE_FORCEINLINE T* GetTC(long wanted)
    {
        ETCInterfaceType type = (ETCInterfaceType)(wanted);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || wanted < it->first)
            it = map->end();
        return (T*)((CTCBaseComponent*)it->second);
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)((CTCBaseComponent*)it->second);
            return true;
        }
        return false;
    }
    bool IsLookTurningOverridenByParent();                 // 0x0085F200 (CThingCreatureBase)
};
struct CTCInterface8 {                                     // descriptive: the owner's interface-8 component
    unsigned char _pad00[0x34];
    bool ForceLookInterested;                              // +0x34
};
struct CTCInterfaceAA {                                    // descriptive: the owner's interface-0xAA component
    unsigned char _pad00[0x78];
    bool ForceCentreHead;                                  // +0x78
};
class CMainGameComponent { public:
    long GetCurrentWorldFrame() const;             // 0x004167C8 (Ego_r.pdb ?GetCurrentWorldFrame@CMainGameComponent@@QBEJXZ)
};
class CTCBase { public:
    virtual void FrameUpdate();                            // +0x00 vptr (NF173: was an explicit __vftable word; CTCBase is polymorphic)
    CThing*       ParentThing;                             // +0x04
protected:
    const CMainGameComponent& PeekComponent() const;   // 0x00686D60 (Ego_r.pdb ?PeekComponent@CTCBase@@IBEABVCMainGameComponent@@XZ)
};

// NF120 (PRIORITY q5145): CentreHead 0x007528A0 is private in both PDBs (Ego_r.pdb 0x007649D0 / FableWin.pdb 0x025AFD60 ?CentreHead@CTCLook@@AAEXXZ);
//   the local model's declaration is respelled in place (was public, QAEXXZ).
// NF154 (PRIORITY q5146 / q5148): FrameUpdateHeadLookAtPos 0x007530D0, FrameUpdateHeadInterested 0x00753380 and
//   FrameUpdateOverriddenByParent 0x00753080 are private in both PDBs (Ego_r 0x00765370 / 0x00765410 / 0x00765310, FableWin 0x025AE1B0 /
//   0x025ADC90 / 0x025AE140: ?FrameUpdateHeadLookAtPos@CTCLook@@AAEXABVC3DVector@@_N@Z, ?FrameUpdateHeadInterested@CTCLook@@AAEXXZ,
//   ?FrameUpdateOverriddenByParent@CTCLook@@AAEXXZ; were QAE); the three declarations are respelled in place.
class CTCLook : public CTCBase { public:
    unsigned char _pad08[0x3c - 0x08];
    long          LookTimer;                               // +0x3c
    unsigned char _pad40[0x48 - 0x40];
    long          HeadTurnState;                           // +0x48
    long          BodyTurnState;                           // +0x4c
    bool          CanTurnBody;                             // +0x50
    unsigned char _pad51[0x68 - 0x51];
    C3DVector     PosToLookAt;                             // +0x68
    unsigned char _pad74[0xb4 - 0x74];
    long          TimeToStopLooking;                       // +0xb4
    bool          OneFrameDelay;                           // +0xb8
    private:
    void UpdateHeadPos();
    public:
                                  // 0x00752000
    private:
    void ImplementHeadSettings();
    public:
                          // 0x00753BA0
    private: bool IsAbleToTurnDaBody() const; public:                             // 0x00751DA0
    bool IsCurrentlyTurningViaAnimation() const;                 // 0x00753B40
    private:
    void SetBodyMovingViaAnimation();
    public:
                      // 0x00753930
    private:
    void UpdateLookTimer();
    public:
                                // 0x00751AD0
private:
    void SetBodyMoving();                                  // 0x00752E00
    void CentreHead();                                     // 0x007528A0
    void FrameUpdateOverriddenByParent();                  // 0x00753080
    void FrameUpdateHeadInterested();                      // 0x00753380
    void FrameUpdateHeadLookAtPos(const C3DVector& pos, bool turnBody);   // 0x007530D0
    void SetHeadTurnState(long state);                     // 0x007517B0 (private: Ego_r.pdb / FableWin.pdb ?SetHeadTurnState@CTCLook@@AAEXJ@Z)
public:
    private:
    bool IsLookTimeOver() const;
    public:
                                 // 0x00753AD0
    virtual void FrameUpdate();                            // vtable 0x01269744 slot 9 (Ego_r.pdb / FableWin.pdb ?FrameUpdate@CTCLook@@UAEXXZ)
};

#pragma auto_inline(off)
// Same-TU body of CTCLook::SetHeadTurnState (the landed 0x007517B0): with it visible VC7.1 knows the call leaves ecx
// intact, so `this` is not reloaded before the following ImplementHeadSettings call, as in retail.
__declspec(noinline) void CTCLook::SetHeadTurnState(long state)
{
    TimeToStopLooking = -1;
    if (HeadTurnState != state) {
        HeadTurnState = state;
        OneFrameDelay = true;
    }
}
#pragma auto_inline(on)

void CTCLook::FrameUpdate()
{
    UpdateHeadPos();
    if (TimeToStopLooking == 0) {
        if (BodyTurnState != 1)
            BodyTurnState = 1;
        if (HeadTurnState != 1) {
            HeadTurnState = 1;
            OneFrameDelay = true;
        }
        TimeToStopLooking = -2;
    } else if (TimeToStopLooking > 0)
        --TimeToStopLooking;
    CTCInterface8* interested;
    if (ParentThing->GetInterface(&interested, 8) && interested->ForceLookInterested) {
        if (HeadTurnState != 4) {
            HeadTurnState = 4;
            OneFrameDelay = true;
        }
        TimeToStopLooking = -1;
        LookTimer = PeekComponent().GetCurrentWorldFrame() + 90;
    }
    CThing* parent = ParentThing;
    CTCInterfaceAA* centre;
    if (parent->GetInterface(&centre, 0xaa) && centre->ForceCentreHead) {
        CentreHead();
        ImplementHeadSettings();
        return;
    }
    if (NCreatureMode::IsLookTurningOverridenByParent(*reinterpret_cast<CThing const*>(parent))) {
        FrameUpdateOverriddenByParent();
        ImplementHeadSettings();
        return;
    }
    if (BodyTurnState & 2) {
        if (IsAbleToTurnDaBody()) {
            if (!(BodyTurnState & 8)) {
                if (IsCurrentlyTurningViaAnimation()) {
                    SetBodyMovingViaAnimation();
                    UpdateLookTimer();
                } else {
                    SetBodyMoving();
                    UpdateLookTimer();
                }
            } else if (BodyTurnState != 1)
                BodyTurnState = 1;
        }
    }
    if (OneFrameDelay) {
        OneFrameDelay = false;
        ImplementHeadSettings();
        return;
    }
    if (HeadTurnState & 1) {
        if (!(HeadTurnState & 8)) {
            CentreHead();
            ImplementHeadSettings();
            return;
        }
    } else if (HeadTurnState & 4) {
        if (IsLookTimeOver()) {
            SetHeadTurnState(1);
            ImplementHeadSettings();
            return;
        }
        FrameUpdateHeadInterested();
        ImplementHeadSettings();
        return;
    } else if (HeadTurnState & 2) {
        if (IsLookTimeOver()) {
            SetHeadTurnState(1);
            ImplementHeadSettings();
            return;
        }
        if (!(HeadTurnState & 8)) {
            FrameUpdateHeadLookAtPos(PosToLookAt, CanTurnBody);
            UpdateLookTimer();
        }
    }
    ImplementHeadSettings();
}