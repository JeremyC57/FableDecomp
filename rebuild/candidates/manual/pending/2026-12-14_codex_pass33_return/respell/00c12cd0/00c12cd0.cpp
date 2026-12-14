// Flags: /O2 /Oy /W3 /EHsc
// CSoundEventManager::StartEvent(CDriver* driver, long flags, const CPKVoiceParams* voice, long* eventId) -- EH-framed: under a scoped lock over the library lock @ 0x0143BB14, starts the driver's own sample (+4) with the driver's play parameters (+8) through the six-argument StartEvent @ 0x00C12940; the event survives the lock's destructor in esi
// Leaf: ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@PAUCDriver@@JPBUCPKVoiceParams@@PAJ@Z
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C12CD0, oracle length 123 bytes. Built under /EHsc.
// Vendor naming V2 (plan phase 1, one address, one name; libpk has no PDB: descriptive): the callee 0x00C12940 is
//   ?StartEvent@CSoundEventManager@@QAEPAUCSoundEvent@@PAUCSample@@PBUCSoundPlayParameters@@JPAUCDriver@@PBUCPKVoiceParams@@PAJ@Z (was
//   ?Lookup@CTCHeroExperience_00c12cd0@@..., a propagated engine label); this row is its driver overload in the same
//   CSoundEventManager method range 0x00C10C90..0x00C13470 (vtable 0x012B2748): it forwards the driver's sample (+4), the
//   address of the driver's CSoundPlayParameters (+8, 0x14 bytes), the flags, the driver, the voice and the id out-pointer
//   (was ?FindReward@CTCHeroExperience_00c12cd0@@QAEPAUCRewardEntry_00c12cd0@@PAUCRewardKey_00c12cd0@@PAX11@Z).
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14


#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_C3DVECTOR
#include "libpk/CCustomDriver.h"

#include "libpk/CSoundEventManager.h"

CSoundEvent* CSoundEventManager::StartEvent(CDriver* driver, long flags, const CPKVoiceParams* voice, long* eventId)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return StartEvent(driver->m_pSample, &driver->Params, flags, driver, voice, eventId);
}
