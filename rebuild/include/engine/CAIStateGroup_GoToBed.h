#ifndef FABLE_ENGINE_CAISTATEGROUP_GOTOBED_H
#define FABLE_ENGINE_CAISTATEGROUP_GOTOBED_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CRightHandedSet.h"
// Retail opt-in (Codex pass 17): Ego_r complete 96-byte class; native IsRunnable
// reads PBed +14h. FableWin donor preserves the original two success arms.
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOBED_ALLOC_DECLS
// Opt-in (agent BEH, 2026-12-06, row 0x00901EF7): the class below names CThing without declaring it, so the header compiles only after an
// include that does; this forward declaration (class key V, Ego_r.pdb) lets a row include it alone. Declaration only, no layout change.
class CThing;
#endif
class CAIStateGroup_GoToBed : public CAIStateGroupBase {
public:
    virtual void Update();
    virtual bool IsRunnable();
    virtual bool IsStillValid() const;
    virtual void OnReplace();
    virtual void InitStateGroup(const CWorld&,CThingAICreature&);
    virtual bool InitCreaturePosition();
    bool IsInSleepTime() const;
protected:
    bool FindFreeBed(bool);
    bool FindFreeBanditBed();
    CIntelligentPointer<CThing> PBed;
    bool IsBedSleepPointMarker;
    long SleepStartTimeVariation;
    long SleepEndTimeVariation;
    bool BedToRightOfCreature;
    long ActionPointIndex;
    CCharString BedSide;
    bool PlayEmergencyGetOutOfBed;
    long BedGetOutOfBedFastAnim;
    C3DVector BedPos;
    CRightHandedSet Rhset;
    bool IsHeroTrespassingPerceived() const;
    bool IsUnreportedCrimeKnown() const;
#ifdef FABLE_RETAIL_CAISTATEGROUP_GOTOBED_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00901EF7 CAIStateGroup_GoToBed::Alloc, which tail-jumps to it): the out-of-line default
    // constructor 0x008FEB6B ??0CAIStateGroup_GoToBed@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_GoToBed@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
    CAIStateGroup_GoToBed();                                              // 0x008FEB6B
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
FABLE_STATIC_ASSERT_AT(35, sizeof(CAIStateGroup_GoToBed)==96);
#endif
#if defined(FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC) && !defined(FABLE_RETAIL_CAISTATEGROUP_GOTOBED)
// Without the retail model: the class's static registry entry points only (no layout).
#include "rebuild_abi.h"
class CCharString; class CAIStateGroupBase;
class CAIStateGroup_GoToBed { public: static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc(); };
#endif
#endif
