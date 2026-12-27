// CResourceRegistry::ReleaseOwnerEntries(void* owner) -- release every entry the owner list (+0x98) yields for the owner (ReleaseEntry each, until FindByKey comes back empty)
// Leaf: ?ReleaseOwnerEntries@CResourceRegistry@@QAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A640, length 80 bytes (73 + int3 padding), `ret 4`.
// Caller: the libpk owner's DeleteData @ 0x00C14A50 (call 0x00C14A5C, on the registry at +0x08 before the data object is
//   deleted). Callees: the owner list's virtual FindByKey (slot 17), ReleaseEntry @ 0x00C2A5C0 (it
//   deletes the entry and its owning map once that map is empty).
// Layout: the registry of the landed ReleaseByKey @ 0x00C2A6D0 (same TU): an embedded polymorphic keyed list at +0x68
//   (entries by key) and a second one at +0x98 (entries by owner), both searched through virtual slot 17 (+0x44,
//   FindByKey(const key&) -> entry or null). No PDB covers libpk: the names are descriptive (libpk/CResourceRegistry.h).
// Shape: the owner is converted to the list's key type (a `void* const&` parameter) in a temporary that lives in the dead argument slot and is
//   rebuilt for every FindByKey (`mov [esp+14h],ebx` before each call); the loop is a rotated while on the result with
//   the list pointer in esi and `this` in edi.
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY
#include "libpk/CResourceRegistry.h"

void CResourceRegistry::ReleaseOwnerEntries(void* owner)
{
    CResourceWorld* entry;
    while ((entry = m_byOwner.FindByKey((void*)(unsigned long)owner)) != 0)
        ReleaseEntry(entry);
}
