// Leaf: ?GetOutputConfig@CSoundEventManager@@UAE?AW4EOutputConfigs@CEngine@LHA@@XZ
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C10DB0 is slot 10 (+40) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `LHA::CEngine::EOutputConfigs GetOutputConfig()` at vftable offset 40; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CUnprovenPKInterface_012B2748::IsRunning() -- 1 while the library world at +0x7BC is not paused, else 0
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C10DB0, 19 bytes, thiscall: `xor ecx,ecx ; test dl,dl ; sete cl ; mov eax,ecx`
//   (an int result of `!Paused`, widened through a full register).
// Identity (descriptive): slot 10 of vtable 0x012B2748 (slot 7 is the landed SetMember7C0 0x00C11120, slot 8 its getter
//   0x00C11150). The object at +0x7BC is the steering-library world whose bool Paused sits at +0x18 (landed
//   CWorld::SetAsPaused 0x00C1C620). libpk has no RTTI and no PDB.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
class CLibWorld_00c1c620 {                      // the steering library's world (landed as CWorld 0x00C1C620; not the game's CWorld)
public:
    unsigned char _pad[0x18];
    bool          Paused;                       // +0x18
};

// E_OUTPUT_CONFIG_SPEAKERS (1) unless the +0x18 flag of the resources is set, then E_OUTPUT_CONFIG_HEADPHONES (0).
LHA::CEngine::EOutputConfigs CSoundEventManager::GetOutputConfig()
{
    return (LHA::CEngine::EOutputConfigs)!reinterpret_cast<CLibWorld_00c1c620*>(Resources)->Paused;
}
