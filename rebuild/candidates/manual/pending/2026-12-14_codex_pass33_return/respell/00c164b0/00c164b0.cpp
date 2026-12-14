// Leaf: ?RemoveDriver@CVtable012b2ab0@@UAEHPAVCDriver@LHA@@@Z
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CScriptHost.h"
#include "libpk/CVtable012b2ab0.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

#include "libpk/CCustomDriver.h"

int CVtable012b2ab0::RemoveDriver(LHA::CDriver* driver)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    if (!driver)
        return -1;
    CDriver* actual = static_cast<CDriver*>(driver);
    CSample* sample = actual->m_pSample;
    if (sample->m_pHost != m_pHelper)
        return -1;
    m_pHelper->DeleteDriver(actual);
    m_pHelper->DestroyOwner(sample);
    return 0;
}
