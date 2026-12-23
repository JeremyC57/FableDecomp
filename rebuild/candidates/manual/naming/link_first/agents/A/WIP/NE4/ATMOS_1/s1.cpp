#define FABLE_RETAIL_SCRIPT_HOST_DRIVER_GROUPS
#define FABLE_RETAIL_CSEGMENTFILE_DEFERRED_BANK_PASS23
#include "libpk/CSoundAtmos.h"
#include "libpk/PKCProtectionInstance.h"
#include "engine/LHA_CEventPlayOptions.h"
#include "libpk/CScriptHost.h"
extern PKCCriticalSection g_lock_0143bb14;        // 0x0143BB14
void* __cdecl operator new(unsigned int size);
void __fastcall SetMaskBit16(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);
void __fastcall SetMaskBit8(unsigned long index, bool set, unsigned short* pMask, unsigned short* pTouched);
void CFlagOverride::SetGainFaderSend(unsigned int fader, bool on)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    SetMaskBit16(fader, on, &m_gainValue, &m_gainMask);
}
void CFlagOverride::SetPitchFaderSend(unsigned int fader, bool on)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    SetMaskBit8(fader, on, &m_pitchValue, &m_pitchMask);
}
CFlagOverride::CFlagOverride()
    : m_pitchMask(0), m_pitchValue(0), m_gainMask(0), m_gainValue(0)
{
}
LHA::CMixerConfiguration* CSoundAtmos::GetMixerConfiguration() { return &m_mixer; }
void CSoundAtmos::DeleteMe()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_pSystem->DeleteAtmos(this);
}
struct CDispatcherA_00c2c7e0 { void Register(struct CEvent_00c2c7e0* event); };   // 0x00C2A7F0
struct CDispatcherB_00c2c7e0 { void Register(struct CEvent_00c2c7e0* event); };   // 0x00C2BCF0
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
struct CAgentA_00c2c8f0 { void Handle(struct CEvent_00c2c8f0* event); };   // 0x00C2A840
struct CAgentB_00c2c8f0 { void Handle(struct CEvent_00c2c8f0* event); };   // 0x00C2BD40
void CSoundAtmos::DeleteChannel(LHA::CChannel* channel)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    reinterpret_cast<CAgentA_00c2c8f0*>(m_pSystem->m_pResources)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel));
    reinterpret_cast<CAgentB_00c2c8f0*>(m_pSystem->m_pInstances)->Handle(reinterpret_cast<CEvent_00c2c8f0*>(channel));
    delete channel;
}
unsigned int CSoundAtmos::GetChannelCount()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_channels.GetCount();
}
LHA::CChannel* CSoundAtmos::GetChannel(unsigned int index)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return m_channels.GetItemByIndex(index);
}
struct CMapS { int AddProperty(CSoundAtmos* atmos, unsigned int id, float e, float a, float b, float c, float d); };
int CSoundAtmos::AddToMapSystem(unsigned int id, float a, float b, float c, float d, float e)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    return reinterpret_cast<CMapS*>(m_pSystem->m_pResources)->AddProperty(this, id, e, a, b, c, d);
}
CSoundAtmos::CSoundAtmos(PKCDeferredBank* system)
    : m_pSystem(system)
{
    m_pSystem->m_atmospheres.Add(this);
}
CSoundAtmos::~CSoundAtmos()
{
    CSoundAtmosChannel* channel;
    while ((channel = m_channels.GetFirst()) != 0)
        DeleteChannel(channel);
    m_pSystem->m_atmospheres.Remove(this);
}
void CSoundAtmosChannelList::TransferAllFrom(PKCTRList<CSoundAtmosChannel>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (CSoundAtmosChannel* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}
CSoundAtmosChannel::CSoundAtmosChannel(CSoundAtmos* atmos, CDriverGroup* group, float gain)
    : m_pAtmos(atmos), m_pGroup(group)
{
    m_gain.SetImmediate(gain);
    m_pAtmos->m_channels.Add(this);
    m_pAtmos->m_pSystem->m_channels.Add(this);
}
void* CSoundAtmosChannel::GetMixerConfiguration() { return &m_mixer; }
void CSoundAtmosChannel::DeleteMe()
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_pAtmos->DeleteChannel(this);
}
CSoundAtmosChannel::~CSoundAtmosChannel()
{
    m_pAtmos->m_pSystem->m_channels.Remove(this);
    m_pAtmos->m_channels.Remove(this);
}
void CSoundAtmosChannel::SetGain(float gain, float time)
{
    PKCProtectionInstance lock(&g_lock_0143bb14);
    m_gain.SetTarget(gain, 0.0f, time);
}
void Emit() { new CSoundAtmosChannelList; }
