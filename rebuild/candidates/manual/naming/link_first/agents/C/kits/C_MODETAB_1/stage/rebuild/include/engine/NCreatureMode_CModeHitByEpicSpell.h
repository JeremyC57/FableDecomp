#ifndef FABLE_ENGINE_NCREATUREMODE_CMODEHITBYEPICSPELL_H
#define FABLE_ENGINE_NCREATUREMODE_CMODEHITBYEPICSPELL_H
// NCreatureMode::CModeHitByEpicSpell (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01268498; names Ego_r.pdb + FableWin.pdb.
// Layout: Ego_r.pdb (no STL container, so the offsets are retail's), sizeof 0x74. The base's virtuals come from FABLE_RETAIL_CMODEBASE_VIRTUALS and the
// FABLE_RETAIL_CMODESTANDBASE_* switches below; without them the table would be shorter than retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
namespace NCreatureMode {
class CModeHitByEpicSpell : public CModeStandBase {
public:
    CModeHitByEpicSpell(CThing& thing);                                  // 0x00741C40
    virtual unsigned long GetType() const;                               // slot 1, 0x00741CC0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x00741CD0
    virtual void OnActivate();                                           // slot 5, 0x008D6A80
    virtual void OnDeactivate();                                         // slot 6, 0x008D6AA0
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeHitByEpicSpell) == 0x74);
#endif
