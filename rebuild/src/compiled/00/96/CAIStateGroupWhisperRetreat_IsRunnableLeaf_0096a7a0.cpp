// CAIStateGroup_WhisperRetreat::IsRunnableLeaf() -- on a fresh hit, stamp the hit frame and count it; once the count reaches the def's hits-before-retreat, reset it and point PArenaCentre at the thing scripted "WhisperArenaCentre"; returns whether Whisper retreats
// Leaf: ?IsRunnableLeaf@CAIStateGroup_WhisperRetreat@@MAE_NXZ
// Name fix (PLAN3 S2_E2W, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CAIStateGroup_WhisperRetreat);
//   the local model declares it protected virtual (the base model already has its vptr, so nothing moves).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096A7A0, length 270 bytes (plain `ret`).
// Callees: FindHitEvent 0x0096A260, GetPWorld 0x008FCFC0 + the static frame getter 0x0049D870, CDefClassBase::GetSubDef
//          0x00956590 (on the creature's def +0x70), CCharString 0x0099EBF0 / copy 0x0099EC30 / ~ 0x0099EAE0,
//          PeekThingSearchTools 0x008FD000, CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing> 0x0056D050,
//          CBaseIntelligentPointer ctor/GetPItem/SetPItem/dtor 0x00A01B10/0x00A01B50/0x00A01B90/0x00A01C10; def slot 1.
// Layout: Ego_r.pdb CAIStateGroup_WhisperRetreat: PArenaCentre +0x1c, bIsRangeAttack +0x24, NumHits +0x28,
//          FrameOfLastHit +0x2c; the def's hit threshold at +0x3c (the manifest's GetSubDef<CAICreatureWillPowerIndicatorDef>
//          label is propagated: that def is 0x2c bytes, so the def type is modelled locally).
// Shape: GetSubDef and GetPFirstThing are same-TU noinline stand-in bodies that write only their out slot, so neither the
//          def slot nor `arenaCentre` is address-exposed: the frame packs to 0x10 (the HasScriptName filter temporary reuses
//          the def slot, the intelligent-pointer temporary the name's) and the zeros are stored as immediates.
#include "fable_compiler.h"
class CThing;
class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
};
class CThingFilter_HasScriptName {
public:
    CCharString ScriptName;
    CThingFilter_HasScriptName(const CCharString& name) : ScriptName(name) { }
};
class CThingSearchTools {
public:
    template<class F, class T> bool GetPFirstThing(const F& filter, T** ppThing) const;   // 0x0056D050 (HasScriptName, CThing)
};
void* Find_CThingSearchTools_GetPFirstThing(const void* tools, const void* filter);   // stand-in callee
#pragma auto_inline(off)
template<class F, class T> __declspec(noinline) bool CThingSearchTools::GetPFirstThing(const F& filter, T** ppThing) const
{
    void* thing = Find_CThingSearchTools_GetPFirstThing(this, &filter);
    if (!thing)
        return false;
    *ppThing = (T*)thing;
    return true;
}
#pragma auto_inline(on)
class CWorld { public:
    static long __fastcall GetFrame();                 // 0x0049D870
};
struct CDefVirtual {
    virtual ~CDefVirtual();                            // slot 0
    virtual void Destroy();                            // slot 1
};
struct CWhisperRetreatDef : CDefVirtual {
    long          RefCount;                            // +0x04
    unsigned char _pad08[0x3c - 0x08];
    long          HitsBeforeRetreat;                   // +0x3c
};
FABLE_FORCEINLINE bool DecRefToZero(long& count) { return --count == 0; }
template <class T> class CDefPointer { public:
    T* m_p;
    CDefPointer() : m_p(0) { }
};
class CDefClassBase { public:
    template <class T> bool GetSubDef(CDefPointer<T>& out);   // 0x00956590
};
void* Find_CDefClassBase_GetSubDef(const void* owner);   // stand-in callee of the stand-in body below
#pragma auto_inline(off)
template <class T> __declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<T>& out)
{
    void* def = Find_CDefClassBase_GetSubDef(this);
    if (!def)
        return false;
    out.m_p = (T*)def;
    return true;
}
#pragma auto_inline(on)
struct CThingCreature {
    unsigned char  _pad[0x70];
    CDefClassBase* m_pDef;                             // +0x70
    CWhisperRetreatDef* GetRetreatDef()                // counted reference handed over to the caller
    {
        CDefPointer<CWhisperRetreatDef> def;
        m_pDef->GetSubDef(def);
        return def.m_p;
    }
};
class CAIBrain { public:
    unsigned char   _pad[0x18];
    CThingCreature* PCreature;                         // +0x18
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); return *this; }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                                  // +0x04
    long ScriptAIPriority;                             // +0x08
    void* Name_PStringData;                            // +0x0c
    unsigned char Terminated;                          // +0x10
    unsigned char Priority;                            // +0x11
    unsigned char Enabled;                             // +0x12
    unsigned char _pad_0x13;
protected:
    CWorld& GetWorld() const;                               // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
protected:
    const CThingSearchTools& PeekThingSearchTools() const;   // 0x008FD000 (Ego_r.pdb ?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ, protected)         // 0x008FD000
public:
};
struct CAIStateGroup_WhisperRetreat : CAIStateGroupBase {
    unsigned char _pad14[0x1c - 0x14];
    CIntelligentPointer<CThing> PArenaCentre;             // +0x1c
    bool  bIsRangeAttack;                              // +0x24
    long  NumHits;                                     // +0x28
    long  FrameOfLastHit;                              // +0x2c
    protected: bool FindHitEvent(); public:                               // 0x0096A260
protected:
    virtual bool IsRunnableLeaf();
};

bool CAIStateGroup_WhisperRetreat::IsRunnableLeaf()
{
    CThing* arenaCentre = 0;
    if (FindHitEvent()) {
        FrameOfLastHit = GetWorld().GetFrame();
        ++NumHits;
        CWhisperRetreatDef* retreat = PBrain->PCreature->GetRetreatDef();
        if (NumHits >= retreat->HitsBeforeRetreat) {
            NumHits = 0;
            {
                CCharString name("WhisperArenaCentre");
                PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &arenaCentre);
            }
            PArenaCentre = arenaCentre;
            if (DecRefToZero(retreat->RefCount))
                retreat->Destroy();
            return true;
        }
        if (DecRefToZero(retreat->RefCount))
            retreat->Destroy();
    }
    return false;
}