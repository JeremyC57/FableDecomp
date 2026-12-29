// CSoundEventManager::MarkPitchChanged() -- under the scoped lock over the global @ 0x0143BB14, set bit 0 (pitch changed) of the flag word at +0x7C8, which Update 0x00C12880 passes to every playing event
// Leaf: ?MarkPitchChanged@CSoundEventManager@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C111C0, 49 bytes.
// Name: descriptive (libpk has no PDB). The object is the owner's member at +0x38, the event manager (libpk/CSoundSystemOwner.h). Bit 0 (mask 1) means a changed pitch: Update 0x00C12880 passes
//   the word to CSoundEvent::Update 0x00C21A50, where 0x00C21AAF tests it and sends the pitch (0x00C34410) to the player; the callers are 0x00C0AB60 SetPitchSendFader.
// Naming (kit C_PKTABLES_7, 2026-12-26): the self was ?SetFlagBit0@CLockedFlagOwner_00c111c0@@QAEXXZ.
// Callees: the 8-byte scoped lock's constructor @ 0x00C0FFC0 and destructor @ 0x00C0FFE0.
// Shape: `sub esp,8` holds the lock; the flag update is a load / `or eax,1` / store split around the destructor's `lea ecx`: a one-bit BITFIELD assignment. A plain `flags |= 1`
//   gives the read-modify-write `or dword ptr [esi+7C8h],1` of 0x00C10DD0. No EH frame: nothing between the lock's construction and destruction can throw.
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_CHANGE_BITS
#include "libpk/CSoundSystemOwner.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CSoundEventManager::MarkPitchChanged()
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    PitchChanged = 1;
}
