// CStockItemDef::Alloc() -- factory of the definition class: new CStockItemDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x0123B74C)
// Leaf: ?Alloc@CStockItemDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D8482, 36 bytes.
// Name: Ego_r.pdb 0x004F38B6, FableWin.pdb 0x01BA82C5.
// Identity: the block has sizeof(CStockItemDef) bytes, and the stored class table 0x0123B74C is CStockItemDef's by RTTI.
// Class: engine/CStockItemDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x004D40FE (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CSTOCKITEMDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CSTOCKITEMDEF_ALLOC
#include "engine/CStockItemDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CStockItemDef::Alloc()
{
    return new CStockItemDef;
}
