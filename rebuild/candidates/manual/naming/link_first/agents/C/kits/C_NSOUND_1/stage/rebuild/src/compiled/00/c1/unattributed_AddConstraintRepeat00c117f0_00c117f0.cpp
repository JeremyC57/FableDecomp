// CSoundEventManager::SetReverbFadeDownTimeMS(float) -- under the module lock 0x0143BB14, hands the time to the reverb fader at +0x7D8 (CFader::SetFadeOutTime 0x00C25E50)
// Leaf: ?SetReverbFadeDownTimeMS@CSoundEventManager@@UAEXM@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C117F0 is slot 34 (+136) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetReverbFadeDownTimeMS(float)` at vftable offset 136; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI).
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C117F0, oracle length 100 bytes.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;   // 0x0143BB14

void CSoundEventManager::SetReverbFadeDownTimeMS(float timeMS)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    m_fader.SetFadeOutTime(timeMS);
}
