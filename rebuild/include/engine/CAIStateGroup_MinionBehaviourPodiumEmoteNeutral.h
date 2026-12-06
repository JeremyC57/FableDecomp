#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONBEHAVIOURPODIUMEMOTENEUTRAL_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONBEHAVIOURPODIUMEMOTENEUTRAL_H
// New header (agent BEH11, 2026-12-06; T3 beh9rs1-R522-7 port of row 0x0096F490 InitLeaf). The class model the landed Alloc row
// 0x00902E3B (agent BEH9, b3) declared in its own TU, moved here verbatim so the class's rows share one model (R522-7: the rs1 respell
// had given InitLeaf's row-local pad struct a vptr). Retail class: RTTI .?AVCAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@ :
// CAIStateGroup_MinionBehaviourCrowdBase, vftable 0x0128D16C, sizeof 0x48 (Ego_r.pdb; operator new 0x48 in Alloc 0x00902E3B).
// Members: Ego_r.pdb (struct_layouts_egor.tsv) at their offsets. Virtuals: the five retail vftable slots bound to this class's
// spellings (Ego_r.pdb + FableWin.pdb, UAE, public). Ctor: compiler-generated in Ego_r + FableWin (R1), so none is declared.
// Needs (defined by the including row, above its first #include): FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS,
// FABLE_RETAIL_CINTELLIGENTPOINTER, FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_R1_IMPLICIT_CTOR (the base ctor is compiler-generated too).
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_MinionBehaviourCrowdBase.h"
class CAIStateGroup_MinionBehaviourPodiumEmoteNeutral : public CAIStateGroup_MinionBehaviourCrowdBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                   // 0x00902E3B Ego_r.pdb + FableWin.pdb
    virtual void OnActivate();                                          // slot 2 0x0096F4B0 ?OnActivate@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
    virtual bool IsRunnableLeaf();                                      // slot 14 0x0096F4A0 ?IsRunnableLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAE_NXZ
    virtual void UpdateLeaf();                                          // slot 15 0x0096F570 ?UpdateLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
    virtual void CleanupLeaf();                                         // slot 16 0x0096F510 ?CleanupLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
    virtual void InitLeaf();                                            // slot 17 0x0096F490 ?InitLeaf@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@UAEXXZ
protected:
    float ThisSpeechDuration;                                           // +0x3c Ego_r.pdb
    float RandomWaitTime;                                               // +0x40 Ego_r.pdb
    float TriggerTime;                                                  // +0x44 Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionBehaviourPodiumEmoteNeutral) == 0x48);
#endif // FABLE_ENGINE_CAISTATEGROUP_MINIONBEHAVIOURPODIUMEMOTENEUTRAL_H
