// CCombatTypeDef::CCombatTypeDef() -- def default constructor: CParentDefClassBase base, vtable, the three vectors emptied, then the attack-pattern map built
// Leaf: ??0CCombatTypeDef@@QAE@XZ
// Retail: Fable.exe @ 0x00455DA3, 58 bytes (/Os def module: unaligned entry), thiscall `ret`, returns this.
// Identity: the stored vtable 0x01233744 is RTTI .?AVCCombatTypeDef@@; PDB name set `??0CCombatTypeDef@@QAE@XZ`; only
// caller the def factory thunk at 0x0045C505. The catalog label C3DMeshMaterial is propagated.
// Callees: CParentDefClassBase::CParentDefClassBase() 0x00430370; map<ECombatCreatureType,long>::map() 0x0045338B
// (STLport map default ctor, out of line: it calls the _Rb_tree(compare, allocator) ctor 0x00451876).
// Layout: Ego_r.pdb CCombatTypeDef, each offset retail = Ego_r - 4 (the base's container) - 4 per vector before it:
// DefenderCombatRingOccupationNumbers +0x3C, CombatSequence +0x50, CombatSequenceDef +0x5C, AttackPatterns +0x84.
// engine/CCombatTypeDef.h is data-only (flattened vptr, Dinkumware sizes), so the class is modelled locally.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCOMBATTYPEDEF
#define FABLE_RETAIL_CCOMBATTYPEDEF_TRANSFER
#define FABLE_RETAIL_CCOMBATTYPEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCOMBATTYPEDEF_DTOR_DECL
#define FABLE_RETAIL_CCOMBATTYPEDEF_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCombatTypeDef.h"
#pragma optimize("s", on)

CCombatTypeDef::CCombatTypeDef()
{
}
