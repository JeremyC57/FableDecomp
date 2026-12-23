#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "engine/CGlobalDef.h"
#include "engine/NSpeechGainManager.h"
void* __fastcall CGlobalDef_ScalarDeletingDestructor(void* def, int, unsigned int flags)
{
    static_cast<CGlobalDef*>(def)->CGlobalDef::~CGlobalDef();
    if (flags & 1)
        operator delete(def);
    return def;
}
