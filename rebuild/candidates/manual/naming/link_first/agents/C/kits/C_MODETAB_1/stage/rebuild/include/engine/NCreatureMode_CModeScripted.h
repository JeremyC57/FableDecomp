#ifndef FABLE_ENGINE_NCREATUREMODE_CMODESCRIPTED_H
#define FABLE_ENGINE_NCREATUREMODE_CMODESCRIPTED_H
// NCreatureMode::CModeScripted (account C, 2026-12-24): the whole class for the rows that define its functions or emit its table.
// Table 0x01267670; names Ego_r.pdb + FableWin.pdb.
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
class CModeScripted : public CModeStandBase {
public:
    CModeScripted(CThing& thing);                                        // 0x0073EE30
#ifdef FABLE_RETAIL_CMODESCRIPTED_CTOR_NAME
    CModeScripted(CThing& thing, const CCharString& name) : CModeStandBase(thing), Filter(name) { }   // expanded in retail 0x008A1A10
#endif
    virtual unsigned long GetType() const;                               // slot 1, 0x0073EEB0
    virtual const CAnimFilterBase& GetAnimFilter() const;                // slot 4, 0x0073EEC0
private:
    CAnimFilterOfGroup Filter;                                           // +0x68
};
}
FABLE_STATIC_ASSERT(sizeof(NCreatureMode::CModeScripted) == 0x74);
#endif
