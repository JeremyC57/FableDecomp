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
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x00956590 is called under the home row's own name.
// The stand-in body of GetPFirstThing<CThingFilter_HasScriptName, CThing> is gone: the shared engine/CThingSearchTools.h body (its home 0x0056D050) is kept visible and out of line,
//   so this object's copy is the retail one; where the notes above speak of a stand-in for it they describe the earlier text.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CBASEOBJECT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CWhisperBattleDef.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
class CWorld { public:
    static long __fastcall GetFrame();                 // 0x0049D870
};
struct CThingCreature {
    unsigned char  _pad[0x70];
    CDefClassBase* m_pDef;                             // +0x70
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
        CDefPointer<const CWhisperBattleDef> def;
        PBrain->PCreature->m_pDef->GetSubDef(&def);
        if (NumHits >= def->NumGetHitsBeforeSommersault) {
            NumHits = 0;
            {
                CCharString name("WhisperArenaCentre");
                PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName(name), &arenaCentre);
            }
            PArenaCentre = arenaCentre;
            return true;
        }
    }
    return false;
}
