#ifndef FABLE_ENGINE_CAISTATEGROUP_HOVERMOVEMENTBASE_H
#define FABLE_ENGINE_CAISTATEGROUP_HOVERMOVEMENTBASE_H
// New header (chunk Q17, row 0x0095B820). RTTI .?AVCAIStateGroup_HoverMovementBase@@ : CAIStateGroup_EnemyCreatureBase (no own data:
// the derived CAIStateGroup_HoverHornetQueen's first Ego_r.pdb member is at +0x1C, right after PTargetThing). Member functions: the
// Ego_r.pdb name set (protected AIAction_MoveToAndFaceThingAtDistance / AIAction_MoveToPosProximityAndFacePos, protected virtual
// AIAction_MoveToPosAndFacePos), declarations only. Needs FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE.
#include "engine/CAIStateGroup_EnemyCreatureBase.h"
class C3DVector;
class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase {
#ifdef FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_INLINE_DTOR   // agent BEH8 (rows 0x0090295A / 0x009029C6 Allocs, slot-0 ??_G gate): the dtor as retail has it, inline and empty; no layout change
protected: virtual ~CAIStateGroup_HoverMovementBase() { }                // Ego_r + FableWin: user-declared, protected virtual; retail inlines it in every derived ??_G (store 0x0128A1DC, call ~EnemyCreatureBase 0x008FD769)
private:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_ATTACK_PASS23
 // Retail opt-in (Codex pass23): exact both-PDB protected proximity/face method, native0091d510.
protected:
 EAIActionReturn AIAction_MoveToPosProximityAndFacePos(EAIActionRepeat,const C3DVector&,float,const C3DVector&,bool&,EMovementType);
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
protected:
    // slot 22 (0x0091D7F0) ?AIAction_MoveToPosAndFacePos@CAIStateGroup_HoverMovementBase@@MAE?AW4EAIActionReturn@@W4EAIActionRepeat@@ABVC3DVector@@1AA_NW4EMovementType@@@Z
    virtual EAIActionReturn AIAction_MoveToPosAndFacePos(EAIActionRepeat repeat, const C3DVector& pos, const C3DVector& facePos, bool& reached, EMovementType movement);
#endif
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CAIStateGroup_HoverMovementBase) == 0x1c);
#endif
