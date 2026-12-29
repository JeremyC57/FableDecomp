// Leaf: ?SetInterruptBehaviourIncorporatesPriority@CSoundEventManager@@UAEX_N@Z
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11200 is slot 6 (+24) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `void SetInterruptBehaviourIncorporatesPriority(bool)` at vftable offset 24; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CUnprovenPKInterface_012B2748::SetMember884(unsigned char) -- store the argument into the word at +0x884 under the audio library's profile lock
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C11200, 46 bytes, thiscall, `ret 4`.
// Identity (descriptive): slot 6 of vtable 0x012B2748 (at 0x012B2760); a byte store (the landed slot-2 neighbour 0x00C10A90 stores the byte at +0x885). libpk has no RTTI and no PDB: the class is named by its vtable and the member by
//   its offset.
// Callees: PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection*) 0x00C0FFC0 / ~PKCProtectionInstance 0x00C0FFE0
//   over the module section 0x0143BB14.
// Shape (family K059, representative 0x00C10B00): the landed CAtmosOwner_00c14820 lock-guarded setter with the member on
//   `this`: the 8-byte guard on the frame, the argument loaded after the guard, one store, the guard destroyed.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundSystemLock;               // 0x0143BB14
void CSoundEventManager::SetInterruptBehaviourIncorporatesPriority(bool incorporatesPriority)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    InterruptBehaviourIncorporatesPriority = incorporatesPriority;
}
