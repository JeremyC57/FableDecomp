// CArmourDef::CArmourDef() -- the CParentDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0CArmourDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458573, 42 bytes.
// Name: Ego_r.pdb 0x00465A46, FableWin.pdb 0x0194A2E5. It stores the class table 0x01234AEC (RTTI name CArmourDef).
// Class: engine/CArmourDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARMOURDEF_COPY_DECLS
#define FABLE_RETAIL_CARMOURDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CARMOURDEF_DTOR_DECL
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CArmourDef.h"
#pragma optimize("s", on)

CArmourDef::CArmourDef()
{
}
