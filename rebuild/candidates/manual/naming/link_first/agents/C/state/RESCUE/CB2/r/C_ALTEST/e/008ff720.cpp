// CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase() -- base CAIStateGroupBase(), own vtable, then the PTargetThing member (+0x14)
// Leaf: ??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FF720, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128B8BC (RTTI .?AVCAIStateGroup_EnemyCreatureBase@@, base CAIStateGroupBase : CBaseClass); member vtable 0x0123E7D8 = RTTI .?AV?$CIntelligentPointer@VCThingCreatureBase@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Class (account C, 2026-12-26): on engine/CAIStateGroup_EnemyCreatureBase.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
#pragma optimize("s",on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThingCreatureBase;
#include "engine/fable_ai_action_enums.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_PURE_ISCOMBATSTATEGROUP
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_CTOR_INLINE
#include "engine/CAIStateGroup_EnemyCreatureBase.h"

#pragma optimize("",on)
inline CAIStateGroup_EnemyCreatureBase::CAIStateGroup_EnemyCreatureBase() { }
#pragma optimize("s",on)

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_EnemyCreatureBaseScaffold : public CAIStateGroup_EnemyCreatureBase { public: CAIStateGroup_EnemyCreatureBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_EnemyCreatureBaseScaffold::CAIStateGroup_EnemyCreatureBaseScaffold() { }
#pragma inline_depth()
}
