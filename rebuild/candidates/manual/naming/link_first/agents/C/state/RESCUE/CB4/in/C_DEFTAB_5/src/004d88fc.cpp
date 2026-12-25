// COccupiableDef::Alloc() -- factory of the definition class: new COccupiableDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x0123C514)
// Leaf: ?Alloc@COccupiableDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D88FC, 36 bytes.
// Name: Ego_r.pdb 0x004F3B80, FableWin.pdb 0x01BAFA51.
// Identity: the block has sizeof(COccupiableDef) bytes, and the stored class table 0x0123C514 is COccupiableDef's by RTTI.
// Class: engine/COccupiableDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x004D4E66 (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COCCUPIABLEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_COCCUPIABLEDEF_ALLOC
#include "engine/COccupiableDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL COccupiableDef::Alloc()
{
    return new COccupiableDef;
}
