#ifndef FABLE_ENGINE_CAISTATEGROUP_EATATTABLE_H
#define FABLE_ENGINE_CAISTATEGROUP_EATATTABLE_H
// New header (agent BEH11, 2026-12-06; R522-7 port of row 0x0096C870 CAIStateGroup_EatAtTable::InitStateGroup, agent BEH10's held respell). The
// polymorphic retail class, declarations only. RTTI .?AVCAIStateGroup_EatAtTable@@ : CAIStateGroupBase (ghidra_out/rtti_bases.tsv); vftable
// slots (tools/vfs.py): 5 IsStillValid 0x0096D190, 10 OnReplace 0x0096CFC0, 11 IsRunnable 0x0096D450, 12 Update 0x0096CD70, 13 InitStateGroup
// 0x0096C870, 14 / 15 _purecall: GetBuilding() const / IsTime() const (the derived EatAtHome / EatAtTavern overrides, Ego_r + FableWin
// ?GetBuilding@...@@MBEPAVCThingBuilding@@XZ / ?IsTime@...@@MBE_NXZ; EatAtHome's vftable slots 14 0x0096CB20 / 15 0x0096D200). Spellings
// Ego_r.pdb + FableWin.pdb (protected `MAE` / `MBE`; GetSeat / WalkTo / Eat protected non-virtual `IAE`). Members: Ego_r.pdb
// (struct_layouts_egor.tsv, sizeof 0x4C) at their offsets. The ctor ??0CAIStateGroup_EatAtTable@@QAE@XZ (both PDBs) is left to the Alloc rows
// (R1). Needs (defined by the including row, above its first #include): FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS,
// FABLE_RETAIL_CINTELLIGENTPOINTER.
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
class CWorld; class CThing; class CThingAICreature; class CThingBuilding;
class CAIStateGroup_EatAtTable : public CAIStateGroupBase {
protected:
    virtual bool IsStillValid() const;                                  // slot 5  0x0096D190 ?IsStillValid@CAIStateGroup_EatAtTable@@MBE_NXZ
    virtual void OnReplace();                                           // slot 10 0x0096CFC0 ?OnReplace@CAIStateGroup_EatAtTable@@MAEXXZ
    virtual bool IsRunnable();                                          // slot 11 0x0096D450 ?IsRunnable@CAIStateGroup_EatAtTable@@MAE_NXZ
    virtual void Update();                                              // slot 12 0x0096CD70 ?Update@CAIStateGroup_EatAtTable@@MAEXXZ
    virtual void InitStateGroup(const CWorld& world, CThingAICreature& creature);   // slot 13 0x0096C870 ?InitStateGroup@CAIStateGroup_EatAtTable@@MAEXABVCWorld@@AAVCThingAICreature@@@Z
    virtual CThingBuilding* GetBuilding() const = 0;                    // slot 14 _purecall
    virtual bool IsTime() const = 0;                                    // slot 15 _purecall
    bool GetSeat();                                                     // ?GetSeat@CAIStateGroup_EatAtTable@@IAE_NXZ
    bool WalkTo(C3DVector pos, CRightHandedSet rhset);                  // ?WalkTo@CAIStateGroup_EatAtTable@@IAE_NVC3DVector@@VCRightHandedSet@@@Z
    bool Eat(CThing* food);                                             // ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z
    CIntelligentPointer<CThing> Table;                                  // +0x14 Ego_r.pdb
    long            SeatIndex;                                          // +0x1c Ego_r.pdb
    long            SeatActionPointIndex;                               // +0x20 Ego_r.pdb
    C3DVector       SeatPos;                                            // +0x24 Ego_r.pdb
    CRightHandedSet SeatRHSet;                                          // +0x30 Ego_r.pdb
    float           Duration;                                           // +0x48 Ego_r.pdb
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_EatAtTable) == 0x4c);
#endif // FABLE_ENGINE_CAISTATEGROUP_EATATTABLE_H
