#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONSITATWORK_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONSITATWORK_H
// New header (agent BEH13, 2026-12-06; NAME_FIXES_QUEUE PRIORITY beh12 0x008FF29F: the landed ctor row 0x008FF28D's short row-local vftable). The
// class model the landed Alloc row 0x0090215C (R1, agent BEH9 / BEH12) declared in its own TU, moved here verbatim so the class's rows share one
// model (R522-7; the MinionSitAtHome.h precedent, landing beh11_rsP ruling 1). Retail class: RTTI .?AVCAIStateGroup_MinionSitAtWork@@ :
// CAIStateGroup_MinionSitOnSeatBase, vftable 0x0128B5D4 (19 slots), sizeof 0x3C (Ego_r.pdb @STRUCT CAIStateGroup_MinionSitAtWork 60, no own
// members; operator new 0x3C in Alloc 0x0090215C). Virtuals: the retail vftable slots bound to this class's spellings (Ego_r.pdb + FableWin.pdb).
// Ctor: compiler-generated in Ego_r + FableWin (R1), so none is declared; its out-of-line COMDAT is retail 0x008FF28D.
// Needs (defined by the including row, above its first #include): FABLE_RETAIL_CINTELLIGENTPOINTER, FABLE_RETAIL_CAISTATEGROUPBASE,
// FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS, FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27,
// FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL, FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER.
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionSitOnSeatBase.h"
class CAIStateGroup_MinionSitAtWork : public CAIStateGroup_MinionSitOnSeatBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x0090215C Ego_r.pdb + FableWin.pdb
protected:
    virtual bool IsStateGroupStillValid() const;                        // slot 14 0x0090FBF0 ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtWork@@MBE_NXZ, the landed row
    virtual bool GetPOwnerObject(class CThing **);                      // slot 16 0x0090F770 ?GetPOwnerObject@CAIStateGroup_MinionSitAtWork@@MAE_NPAPAVCThing@@@Z, the landed row
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionSitAtWork) == 0x3c);
#endif // FABLE_ENGINE_CAISTATEGROUP_MINIONSITATWORK_H
