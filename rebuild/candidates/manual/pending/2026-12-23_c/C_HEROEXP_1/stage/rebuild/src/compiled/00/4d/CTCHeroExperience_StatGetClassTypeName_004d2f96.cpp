// CTCHeroExperience::StatGetClassTypeName() -- the name "CTCHeroExperience"
// Leaf: ?StatGetClassTypeName@CTCHeroExperience@@SI?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D2F96, 19 bytes, __fastcall, plain `ret`.
// Name: FableWin.pdb and Ego_d.pdb.
// Calls: CCharString(const char*, long) 0x0099EBF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_CLASSTYPENAME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

namespace {
// Fidelity: scaffolding, not retail: the function stands in the class; taking its address makes the compiler write it out here, as a copy that the linker may pick. Never called.
CCharString (FABLE_FASTCALL* ReferenceStatGetClassTypeName())()
{
    return &CTCHeroExperience::StatGetClassTypeName;
}
}
