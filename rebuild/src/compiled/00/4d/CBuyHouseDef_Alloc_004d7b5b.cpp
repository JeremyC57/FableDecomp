// CBuyHouseDef::Alloc() -- factory of the definition class: new CBuyHouseDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x0123A61C)
// Leaf: ?Alloc@CBuyHouseDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D7B5B, 36 bytes.
// Name: Ego_r.pdb 0x004F32B8, FableWin.pdb 0x01B9D7F6.
// Identity: the block has sizeof(CBuyHouseDef) bytes, and the stored class table 0x0123A61C is CBuyHouseDef's by RTTI.
// Class: engine/CBuyHouseDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x004D324B (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBUYHOUSEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CBUYHOUSEDEF_ALLOC
#include "engine/CBuyHouseDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CBuyHouseDef::Alloc()
{
    return new CBuyHouseDef;
}
