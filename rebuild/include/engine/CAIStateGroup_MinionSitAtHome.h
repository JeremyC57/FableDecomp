#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONSITATHOME_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONSITATHOME_H
// New header (agent BEH11, 2026-12-06; T3 beh9rs1-R522-7 port of row 0x00938ED0 IsStateGroupStillValid). The class model the landed Alloc
// row 0x009021F9 (agent BEH9, b3) declared in its own TU, moved here verbatim so the class's rows share one model (R522-7: the rs1 respell
// had given 0x00938ED0's row-local pad struct a vptr and its empty local base a made-up virtual v00). Retail class: RTTI
// .?AVCAIStateGroup_MinionSitAtHome@@ : CAIStateGroup_MinionSitOnSeatBase, vftable 0x0128B6C4, sizeof 0x40 (Ego_r.pdb; operator new 0x40 in
// Alloc 0x009021F9). Member: Ego_r.pdb FrameToStopSitting +0x3C. Virtuals: the retail vftable slots bound to this class's spellings
// (Ego_r.pdb + FableWin.pdb). Ctor: compiler-generated in Ego_r + FableWin (R1), so none is declared.
// Needs (defined by the including row, above its first #include): FABLE_RETAIL_CINTELLIGENTPOINTER, FABLE_RETAIL_CAISTATEGROUPBASE,
// FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS, FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27,
// FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL, FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER.
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionSitOnSeatBase.h"
class CWorld; class CThingAICreature;
class CAIStateGroup_MinionSitAtHome : public CAIStateGroup_MinionSitOnSeatBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x009021F9 Ego_r.pdb + FableWin.pdb
    virtual bool AllowPriorityOverlap();                                // slot 4 0x008FF36C ?AllowPriorityOverlap@CAIStateGroup_MinionSitAtHome@@UAE_NXZ, the landed row
protected:
    virtual void OnReplace();                                           // slot 10 0x00939220 ?OnReplace@CAIStateGroup_MinionSitAtHome@@MAEXXZ, the landed row
    virtual bool IsRunnable();                                          // slot 11 0x00939180 ?IsRunnable@CAIStateGroup_MinionSitAtHome@@MAE_NXZ, the landed row
    virtual void InitStateGroup(const CWorld&, CThingAICreature&);      // slot 13 0x00939130 ?InitStateGroup@CAIStateGroup_MinionSitAtHome@@MAEXABVCWorld@@AAVCThingAICreature@@@Z, the landed row
    virtual bool IsStateGroupStillValid() const;                        // slot 14 0x00938ED0 ?IsStateGroupStillValid@CAIStateGroup_MinionSitAtHome@@MBE_NXZ, run rs1's respelling of the landed row
    virtual bool GetPOwnerObject(class CThing **);                      // slot 16 0x00938EF0 ?GetPOwnerObject@CAIStateGroup_MinionSitAtHome@@MAE_NPAPAVCThing@@@Z, the landed row
    long FrameToStopSitting;                                            // +0x3c Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionSitAtHome) == 0x40);
#endif // FABLE_ENGINE_CAISTATEGROUP_MINIONSITATHOME_H
