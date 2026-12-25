// CVillageMemberDef::Alloc() -- factory of the definition class: new CVillageMemberDef, with the compiler's own default constructor expanded (the base's constructor 0x0044C0C0 then the class table 0x0123E854)
// Leaf: ?Alloc@CVillageMemberDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DA7AD, 36 bytes.
// Name: Ego_r.pdb 0x004F4854, FableWin.pdb 0x01B96400.
// Identity: the block has sizeof(CVillageMemberDef) bytes, and the stored class table 0x0123E854 is CVillageMemberDef's by RTTI.
// Class: engine/CVillageMemberDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x004D7A0F (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CVILLAGEMEMBERDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CVILLAGEMEMBERDEF_ALLOC
#include "engine/CVillageMemberDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CVillageMemberDef::Alloc()
{
    return new CVillageMemberDef;
}
