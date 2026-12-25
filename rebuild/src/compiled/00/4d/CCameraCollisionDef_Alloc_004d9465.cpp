// CCameraCollisionDef::Alloc() -- factory of the definition class: new CCameraCollisionDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x0123DFBC)
// Leaf: ?Alloc@CCameraCollisionDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D9465, 36 bytes.
// Name: Ego_r.pdb 0x004F422D, FableWin.pdb 0x01BBE90E.
// Identity: the block has sizeof(CCameraCollisionDef) bytes, and the stored class table 0x0123DFBC is CCameraCollisionDef's by RTTI.
// Class: engine/CCameraCollisionDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x004D6239 (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCAMERACOLLISIONDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCAMERACOLLISIONDEF_ALLOC
#include "engine/CCameraCollisionDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CCameraCollisionDef::Alloc()
{
    return new CCameraCollisionDef;
}
