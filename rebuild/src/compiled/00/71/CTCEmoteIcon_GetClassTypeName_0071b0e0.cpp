// CTCEmoteIcon::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCEmoteIcon@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071B0E0, 25 bytes, `ret 4`, slot 22 of the class table 0x01265ABC. StatGetClassTypeName is expanded; callee: CCharString::CCharString 0x0099EBF0.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCEmoteIcon.h"

CCharString CTCEmoteIcon::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
