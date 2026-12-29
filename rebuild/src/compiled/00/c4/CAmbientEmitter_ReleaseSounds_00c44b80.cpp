// CAmbientEmitter::ReleaseSounds() -- empty the emitter's sound list (+0x50): take the first sound, remove it from the list and hand it back to the resource registry (one reference dropped, deleted at zero), until the list is empty
// Leaf: ?ReleaseSounds@CAmbientEmitter@@QAEXXZ
// Flags: /Oa
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44B80, 59 bytes (+ int3 padding), __fastcall `ret`.
// Library: libpk ambient sound (no PDB/RTTI): descriptive names (the TU prints "Ambient cube:-" / "   Apex ("). Only
//   caller the emitter's destructor 0x00C44F80 (deleted by the API at 0x00C362AF; built by `new` 0x8C bytes at
//   0x00C361BE, ctor 0x00C44EB0). The manifest's "CWorldPartition_RenderComponents" is propagated.
// Callees: the list's virtual GetHead (slot 11) / Remove (slot 8) -- VC7.1 dispatches through the member's vtable --
//   and the registry's ReleaseSound 0x00C2A600 (registry = World +0 -> m_pCursor +0 -> World).
// Shape: matches with or without /Oa; /Oa is the TU's flag (its sibling 0x00C44BD0 needs it).
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CResourceRegistry.h"

void CAmbientEmitter::ReleaseSounds()
{
    CSoundResource* sound;
    while ((sound = Sounds.GetFirst()) != 0) {
        Sounds.Remove(sound);
        World->m_pCursor->World->ReleaseSound(sound);
    }
}
