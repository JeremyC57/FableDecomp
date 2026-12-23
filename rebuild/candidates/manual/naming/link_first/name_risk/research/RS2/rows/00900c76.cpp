// CAIStateGroup_HoverAttackUnlessTargetIsFleeing::CAIStateGroup_HoverAttackUnlessTargetIsFleeing() -- base CAIStateGroup_EnemyCreatureBase(), then this class's own vtable
// Leaf: ??0CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900C76, 18 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128C694 (RTTI .?AVCAIStateGroup_HoverAttackUnlessTargetIsFleeing@@, base chain CAIStateGroup_HoverAttack : CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase : CBaseClass); FableWin.pdb ??0CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@QAE@XZ.
// Callees: CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase 0x008FF720 (??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ, Ego_r.pdb / FableWin.pdb; the callee stores the CAIStateGroup_EnemyCreatureBase vtable).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass); no member is touched, so none is modelled.
// Shape: a polymorphic class with no members of its own to initialise; the ctor of CAIStateGroup_HoverAttack / CAIStateGroup_HoverMovementBase is inlined (FableWin.pdb-only symbol), so the call goes to CAIStateGroup_EnemyCreatureBase.
// History: generated in a chunk batch ("One of 265 bodies of this shape") over the invented base ??0CAIStateGroupBehaviourBase@N_008ff720@@QAE@XZ;
//   re-authored on the RTTI / PDB classes in naming wave 32 (family aisd).
// NF471 (T3 nf303 0x008FD288, the r469a declaration-only form): retail's ~CAIStateGroup_EnemyCreatureBase is the implicit one, kept once at 0x008FD769
//   (both PDBs flag it compiler-generated; owner 0x008FF744 on engine/CAIStateGroup_EnemyCreatureBase.h). This local model's implicit copy was not retail's (the
//   19-byte ~CAIStateGroupBase shape: the model gives PTargetThing no destructor), so the destructor is declared here and the object
//   references 0x008FD769's ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ; the row's own bytes are unchanged.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"                  // CAIStateGroupBase : CBaseClass (0x14), ctor 0x008FD255
class C3DVector; class CAIBrain; class CCharString; class CThingAICreature; enum EAIActionRepeat; enum EAIActionReturn; enum EAIStateGroupType; enum EMovementType; enum EScriptAIPriority;

class CAIStateGroup_EnemyCreatureBase : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void OnActivate();
    virtual void Cleanup();
    virtual bool IsRunnable();
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void Init();
    virtual bool IsRunnableLeaf();
    virtual void OnActivateLeaf();
    virtual void CleanupLeaf();
    virtual float GetCombatProximity() const;
    virtual float GetCombatMinDistance() const;
    virtual bool IsCombatStateGroup() const = 0;
    virtual bool IsRequireDirectAwarenessOfThing() const;
                   // RTTI CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase
public:
    virtual ~CAIStateGroup_EnemyCreatureBase();         // ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ 0x008FD769 (implicit in retail; declared here only)
    CAIStateGroup_EnemyCreatureBase();                     // 0x008FF720 ??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ (Ego_r.pdb / FableWin.pdb)
};

class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual ~CAIStateGroup_HoverMovementBase();
    virtual EAIActionReturn AIAction_MoveToPosAndFacePos(EAIActionRepeat, const C3DVector &, const C3DVector &, bool &, EMovementType);
                   // RTTI CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase
public:                                 // ctor FableWin.pdb only (??0CAIStateGroup_HoverMovementBase@@QAE@XZ): inlined into this row, which calls the base ctor directly
};

class CAIStateGroup_HoverAttack : public CAIStateGroup_HoverMovementBase {                   // RTTI CAIStateGroup_HoverAttack : CAIStateGroup_HoverMovementBase
public:                                 // ctor FableWin.pdb only (??0CAIStateGroup_HoverAttack@@QAE@XZ): inlined into this row, which calls the base ctor directly
};

class CAIStateGroup_HoverAttackUnlessTargetIsFleeing : public CAIStateGroup_HoverAttack {      // vtable 0x0128C694
public:
    CAIStateGroup_HoverAttackUnlessTargetIsFleeing();
};

CAIStateGroup_HoverAttackUnlessTargetIsFleeing::CAIStateGroup_HoverAttackUnlessTargetIsFleeing()
{
}
