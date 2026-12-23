#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_LIBPK_CONTAINER_ABSTRACT
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_PKCTRARRAY_CTOR
#include "libpk/PKCTRMorphable.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/PKCTRArray.h"
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#include "engine/CString.h"

PKCTRMorphable::PKCTRMorphable(long mode)
    : Implementation(0)
{
    Implementation = mode ? (PKCContainer_00c17b70*)new PKCTRRedblackTree(0) : (PKCContainer_00c17b70*)new PKCTRArray(0);
    if (Implementation == 0) {
        {
            CString line;
            line << ".\\PKCTRMorphable.cpp" << "(" << 12L << ") : " << "Error: EMEM" << "\n";
            if (g_pfnAssertHook)
                g_pfnAssertHook(line.m_pchData);
        }
        CDebugBreak();
    }
}
