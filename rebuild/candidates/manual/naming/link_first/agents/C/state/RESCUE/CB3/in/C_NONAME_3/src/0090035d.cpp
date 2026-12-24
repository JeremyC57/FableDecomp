// CAIStateGroup_TrollBase::CAIStateGroup_TrollBase() -- base CAIStateGroupBase(), own vtable, then the PEnemy member (+0x14)
// Leaf: ??0CAIStateGroup_TrollBase@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090035D, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128C008 (RTTI .?AVCAIStateGroup_TrollBase@@, base CAIStateGroupBase : CBaseClass); member vtable 0x0123E7D8 = RTTI .?AV?$CIntelligentPointer@VCThingCreatureBase@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_TrollBase@@QAE@XZ.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Layout: engine/CAIStateGroupBase.h's retail branch (CAIStateGroupBase : CBaseClass, 0x14); Ego_r.pdb CAIStateGroup_TrollBase::PEnemy +0x14; the members before it
//   are left unmodelled. CBaseIntelligentPointer / CIntelligentPointer<T>: the chunk 703 model (0x00900B41).
// Shape: user default ctor, empty; CIntelligentPointer's ctor inlines to the base call + vtable store after this class's own vtable store.
// History: generated in a chunk batch for a repeated body shape over the CBase_008fd255 / CMemberBase_00a01b10 stand-ins; re-authored on the
//   PDB classes in naming wave 32 (family aisg).
#pragma optimize("s", on)   // the deleting destructor 0x00900384 has the size-optimised form (28 bytes)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroupBase.h"                  // CAIStateGroupBase : CBaseClass (0x14), ctor 0x008FD255

class CBaseObjectPointer;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
class CThingCreatureBase;

class CAIStateGroup_TrollBase : public CAIStateGroupBase {      // vtable 0x0128C008
public:
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& scriptName);   // slot 1, 0x0094D780
    virtual bool IsTimingCritical() const;                               // slot 7, 0x00900381 (FableWin.pdb, one PDB)
public:
    CIntelligentPointer<CThingCreatureBase> PEnemy;                     // +0x14
    CAIStateGroup_TrollBase();
};

inline CAIStateGroup_TrollBase::CAIStateGroup_TrollBase()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceConstructor(CAIStateGroup_TrollBase* group) { group->CAIStateGroup_TrollBase::CAIStateGroup_TrollBase(); }   // no `new`: the class is abstract (slot 12)
#pragma inline_depth()
}

namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor 0x008FDDAA, which the deleting destructor then calls as in retail. Never called.
#pragma inline_depth(0)
void DestroyOne(CAIStateGroup_TrollBase& group) { group.CAIStateGroup_TrollBase::~CAIStateGroup_TrollBase(); }
#pragma inline_depth()
}
