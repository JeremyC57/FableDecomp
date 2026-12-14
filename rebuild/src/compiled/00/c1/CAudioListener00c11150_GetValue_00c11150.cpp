// Leaf: ?GetPlatform2DGain@CSoundEventManager@@UAEMXZ
// Name (naming follow-on g01, 2026-12-14; F-NFB20-2): 0x00C11150 is slot 8 (+32) of the libpk engine vtable 0x012B2748, the LHA::CEngine slot
//   that Ego_r.pdb (LF_CLASS 0x62CC0) and FableWin.pdb both declare as `float GetPlatform2DGain()` at vftable offset 32; the retail `ret N` agrees.
//   The class is the libpk descriptive owner (no PDB or RTTI). Only the row's own name changed: the local views below are the landed
//   ones, so every callee keeps its landed spelling, and the comments that follow describe them under the old stand-in name.
// Descriptive: class CSoundEventManager; the basis is in rebuild/oracles/descriptive_names.tsv.
// CAudioListener_00c11150::GetValue() -- take the audio library's global profile lock, read the float at +0x7c0 and return it once the lock is released
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C11150, length 48 bytes (vtable slot @ 0x012B2768 of a no-RTTI audio-library interface).
// Callees: PKCProtectionInstance::PKCProtectionInstance(void*) @ 0x00C0FFC0 / ~PKCProtectionInstance @ 0x00C0FFE0 (the 8-byte scoped lock: section + entry tick).
// Shape: a 12-byte frame -- the lock plus a float slot. The member is copied into the slot as a dword
// (`mov eax,[esi+7C0h] ; mov [esp+4],eax`) before the destructor and `fld`ed back after it: a float result
// has no callee-saved register to ride in across the call. The manifest label is propagated; the class is
// named by address (its neighbour 0x00C10D40 talks to the edit control at +0x7bc).
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_LHA_ENGINE
#include "libpk/CSoundEventManager.h"
#include "libpk/PKCProtectionInstance.h"
extern unsigned char g_AudioProfileSection_0143bb14[1];   // 0x0143BB14

float CSoundEventManager::GetPlatform2DGain()
{
    PKCProtectionInstance lock((PKCCriticalSection*)g_AudioProfileSection_0143bb14);
    return Platform2DGain;
}
