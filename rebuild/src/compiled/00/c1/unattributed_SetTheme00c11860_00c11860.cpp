// CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters&) -- under the module lock 0x0143BB14: keeps the new parameters at +0x82C, marks them as
//   changed and starts to fade the reverb out (CFader::FadeOut 0x00C25EA0); UpdateReverb 0x00C12040 hands them on once the tail is over
// Leaf: ?SetReverbParameters@CSoundEventManager@@UAE_NABVCReverbParameters@LHA@@@Z
// Flags: /EHsc
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11860 is slot 35 (+140) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `bool SetReverbParameters(const LHA::CReverbParameters&)` at vftable offset 140; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI).
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11860, oracle length 125 bytes.
// Shape: the parameters are 21 floats (84 bytes); their assignment is the intrinsic block copy (rep movsd).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_REVERB
#define FABLE_RETAIL_CFADER_FADEOUT
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;   // 0x0143BB14

bool CSoundEventManager::SetReverbParameters(const LHA::CReverbParameters& parameters)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    ReverbParameters = parameters;
    ReverbParametersChanged = true;
    m_fader.FadeOut();
    return true;
}
