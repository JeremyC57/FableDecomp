// Leaf: ??0CKeyRedefiner@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // ~_List_base 0x00558AA0 is a row of its own
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
#include "engine/NUISystem_CKeyRedefiner.h"
namespace NUISystem {
CKeyRedefiner::~CKeyRedefiner()
{
    if (g_pSelectedKeyRedefiner == this)
        g_pSelectedKeyRedefiner = 0;
}

CKeyRedefiner::CKeyRedefiner(long def)
    : CClickable(def)
    , PActionText(0)
    , PKeyText(0)
    , SubType(static_cast<EGameActionSubType>(0))
{
}
}
