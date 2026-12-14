// Leaf: ??0CVtable012b2ab0@@QAE@PAX@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CScriptHost.h"
#include "libpk/CVtable012b2ab0.h"

CVtable012b2ab0::CVtable012b2ab0(void* source) : m_pSource(source), m_pHelper(0)
{
    m_pHelper = new CScriptHost(m_pSource);
}
