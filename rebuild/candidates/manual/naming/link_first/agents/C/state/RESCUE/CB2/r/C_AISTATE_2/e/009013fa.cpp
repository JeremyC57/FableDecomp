// CAIStateGroup_VersusEnemyBase::CAIStateGroup_VersusEnemyBase() -- the base class, the class table, then the tracked pointer PTargetThing (+0x14)
// Leaf: ??0CAIStateGroup_VersusEnemyBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009013FA, 36 bytes, thiscall, `ret`.
// Identity: stores the class table 0x0128CBA4 (RTTI .?AVCAIStateGroup_VersusEnemyBase@@, 15 slots); Ego_r.pdb and FableWin.pdb.
// Callees: CAIStateGroupBase::CAIStateGroupBase 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10; the class table of the pointer is 0x0123E7D8 (CThingCreatureBase).
// Class (account C, 2026-12-26): on engine/CAIStateGroup_VersusEnemyBase.h; both PDBs mark the constructor compiler-generated, its body stands in the class.
// The deleting destructor of CIntelligentPointer<CThingCreatureBase> is size-mode code in Fable.exe (0x004D6915), like this file.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_RTTI_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONACTIVATE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_ONREPLACE
#define FABLE_RETAIL_CAISTATEGROUP_VERSUSENEMYBASE_CTOR_INLINE
#define FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29
#define FABLE_RETAIL_C3DVECTOR
#pragma optimize("s", on)
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroup_VersusEnemyBase.h"

namespace {
// Fidelity: scaffolding, not retail; unused: a class over the abstract base, so that the compiler writes the constructor of the base out of line
class __declspec(novtable) CAIStateGroup_VersusEnemyBaseScaffold : public CAIStateGroup_VersusEnemyBase { public: CAIStateGroup_VersusEnemyBaseScaffold(); };
#pragma inline_depth(0)
CAIStateGroup_VersusEnemyBaseScaffold::CAIStateGroup_VersusEnemyBaseScaffold() { }
#pragma inline_depth()
}
