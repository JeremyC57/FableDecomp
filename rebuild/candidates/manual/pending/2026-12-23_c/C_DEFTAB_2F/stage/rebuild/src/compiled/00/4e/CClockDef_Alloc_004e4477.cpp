// CClockDef::Alloc() -- factory of the definition class: new CClockDef
// Leaf: ?Alloc@CClockDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004E4477, 22 bytes.
// Name: Ego_r.pdb 0x00507A57, FableWin.pdb 0x01B9EC1C.
// Identity: push 0x38 = sizeof(CClockDef); the constructor 0x004E380E, which it reaches by a jump, stores the class table 0x01242C34 of CClockDef (RTTI).
// Class: engine/CClockDef.h. The default constructor (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line's setting.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#include "engine/CClockDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CClockDef::Alloc()
{
    return new CClockDef;
}
