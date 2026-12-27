#ifndef FABLE_ENGINE_KID_WATCH_HOPSCOTCH_TYPED_H
#define FABLE_ENGINE_KID_WATCH_HOPSCOTCH_TYPED_H
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
class CAIStateGroup_KidWatchHopscotch : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();
    static CCharString FABLE_FASTCALL GetName();
protected:
    virtual void InitStateGroup(const CWorld&,CThingAICreature&);
    virtual bool IsRunnable();
    virtual void OnActivate();
    virtual void Update();
private:
    CIntelligentPointer<CThing> PHopscotchBoard;
    C3DVector HopscotchCentre;
    float HopscotchRadius;
    long CreationFrame;
    long StartFrame;
    long FramesPerMin;
    bool Fatigued;
    long ActivationCount;
    float ActivationFrequency;
#ifdef FABLE_RETAIL_CAISTATEGROUP_KIDWATCHHOPSCOTCH_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00902424 CAIStateGroup_KidWatchHopscotch::Alloc, which tail-jumps to it): the out-of-line
    // default constructor 0x008FFBA4 ??0CAIStateGroup_KidWatchHopscotch@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public). Declarations only, no
    // layout change.
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_KIDWATCHHOPSCOTCH_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FFBA4), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_KidWatchHopscotch();                                    // 0x008FFBA4
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(26, sizeof(CAIStateGroup_KidWatchHopscotch)==0x44);
#endif
