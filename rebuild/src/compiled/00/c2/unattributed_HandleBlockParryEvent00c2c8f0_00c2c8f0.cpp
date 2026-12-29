// CSoundAtmos::DeleteChannel(LHA::CChannel*) -- under the library's lock, takes the channel out of both parts of the system and deletes it
// Leaf: ?DeleteChannel@CSoundAtmos@@QAEXPAVCChannel@LHA@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2C8F0, 127 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Not virtual. Callers: CSoundAtmosChannel::DeleteMe 0x00C38410, the destructor 0x00C2CC60 and PKCDeferredBank::DeleteBankChannels 0x00C14AD0; the channel is deleted through slot 3, ~CChannel in the LHA::CChannel type record.
// Naming (kit C_EVENT_LISTS_1, 2026-12-26): the self was ?HandleBlockParryEvent@CCombat_00c2c8f0@@QAEXPAUCEvent_00c2c8f0@@@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;        // 0x0143BB14
struct CEvent_00c2c8f0;                           // the channel, as the two rows below call it
struct CAgentA_00c2c8f0 { void Handle(CEvent_00c2c8f0* channel); };          // 0x00C2A840, a member of the map system
struct CAgentB_00c2c8f0 { void Handle(CEvent_00c2c8f0* channel); };          // 0x00C2BD40, a member of the instance registry

void CSoundAtmos::DeleteChannel(LHA::CChannel* channel)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    reinterpret_cast<CAgentA_00c2c8f0*>(m_pSystem->m_pResources)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel));
    reinterpret_cast<CAgentB_00c2c8f0*>(m_pSystem->m_pInstances)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel));
    delete channel;
}
