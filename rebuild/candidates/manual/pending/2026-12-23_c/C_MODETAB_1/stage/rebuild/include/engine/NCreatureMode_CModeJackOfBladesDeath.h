#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESDEATH_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESDEATH_H
// NCreatureMode::CModeJackOfBladesDeath (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01267DA8; names Ego_r.pdb + FableWin.pdb. OnDeactivate 0x008D6890 is slot 6 of the table (its row had the stand-in name vfunc_6).
// Layout: Ego_r.pdb (no STL container, so the offsets are retail's), sizeof 0x84. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/C3DVector.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeJackOfBladesDeath : public CModeStandBase {
public:
    CModeJackOfBladesDeath(CThing& thing);                               // 0x00740570
    virtual unsigned long GetType() const;                               // slot 1, 0x007405F0
    virtual void FrameUpdate();                                          // slot 3, 0x008D99B0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00740600
    virtual void OnActivate();                                           // slot 5, 0x008D6860
    virtual void OnDeactivate();                                         // slot 6, 0x008D6890
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    C3DVector          StartPos;                                         // +0x74
    long               Timer;                                            // +0x80
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeJackOfBladesDeath) == 0x84);
#endif
