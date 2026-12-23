#ifndef FABLE_ENGINE_CAISTATEGROUP_HOVERMOVEMENTBASE_H
#define FABLE_ENGINE_CAISTATEGROUP_HOVERMOVEMENTBASE_H
// New header (chunk Q17, row 0x0095B820). RTTI .?AVCAIStateGroup_HoverMovementBase@@ : CAIStateGroup_EnemyCreatureBase (no own data:
// the derived CAIStateGroup_HoverHornetQueen's first Ego_r.pdb member is at +0x1C, right after PTargetThing). Member functions: the
// Ego_r.pdb name set (protected AIAction_MoveToAndFaceThingAtDistance / AIAction_MoveToPosProximityAndFacePos, protected virtual
// AIAction_MoveToPosAndFacePos), declarations only. Needs FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE.
#include "engine/CAIStateGroup_EnemyCreatureBase.h"
class C3DVector;
class C3DVector; enum EAIActionRepeat; enum EAIActionReturn; enum EMovementType;
class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
#if !((defined(FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR)))
    virtual ~CAIStateGroup_HoverMovementBase();
#endif
    virtual EAIActionReturn AIAction_MoveToPosAndFacePos(EAIActionRepeat, const C3DVector &, const C3DVector &, bool &, EMovementType);

#ifdef FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR   // agent BEH8 (rows 0x0090295A / 0x009029C6 Allocs, slot-0 ??_G gate): the dtor as retail has it, inline and empty; no layout change
protected: virtual ~CAIStateGroup_HoverMovementBase() { }                // Ego_r + FableWin: user-declared, protected virtual; retail inlines it in every derived ??_G (store 0x0128A1DC, call ~EnemyCreatureBase 0x008FD769)
private:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_ATTACK_PASS23
 // Retail opt-in (Codex pass23): exact both-PDB protected proximity/face method, native0091d510.
protected:
 EAIActionReturn AIAction_MoveToPosProximityAndFacePos(EAIActionRepeat,const C3DVector&,float,const C3DVector&,bool&,EMovementType);
#endif
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CAIStateGroup_HoverMovementBase) == 0x1c);
#endif
