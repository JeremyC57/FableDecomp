// CAIStateGroup_HoverMovementBase: class body of headers/CAIStateGroup_HoverMovementBase.h (complete header there)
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
