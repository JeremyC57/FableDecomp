#ifndef FABLE_ENGINE_NCREATUREMODE_CMODESCORPIONKINGTAILPLUNGE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODESCORPIONKINGTAILPLUNGE_H
// NCreatureMode::CModeScorpionKingTailPlunge (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01285860; names Ego_r.pdb + FableWin.pdb. TargetPos, TailPos and the pointers behind bRecovering are byte-packed, as in the PDB (TargetPos 137).
// Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
// Layout: Ego_r.pdb members, sizeof 0xbc in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's.
// The two C3DVector members stand at odd offsets: the row defines FABLE_RETAIL_C3DVECTOR_PACKED (else the size check below fails).
#ifndef FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#endif
#ifndef FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#endif
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
class CThingCreatureBase;
namespace NCreatureMode {
class CModeScorpionKingTailPlunge : public CModeStandBase {
public:
    CModeScorpionKingTailPlunge(CThing& thing);                          // 0x008D81F0
    virtual unsigned long GetType() const;                               // slot 1, 0x008E3780
    virtual void FrameUpdate();                                          // slot 3, 0x008E0D20
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x008E3790
    virtual void OnActivate();                                           // slot 5, 0x008D9E30
    virtual void OnDeactivate();                                         // slot 6, 0x008D7930
    void SetTarget(CThingCreatureBase& target);                          // 0x008D7430
private:
#ifdef FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_SPIKE
    // Opt-in (row 0x008DA0F0): ?Spike@CModeScorpionKingTailPlunge@NCreatureMode@@AAEXXZ (private). Declaration only: no layout change.
    void Spike();                                                        // 0x008DA0F0
#endif
#ifdef FABLE_RETAIL_CMODESCORPIONKINGTAILPLUNGE_RECOVER
    // Opt-in (row 0x008E0D20 FrameUpdate), off by default: Ego_r.pdb + FableWin.pdb ?Recover@CModeScorpionKingTailPlunge@NCreatureMode@@AAEXXZ (private). Declaration only.
    void Recover();                                                      // 0x008DF510
#endif
    long RecoveryCount;                                                  // +0x68
    long DustEffectCounter;                                              // +0x6c
    long SpikeTime;                                                      // +0x70
    long SpikeDecisionTime;                                              // +0x74
    CAnimFilterOfGroup Filter;                                           // +0x78
    CThingCreatureBase* PCreature;                                       // +0x84
    bool bRecovering;                                                    // +0x88
    C3DVector TargetPos;                                                 // +0x89
    C3DVector TailPos;                                                   // +0x95
    CIntelligentPointer<CThingCreatureBase> PTarget;                     // +0xa1
    CIntelligentPointer<CThing> PTailEmitter;                            // +0xa9
    CIntelligentPointer<CThing> PDustTrailEmitter;                       // +0xb1
};
}
FABLE_STATIC_ASSERT_AT(55, sizeof(NCreatureMode::CModeScorpionKingTailPlunge) == 0xbc);
#endif
