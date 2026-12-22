// Leaf: ?GetBet@CTCBetting@@QAE?AVCWideString@@XZ
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CBETTINGDEF
#define FABLE_RETAIL_CTCBETTING
#define FABLE_RETAIL_CTCBETTING_GETBET
#define FABLE_RETAIL_CTCAISCRATCHPAD_BETTING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CBettingDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CTCBetting.h"
#include "engine/GFIntToWideString.h"

CWideString CTCBetting::GetBet()
{
    CDefPointer<const CBettingDef> def;
    if (CTCAIScratchpad::BettingActive && GetParentThing().PeekBaseDef().GetSubDef(&def))
        return GetText(def->Bet) + GFIntToWideString(CTCAIScratchpad::BettingAmount);
    return CWideString(L"");
}
