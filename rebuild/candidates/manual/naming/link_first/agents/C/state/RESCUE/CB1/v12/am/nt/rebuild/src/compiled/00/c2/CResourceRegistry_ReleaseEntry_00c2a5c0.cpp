// CResourceRegistry::ReleaseEntry(CResourceEntry* entry) -- destroys an entry, then destroys its owning resource map when the map's entry list reports itself empty
// Leaf: ?ReleaseEntry@CResourceRegistry@@QAEXPAUCResourceWorld@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A5C0, length 58 bytes. `this` is never read (`ret 4`).
// Naming (sweep1, 2026-10-25): was landed as CTCParticleAttacher::HandleMessage (a propagated manifest label);
//   descriptive (no PDB covers libpk). FINDINGS chunk 436: both callers are CResourceRegistry members -- the landed
//   CResourceRegistry::ReleaseOwnerEntries 0x00C2A640 (0x00C2A66A: ReleaseEntry on every entry its owner list yields)
//   and 0x00C2A6E8 -- beside SetEntryValue 0x00C2A300 / HasEntry 0x00C2A320.
// Callees: the entry's destructor @ 0x00C36590 and the owner's destructor @ 0x00C37130 (labels "Fastcall_ResourceMapClear" /
// "Fastcall_ResourceMapDestructor"), operator delete @ 0x00BFE9BC (twice), the owner's embedded interface at +0x10, virtual
// slot 15 (+0x3c, long).
// Shape: the owner (the entry's first word) is read into edi before the entry dies; each `delete` is written out as the
// destructor call plus operator delete (no null test, `add esp,4` after each).
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY
#include "libpk/CResourceRegistry.h"
void __cdecl operator delete(void* block) throw();       // MSVCR71 import thunk 0x00BFE9BC

void CResourceRegistry::ReleaseEntry(CResourceWorld* entry)
{
    CGridCursor* owner = entry->m_pCursor;
    entry->~CResourceWorld();
    operator delete(entry);
    if (owner->Items.GetCount() == 0) {
        owner->~CGridCursor();
        operator delete(owner);
    }
}
