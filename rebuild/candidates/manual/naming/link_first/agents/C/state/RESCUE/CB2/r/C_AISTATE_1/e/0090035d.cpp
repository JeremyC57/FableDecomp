// CAIStateGroup_TrollBase::CAIStateGroup_TrollBase() -- base CAIStateGroupBase(), own vtable, then the PEnemy member (+0x14)
// Leaf: ??0CAIStateGroup_TrollBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090035D, 36 bytes, thiscall, `ret`.
// Identity: stores own vtable 0x0128C008 (RTTI .?AVCAIStateGroup_TrollBase@@, base CAIStateGroupBase : CBaseClass); member vtable 0x0123E7D8 = RTTI .?AV?$CIntelligentPointer@VCThingCreatureBase@@@@; Ego_r.pdb / FableWin.pdb
//   ??0CAIStateGroup_TrollBase@@QAE@XZ.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10 (??0CBaseIntelligentPointer@@QAE@XZ, Ego_r.pdb / FableWin.pdb).
// Class (account C, 2026-12-26): on engine/CAIStateGroup_TrollBase.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
#pragma optimize("s",on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_TROLLBASE_CTOR_INLINE
#include "engine/CAIStateGroup_TrollBase.h"

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_TrollBaseScaffold : public CAIStateGroup_TrollBase { public: CAIStateGroup_TrollBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_TrollBaseScaffold::CAIStateGroup_TrollBaseScaffold() { }
#pragma inline_depth()
}
