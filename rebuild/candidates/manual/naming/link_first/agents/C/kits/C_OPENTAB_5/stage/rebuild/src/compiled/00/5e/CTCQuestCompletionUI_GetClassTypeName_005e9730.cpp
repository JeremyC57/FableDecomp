// CTCQuestCompletionUI::GetClassTypeName() const -- the class name as a string
// Leaf: ?GetClassTypeName@CTCQuestCompletionUI@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9730, 25 bytes, `ret 4`, slot 22 of the class table 0x0125589C. StatGetClassTypeName stands expanded in it.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DRAW
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_ACTIVATEREAL
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_VSLOTS
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCQuestCompletionUI.h"

CCharString CTCQuestCompletionUI::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
