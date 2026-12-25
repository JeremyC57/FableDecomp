// CDragonActionHoverDef::Alloc() -- factory of the definition class: new CDragonActionHoverDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x01232814)
// Leaf: ?Alloc@CDragonActionHoverDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0044FEC7, 36 bytes.
// Name: Ego_r.pdb 0x00454B1A, FableWin.pdb 0x0194E3A3.
// Identity: the block has sizeof(CDragonActionHoverDef) bytes, and the stored class table 0x01232814 is CDragonActionHoverDef's by RTTI.
// Class: engine/CDragonActionHoverDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x0044C5E9 (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDragonActionHoverDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CDragonActionHoverDef::Alloc()
{
    return new CDragonActionHoverDef;
}
