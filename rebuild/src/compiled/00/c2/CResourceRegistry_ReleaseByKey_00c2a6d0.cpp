// CResourceRegistry::ReleaseByKey(unsigned long key) -- look the key up in the embedded registry map and release the entry it finds
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A6D0, length 33 bytes (48 with padding). Catalog label
// "CTCGraphicAppearanceMultipleStaticMeshes::OnCreate" is propagated and wrong: this is third-party library code in the
// 0x00C0xxxx..0x00C3xxxx block (operator delete @ 0x00BFE9BC), reached only from 0x00C14A19 under a scoped lock.
// Callees: the embedded map's virtual FindByKey(const unsigned long& key) (slot 17, +0x44) and ReleaseEntry(CResourceWorld* entry)
// @ 0x00C2A5C0 (it destroys and deletes the entry, and its owner once the owner's count reaches zero).
// Layout: an embedded polymorphic map at +0x68 (a second one at +0x98 is used by the sibling @ 0x00C2A640).
// Leaf: ?ReleaseByKey@CResourceRegistry@@QAEXK@Z
// Shape: the key's address is the incoming stack slot itself (`lea edx,[esp+8]`): the argument is passed by pointer.
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_CRESOURCEREGISTRY_RELEASE_ENTRY
#include "libpk/CResourceRegistry.h"

void CResourceRegistry::ReleaseByKey(unsigned long handle)
{
    CResourceWorld* entry = m_byHandle.FindByKey(handle);
    if (entry)
        ReleaseEntry(entry);
}
