// CDriver::GetApproxDurationInSecs() -- under the library lock: the length of the sample in seconds
// Leaf: ?GetApproxDurationInSecs@CDriver@@UAEMXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1E500, 101 bytes.
// Identity: slot 4 of the class table 0x012B33F0. The class implements LHA::CDriver: its table has the five slots of the interface (class records of FableWin.pdb and Ego_r.pdb),
//   in the same order, and the custom driver interface hands the object out as LHA::CDriver*. The name of the function is the interface's; the class name is descriptive.
// Naming (kit C_DRIVERTAB_1, 2026-12-26): the self was ?GetValue@CReactionFrequency_00c1e500@@QAEMXZ.
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CCustomDriver.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14

float CDriver::GetApproxDurationInSecs()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    return m_pSample->m_format.GetApproxDurationInSecs();
}
