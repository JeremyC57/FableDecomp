#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEOUTOFACTIONBASE_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEOUTOFACTIONBASE_H
// NCreatureMode::CModeOutOfActionBase (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x0126743C, 16 slots; names Ego_r.pdb + FableWin.pdb. Slot 13 is the index that OnActivate 0x008D7270 hands to CTCDParticleEmitter::Create, slot 14 the time that it
// multiplies with the frame rate, slot 15 what FrameUpdate 0x008D6620 calls at the end; in the PDBs the last three are private and const except Recover.
// Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
// Layout: Ego_r.pdb members, sizeof 0x75 in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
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
namespace NCreatureMode {
class CModeOutOfActionBase : public CModeStandBase {                  // table 0x0126743C, 16 slots
public:
    CModeOutOfActionBase(CThing& thing) : CModeStandBase(thing), RecoveryCount(0), Recoverable(true) {}   // expanded in 0x00740160 and 0x00740250
    virtual ~CModeOutOfActionBase();                                     // 0x008D7580
    virtual void FrameUpdate();                                          // slot 3, 0x008D6620
    virtual void OnActivate();                                           // slot 5, 0x008D7270
    virtual void OnDeactivate();                                         // slot 6, 0x008D8F30
protected:
    long RecoveryCount;                                                  // +0x68
    bool Recoverable;                                                    // +0x6c
    CIntelligentPointer<CThing> PEmitter;                                // +0x6d
private:
    virtual void LeafInit();                                             // slot 12, 0x0073DA10
    virtual long GetParticleEffectIndex() const;                         // slot 13, 0x0073DA20
    virtual float GetModeDurationSeconds() const = 0;                    // slot 14
    virtual void Recover() = 0;                                          // slot 15
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeOutOfActionBase) == 0x78);
#endif
