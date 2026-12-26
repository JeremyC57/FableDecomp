// PKCDeferredBank::PKCDeferredBank(CSoundSystem* system, const LHA::CInitialiseAtmosOptions& options, int limit) -- the atmosphere system with its two registries
// Leaf: ??0PKCDeferredBank@@QAE@PAUCSoundSystem@@ABVCInitialiseAtmosOptions@LHA@@H@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14E40, 323 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Stores the table 0x012B29F8 (LHA::CAtmosSystem, slot for slot). Class: libpk/CSoundAtmos.h.
// Naming (kit R1_LIST_OWNERS, 2026-12-24): the self was ??0PKCDeferredBank@@QAE@PAVCThing@@PBUCDiceGameSetup@@J@Z.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"

namespace LHA { class CInitialiseAtmosOptions { public: CGameMap* GameMap; }; }    // only its first word is read here

PKCDeferredBank::PKCDeferredBank(CSoundSystem* system, const LHA::CInitialiseAtmosOptions& options, int limit)
    : m_pSoundSystem(system), m_pResources(0), m_pInstances(0), m_atmospheres(0), m_channels(0), m_limits(0, limit), m_sfxDampingDistance(0.0f), m_sfxDampingWeight(0.0f)
{
    m_pResources = new CResourceRegistry(this, options.GameMap);
    m_pInstances = new CInstanceRegistry(this);
}
