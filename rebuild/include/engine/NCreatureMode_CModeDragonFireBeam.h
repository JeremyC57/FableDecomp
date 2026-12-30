#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONFIREBEAM_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEDRAGONFIREBEAM_H
// NCreatureMode::CModeDragonFireBeam (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01285900; names Ego_r.pdb + FableWin.pdb. Slots 2 and 4 are CModeDragonHover's.
// Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
// Layout: Ego_r.pdb members, sizeof 0x94 in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's.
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
#define FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_VIRTUALS
#define FABLE_RETAIL_NCREATUREMODE_CMODEDRAGONHOVER_FILTER_PROTECTED
#include "engine/NCreatureMode_CModeDragonHover.h"
namespace NCreatureMode {
class CModeDragonFireBeam : public CModeDragonHover {
public:
    CModeDragonFireBeam(CThing& thing);                                  // 0x008D8620
    CModeDragonFireBeam(CThing& thing, CThing& target, float seconds);   // 0x008D86E0
    virtual unsigned long GetType() const;                               // slot 1, 0x008E3850
    virtual void FrameUpdate();                                          // slot 3, 0x008E0780
    virtual void OnActivate();                                           // slot 5, 0x008D6A50
    virtual void OnDeactivate();                                         // slot 6, 0x008DBB00
private:
#ifdef FABLE_RETAIL_CMODEDRAGONFIREBEAM_STARTBEAMEFFECT
    // Opt-in (row 0x008DB620): Ego_r.pdb + FableWin.pdb ?StartBeamEffect@CModeDragonFireBeam@NCreatureMode@@AAEXXZ. Declaration only.
    void StartBeamEffect();                                              // 0x008DB620
#endif
    long Timer;                                                          // +0x80
    CIntelligentPointer<CThing> PBeamWeaponEffect;                       // +0x84
    long LastExplodeFrame;                                               // +0x8c
    bool BeamActive;                                                     // +0x90
};
}
FABLE_STATIC_ASSERT_AT(47, sizeof(NCreatureMode::CModeDragonFireBeam) == 0x94);
#endif
