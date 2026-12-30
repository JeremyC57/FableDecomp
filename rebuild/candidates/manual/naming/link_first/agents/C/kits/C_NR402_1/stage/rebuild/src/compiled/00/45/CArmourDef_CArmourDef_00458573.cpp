// CArmourDef::CArmourDef() -- the CParentDefClassBase base, this def's vtable, then its three class-type members' constructors
// Leaf: ??0CArmourDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00458573, 42 bytes.
// Name: Ego_r.pdb 0x00465A46, FableWin.pdb 0x0194A2E5. It stores the class table 0x01234AEC (RTTI name CArmourDef).
// Class: engine/CArmourDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Unit: the constructor names the class table, whose slot 18 is Transfer 0x004615FB (its body stands in the class, engine/CArmourDef.h). So this file also gives
//   Transfer, CPersistContext::TransferMap 0x00461660 / 0x00461894 and GFSerialiseMapBinaryOut 0x00461695 / 0x004618C9; these five rows include it.
//   The binary readers 0x004616D6 / 0x0046190A are declared only.
// Shape: the definition modules are compiled for size. The pragma stands before engine/CArmourDef.h, because the body of Transfer there is written for size too,
//   and behind the other headers, so that their inline functions keep the command line's setting.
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
#define FABLE_RETAIL_CARMOURDEF_TRANSFER_BODY
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CPersistTraits.h"
#pragma optimize("s", on)
#include "engine/CArmourDef.h"

CArmourDef::CArmourDef()
{
}
