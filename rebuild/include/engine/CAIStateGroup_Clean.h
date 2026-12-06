#ifndef FABLE_ENGINE_CAISTATEGROUP_CLEAN_H
#define FABLE_ENGINE_CAISTATEGROUP_CLEAN_H
// New header (agent BEH11, 2026-12-06; R522-7 port of row 0x009174D0 CAIStateGroup_Clean::InitStateGroup, agent BEH10's held respell). The
// polymorphic retail class, declarations only. RTTI .?AVCAIStateGroup_Clean@@ : CAIStateGroupBase (ghidra_out/rtti_bases.tsv); vftable
// slots (tools/vfs.py): 2 OnActivate 0x00917520, 10 OnReplace 0x00917BB0, 11 IsRunnable 0x00917A10, 12 Update 0x009175E0, 13 InitStateGroup
// 0x009174D0, 14 _purecall (GetBuilding: overridden by CAIStateGroup_CleanHouse 0x00917AD0 / CAIStateGroup_CleanWork 0x00917DB0, both
// ?GetBuilding@...@@MAEPAVCThingBuilding@@XZ in Ego_r + FableWin; the pure slot has no symbol, its name and access are the overrides').
// Spellings and access: Ego_r.pdb + FableWin.pdb (OnActivate / IsRunnable / Update / InitStateGroup protected `MAE`, OnReplace public `UAE`).
// Members: Ego_r.pdb (struct_layouts_egor.tsv, sizeof 0x28) at their offsets.
// Needs (defined by the including row, above its first #include): FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS.
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
class CWorld; class CThingAICreature; class CThingBuilding;
class CAIStateGroup_Clean : public CAIStateGroupBase {
#ifdef FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
    // Opt-in (agent BEH12, 2026-12-06, the CleanHouse / CleanWork Allocs 0x008FFEF4 / 0x008FFF34, which call it): the default constructor
    // ??0CAIStateGroup_Clean@@QAE@XZ (Ego_r.pdb + FableWin.pdb), user-declared public in both type records (ctorq.py; R1: declared with the PDB
    // access), out of line in retail 0x008FDB27. Declaration only, no layout change.
public:
    CAIStateGroup_Clean();                                              // 0x008FDB27
#endif
public:
    virtual void OnReplace();                                           // slot 10 0x00917BB0 ?OnReplace@CAIStateGroup_Clean@@UAEXXZ
protected:
    virtual void OnActivate();                                          // slot 2  0x00917520 ?OnActivate@CAIStateGroup_Clean@@MAEXXZ
    virtual bool IsRunnable();                                          // slot 11 0x00917A10 ?IsRunnable@CAIStateGroup_Clean@@MAE_NXZ
    virtual void Update();                                              // slot 12 0x009175E0 ?Update@CAIStateGroup_Clean@@MAEXXZ
    virtual void InitStateGroup(const CWorld& world, CThingAICreature& creature);   // slot 13 0x009174D0 ?InitStateGroup@CAIStateGroup_Clean@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
    virtual CThingBuilding* GetBuilding() = 0;                          // slot 14 _purecall
    bool  Cleaning;                                                     // +0x14 Ego_r.pdb
    bool  KneelingIntoCleaning;                                         // +0x15 Ego_r.pdb
    long  FrameToClean;                                                 // +0x18 Ego_r.pdb
    long  CleanActionID;                                                // +0x1c Ego_r.pdb
    float GroundFloorZPos;                                              // +0x20 Ego_r.pdb
    bool  Initialised;                                                  // +0x24 Ego_r.pdb
};
FABLE_STATIC_ASSERT_AT(31, sizeof(CAIStateGroup_Clean) == 0x28);
#endif // FABLE_ENGINE_CAISTATEGROUP_CLEAN_H
