// CInventoryDef::CInventoryDef() -- construct the inventory screen definition: the def base, then the member constructors (the item lists and colour tables empty, the font string reference unset, every engine graphic cleared)
// Leaf: ??0CInventoryDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004550AC, 1016 bytes (`ret`; unaligned entry, size-optimised def module).
// Identity: stores vtable 0x01233404 (CInventoryDef); the catalog's CPSCOrbit label is wrong.
// Callees: the def base ctor 0x00430370 (CParentDefClassBase, 0x3c bytes: the landed CParentDefClassBase::CParentDefClassBase
//   row; Ego_r.pdb ??0CParentDefClassBase@@QAE@XZ; the base was named CDefClassBase here until sweep1 2026-10-25, which bound
//   ??0CDefClassBase@@QAE@XZ to 0x00430370 against the real CDefClassBase ctor 0x0042D9E0).
// Layout: Ego_r.pdb CInventoryDef member list in order; the retail STLport vectors are 12 bytes (PDB 16), CDefString a
//   long, and C2DVector / CEngineGraphic (long, two floats, two bools: 14 bytes) are 2-byte aligned (the PDB offsets
//   0x264, 0x272, 0xa4a, the retail inline stride 0xe). No engine header.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CINVENTORYDEF_FULL
#define FABLE_RETAIL_CINVENTORYDEF_TRANSFER
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CINVENTORYDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CINVENTORYDEF_DTOR_DECL
#define FABLE_RETAIL_CINVENTORYDEF_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CInventoryDef.h"
#pragma optimize("s", on)

CInventoryDef::CInventoryDef()
{
}
