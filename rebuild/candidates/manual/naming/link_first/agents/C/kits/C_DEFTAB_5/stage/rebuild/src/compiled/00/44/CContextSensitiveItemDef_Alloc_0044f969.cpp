// CContextSensitiveItemDef::Alloc() -- factory of the definition class: new CContextSensitiveItemDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x0123227C)
// Leaf: ?Alloc@CContextSensitiveItemDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044F969, 36 bytes.
// Name: Ego_r.pdb 0x0045482E, FableWin.pdb 0x0194AFE9.
// Identity: the block has sizeof(CContextSensitiveItemDef) bytes, and the stored class table 0x0123227C is CContextSensitiveItemDef's by RTTI.
// Class: engine/CContextSensitiveItemDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x0044C368 (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_CLASS
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_RTTI_DECLS
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCONTEXTSENSITIVEITEMDEF_ALLOC
#include "engine/CContextSensitiveItemDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CContextSensitiveItemDef::Alloc()
{
    return new CContextSensitiveItemDef;
}
