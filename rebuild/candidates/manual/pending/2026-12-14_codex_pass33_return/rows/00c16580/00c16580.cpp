// Descriptive: private driver implementation from the existing sound system constructor and the LHA interface.
// Leaf: ??1CVtable012b2ab0@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CScriptHost.h"
#include "libpk/CVtable012b2ab0.h"

CVtable012b2ab0::~CVtable012b2ab0()
{
    if (m_pHelper) {
        m_pHelper->Post();
        m_pHelper = 0;
    }
}
