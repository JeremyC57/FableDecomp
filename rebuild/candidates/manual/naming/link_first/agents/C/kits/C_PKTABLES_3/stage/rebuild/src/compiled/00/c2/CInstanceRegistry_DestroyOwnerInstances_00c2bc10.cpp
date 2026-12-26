// CInstanceRegistry::DestroyOwnerInstances(void* owner) -- destroy every instance the owner list (+0x04) yields for the owner (DestroyInstance each, until FindByKey comes back empty)
// Leaf: ?DestroyOwnerInstances@CInstanceRegistry@@QAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2BC10, length 80 bytes (67 + int3 padding), `ret 4`.
// Caller: the libpk owner's DeleteData @ 0x00C14A50 (call 0x00C14A65, on the registry at +0x0C right after the resource
//   registry's ReleaseOwnerEntries @ 0x00C2A640, this chunk). Callees: the owner list's virtual FindByKey (slot 17, +0x44),
//   DestroyInstance @ 0x00C2BAF0 (the destructor 0x00C37DA0, then `operator delete`).
// Identity: the instance registry of the landed CreateInstance @ 0x00C2BB10 ("CTCMapwho_00c2bb10": its +0x34 list is keyed by
//   {owner, qualifier}); this +0x04 list (CEmitterSourceIndex, table 0x012B45E8) is keyed by the source alone. No PDB covers libpk: the names are descriptive (the
//   catalog's `CTCMapwho_DeleteAllInstances` is propagated; CTCMapwho is a game class).
// Shape: the twin of 0x00C2A640 -- the owner converted to the list's key type in a temporary rebuilt in the dead argument
//   slot for every FindByKey (`mov [esp+14h],ebx`), a rotated while with the list pointer in esi and `this` in edi.
#include "libpk/CResourceRegistry.h"

void CInstanceRegistry::DestroyOwnerInstances(void* owner)
{
    CSoundEmitter* emitter;
    while ((emitter = m_bySource.FindByKey(static_cast<CEmitterSource*>(owner))) != 0)
        DestroyInstance(emitter);
}
