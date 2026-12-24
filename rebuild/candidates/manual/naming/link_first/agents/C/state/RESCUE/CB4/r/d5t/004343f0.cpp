// CEngineDef::Alloc() -- factory of the definition class: new CEngineDef, with the compiler's own default constructor expanded (the constructors of the base definitions, expanded, then the class table 0x0123118C)
// Leaf: ?Alloc@CEngineDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004343F0, 12 bytes.
// Name: Ego_r.pdb 0x00442900, FableWin.pdb 0x01933588.
// Identity: the block has sizeof(CEngineDef) bytes, and the stored class table 0x0123118C is CEngineDef's by RTTI.
// Class: engine/CEngineDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x00433F90 (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CENGINEDEF_CLASS
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CEngineDef.h"

CDefClassBase* FABLE_FASTCALL CEngineDef::Alloc()
{
    return new CEngineDef;
}
