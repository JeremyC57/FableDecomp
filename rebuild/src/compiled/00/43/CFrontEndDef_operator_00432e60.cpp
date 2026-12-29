// CFrontEndDef::operator=(const CFrontEndDef&) -- def copy with the whole base chain inlined: CDefClassBase (root base, PDefManager, GlobalIndex, three flag bits), CParentDefClassBase (InstantiationName, SubDefInfoMap), then the front-end fields
// Leaf: ??4CFrontEndDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00432E60, 137 bytes.
// Identity: reached through the `jmp` thunk at 0x00432E50 in slot 19 of vtable 0x01230FBC = CFrontEndDef
//   (rtti-vtables.tsv); the manifest label "operator=" (module CThingBuildingDef) is propagated.
// Callees: the CDefClassBase root base's operator= @ 0x00431F60 (copies +0x04..+0x18; manifest
//   "CTCPhysicsBase::ConstructFromParams", propagated), SubDefInfoMap's vector operator= @ 0x00431F90,
//   vector<CCharString>::operator= @ 0x00432EE9 (manifest "CCombatWheel::operator=", propagated).
// Layout (PDB names, retail offsets; retail CParentDefClassBase is byte-packed as in the landed 0x007D79C0):
//   CDefClassBase: root base +0x00..+0x1c, PDefManager +0x1c, GlobalIndex +0x20, Setup/Template/DefaultValsApplied
//   bits 0/1/2 of +0x24; CParentDefClassBase: InstantiationName +0x25, SubDefInfoMap +0x29 (vector +0x29, empty
//   comparator +0x35, sorted flag +0x36); CFrontEndDef: vAttractModeMovie +0x3c (12-byte retail vector, PDB +0x40),
//   ErrorMessageBackgroundGraphic +0x48, ButtonABigGraphic +0x4c, ButtonBBigGraphic +0x50 (PDB +0x50/+0x54/+0x58).
// Shape: this function sits in the CDefClassBase TU (next to the out-of-line copy at 0x00431F10), so the implicit
//   CDefClassBase assignment is inlined here too: the root call, two dwords, then each 1-bit field copied as
//   `x ^ ((x ^ y) & mask)`; CParentDefClassBase and CVectorMap implicit assignments follow inline.
// Base classes from the shared headers (2026-12-28): engine/CResource.h, CDefClassBase.h, CParentDefClassBase.h and CVectorMap.h, with the switches of the landed
//   0x004321F0 of the same unit. The class of the row itself keeps its small declaration, because the shared one leaves operator= to the compiler
//   (it is compiler-generated in the PDBs) and the function would then be inline.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CRESOURCE_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

class CFrontEndDef : public CParentDefClassBase { public:
    std::vector<CCharString> vAttractModeMovie;       // +0x3c
    long ErrorMessageBackgroundGraphic;                 // +0x48
    long ButtonABigGraphic;                             // +0x4c
    long ButtonBBigGraphic;                             // +0x50
    CFrontEndDef& operator=(const CFrontEndDef& other);
};

CFrontEndDef& CFrontEndDef::operator=(const CFrontEndDef& other)
{
    CParentDefClassBase::operator=(other);
    vAttractModeMovie = other.vAttractModeMovie;
    ErrorMessageBackgroundGraphic = other.ErrorMessageBackgroundGraphic;
    ButtonABigGraphic = other.ButtonABigGraphic;
    ButtonBBigGraphic = other.ButtonBBigGraphic;
    return *this;
}
