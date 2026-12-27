// CTCHeroExperience::GetClassTypeName() const -- the name "CTCHeroExperience"
// Leaf: ?GetClassTypeName@CTCHeroExperience@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006DB520, 25 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Slot 22 of the class table 0x0125F6C4. Calls: CCharString(const char*, long) 0x0099EBF0; StatGetClassTypeName is expanded.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_CLASSTYPENAME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"

CCharString CTCHeroExperience::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
