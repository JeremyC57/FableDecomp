// CAIStateGroup_HoverWanderAroundThing::CAIStateGroup_HoverWanderAroundThing() -- base CAIStateGroup_HoverMovementBase(), own vtable, then the PThing member (+0x1c)
// Leaf: ??0CAIStateGroup_HoverWanderAroundThing@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00902907, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128D1BC (RTTI .?AVCAIStateGroup_HoverWanderAroundThing@@, base CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase : CBaseClass); member vtable 0x0125C29C = RTTI .?AV?$CIntelligentPointer@$$CBVCThingGameObject@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_HoverWanderAroundThing@@QAE@XZ.
// Callees: CAIStateGroup_HoverMovementBase::CAIStateGroup_HoverMovementBase 0x008FF720 (??0CAIStateGroup_HoverMovementBase@@QAE@XZ), CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass, 0x14); Ego_r.pdb CAIStateGroup_HoverWanderAroundThing::PThing +0x1c; the members before it
//   are left unmodelled. CBaseIntelligentPointer / CIntelligentPointer<T>: the chunk 703 model (0x00900B41).
// Shape: user default ctor, empty; CIntelligentPointer's ctor inlines to the base call + vtable store after this class's own vtable store.
// History: generated in a chunk batch for a repeated body shape over the CBase_008ff720 / CMemberBase_00a01b10 stand-ins; re-authored on the
//   PDB classes in naming wave 32 (family aisg).
// NF471 (T3 nf303 0x008FD288, the r469a declaration-only form): retail's ~CAIStateGroup_EnemyCreatureBase is the implicit one, kept once at 0x008FD769
//   (both PDBs flag it compiler-generated; owner 0x008FF744 on engine/CAIStateGroup_EnemyCreatureBase.h). This local model's implicit copy was not retail's (the
//   19-byte ~CAIStateGroupBase shape: the model gives PTargetThing no destructor), so the destructor is declared here and the object
//   references 0x008FD769's ??1CAIStateGroup_EnemyCreatureBase@@UAE@XZ; the row's own bytes are unchanged.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#include "engine/CAIStateGroupBase.h"                  // CAIStateGroupBase : CBaseClass (0x14), ctor 0x008FD255

class CBaseObjectPointer;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class C3DVector; class CAIBrain; class CCharString; class CThingAICreature; enum EAIActionRepeat; enum EAIActionReturn; enum EAIStateGroupType; enum EMovementType; enum EScriptAIPriority;
#pragma pack(pop)
class CThingGameObject;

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
    CAIStateGroup_EnemyCreatureBase();                         // ??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ (Ego_r.pdb / FableWin.pdb)
    unsigned char _unmodeled14[0x1c - 0x14];       // Ego_r.pdb: PTargetThing +0x14
};

class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual ~CAIStateGroup_HoverMovementBase();
    virtual EAIActionReturn AIAction_MoveToPosAndFacePos(EAIActionRepeat, const C3DVector &, const C3DVector &, bool &, EMovementType);
                    // RTTI CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase
public:                                  // ctor FableWin.pdb only (??0CAIStateGroup_HoverMovementBase@@QAE@XZ): inlined into this row
};

class CAIStateGroup_HoverWanderAroundThing : public CAIStateGroup_HoverMovementBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual bool IsRunnable();
    virtual void Update();
      // vtable 0x0128D1BC
public:
    CIntelligentPointer<const CThingGameObject> PThing;                     // +0x1c
    CAIStateGroup_HoverWanderAroundThing();
};

CAIStateGroup_HoverWanderAroundThing::CAIStateGroup_HoverWanderAroundThing()
{
}
