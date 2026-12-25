// CInventoryDef::CInventoryDef() -- construct the inventory screen definition: the def base, then the member constructors (the item lists and colour tables empty, the font string reference unset, every engine graphic cleared)
// Leaf: ??0CInventoryDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004550AC, 1016 bytes.
// Name: Ego_r.pdb 0x0046BD3C, FableWin.pdb 0x0192A345. It stores the class table 0x01233404 (RTTI name CInventoryDef).
// Class: engine/CInventoryDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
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
