// CConfigOptionsDefaultsDef::Alloc() -- factory of the definition class: new CConfigOptionsDefaultsDef, with the compiler's own default constructor expanded (the constructors of the base definitions, expanded, then the class table 0x0123125C)
// Leaf: ?Alloc@CConfigOptionsDefaultsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00434660, 73 bytes.
// Name: Ego_r.pdb 0x004429A0, FableWin.pdb 0x0194B93B.
// Identity: the block has sizeof(CConfigOptionsDefaultsDef) bytes, and the stored class table 0x0123125C is CConfigOptionsDefaultsDef's by RTTI.
// Class: engine/CConfigOptionsDefaultsDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
//   The default constructor 0x00434240 (both PDBs mark it compiler-generated in the type records) and the deleting destructor stand in this unit as COMDATs.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_PASS22
#define FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCONFIGOPTIONSDEFAULTSDEF_ALLOC
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CConfigOptionsDefaultsDef.h"

CDefClassBase* FABLE_FASTCALL CConfigOptionsDefaultsDef::Alloc()
{
    return new CConfigOptionsDefaultsDef;
}
