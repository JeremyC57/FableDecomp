// CSoundAtmos::NewChannel(LHA::CBank&, unsigned int, float) -- makes a channel that plays a group of a bank and lets both parts of the system know; 0 when the bank has no such group
// Leaf: ?NewChannel@CSoundAtmos@@UAEPAVCChannel@LHA@@AAVCBank@3@IM@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C7E0, 259 bytes.
// Identity: slot 1 of LHA::CAtmos (type records of FableWin.pdb and Ego_r.pdb), here table 0x012B46FC; the class name CSoundAtmos is descriptive.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?CreateParryBlockEvent@CCombatEventSource_00c2c7e0@@QAEPAUCEvent_00c2c7e0@@PAUCTarget_00c2c7e0@@PAX1@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14
void* __cdecl operator new(unsigned int size);
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#include "libpk/CScriptHost.h"                    // the bank's class (it implements LHA::CBank): FindGroup 0x00C0E950
struct CEvent_00c2c7e0;                           // the channel, as the two rows below call it
struct CDispatcherA_00c2c7e0 { void Register(CEvent_00c2c7e0* channel); };   // 0x00C2A7F0, a member of the map system
struct CDispatcherB_00c2c7e0 { void Register(CEvent_00c2c7e0* channel); };   // 0x00C2BCF0, a member of the instance registry

LHA::CChannel* CSoundAtmos::NewChannel(LHA::CBank& bank, unsigned int number, float gain)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    CScriptHost* host = reinterpret_cast<CScriptHost*>(&bank);
    if (!host)
        return 0;
    CDriverGroup* group = host->FindGroup(number);
    if (!group)
        return 0;
    CSoundAtmosChannel* channel = new CSoundAtmosChannel(this, group, gain);
    reinterpret_cast<CDispatcherA_00c2c7e0*>(m_pSystem->m_pResources)->Register(reinterpret_cast<CEvent_00c2c7e0*>(channel));
    reinterpret_cast<CDispatcherB_00c2c7e0*>(m_pSystem->m_pInstances)->Register(reinterpret_cast<CEvent_00c2c7e0*>(channel));
    return channel;
}
