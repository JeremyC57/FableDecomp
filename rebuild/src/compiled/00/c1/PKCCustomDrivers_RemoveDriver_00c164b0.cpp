// PKCCustomDrivers::RemoveDriver(LHA::CDriver* driver) -- under the libpk lock: -1 for a null driver or one whose sample belongs to another script host;
//   else the host deletes the driver and destroys its sample; returns 0
// Leaf: ?RemoveDriver@PKCCustomDrivers@@UAEHPAVCDriver@LHA@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C164B0, 199 bytes, `ret 4`, /EHsc; vftable 0x012B2AB0 slot 1 (LHA::CCustomDrivers::RemoveDriver).
//   Was ?HandleDeath@CTCMapwhoHost_00c164b0@@... (propagated label, address-named classes).
// Name: PKCCustomDrivers is a best guess (no PDB / RTTI / SDK / string name; libpk PKC<Name> style; rebuild/oracles/descriptive_names.tsv);
//   the LHA::CCustomDrivers interface and the override signatures are PDB-backed. Was the placeholder CVtable012b2ab0 (pass 34 r02).
// Text: the Codex pass 33 respell unit (read as data), class respelt from the placeholder.
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_SCRIPT_HOST_PLAY_STRUCT_PASS33
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#include "libpk/CScriptHost.h"
#include "libpk/PKCCustomDrivers.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;

#include "libpk/CCustomDriver.h"

int PKCCustomDrivers::RemoveDriver(LHA::CDriver* driver)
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
