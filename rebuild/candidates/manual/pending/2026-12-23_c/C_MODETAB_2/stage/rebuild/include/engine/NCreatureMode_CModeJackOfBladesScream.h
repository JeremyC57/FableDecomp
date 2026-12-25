#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESSCREAM_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEJACKOFBLADESSCREAM_H
// NCreatureMode::CModeJackOfBladesScream (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01267D5C; names Ego_r.pdb + FableWin.pdb.
// Needs FABLE_RETAIL_CINTELLIGENTPOINTER.
// Layout: Ego_r.pdb members, sizeof 0xbc in retail. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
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
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
namespace NCreatureMode {
class CModeJackOfBladesScream : public CModeStandBase {
public:
    CModeJackOfBladesScream(CThing& thing);                              // 0x00740450
    virtual unsigned long GetType() const;                               // slot 1, 0x00740500
    virtual void FrameUpdate();                                          // slot 3, 0x008D77A0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00740510
    virtual void OnActivate();                                           // slot 5, 0x008D9870
    virtual void OnDeactivate();                                         // slot 6, 0x008D78E0
    void SetSwordObject(CThing& sword);                                  // 0x008D7370
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
    CIntelligentPointer<CThing> PSword;                                  // +0x74
    CRightHandedSet InitialSwordRHS;                                     // +0x7c
    bool SwordFalling;                                                   // +0x94
    long SwordFallTimer;                                                 // +0x98
    CIntelligentPointer<CThing> PEmitter;                                // +0x9c
    C3DVector SwordFallPos;                                              // +0xa4
    C3DVector InitialSwordPos;                                           // +0xb0
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeJackOfBladesScream) == 0xbc);
#endif
