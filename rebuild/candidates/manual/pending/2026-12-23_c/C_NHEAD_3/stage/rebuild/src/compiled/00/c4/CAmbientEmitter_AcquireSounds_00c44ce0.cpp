// CAmbientEmitter::AcquireSounds() -- fill the emitter's sound list (+0x50) from its definition: for every endless driver of the definition's driver group, acquire the sound of that number from the resource registry and add it to the list
// Leaf: ?AcquireSounds@CAmbientEmitter@@QAEXXZ
// Flags: /Oa
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44CE0, 71 bytes (+ int3 padding), __fastcall `ret`.
// Library: libpk ambient sound (no PDB/RTTI): descriptive names. Only caller the emitter's constructor 0x00C44EB0 (at
//   0x00C44F59). The manifest's "World_RegisterResourceStrings" is propagated.
// Layout: the definition's driver group (+8) keeps the drivers with an endless loop in the array {data, capacity, count} at its +8.
// Callees: the registry's AcquireSound 0x00C2A3D0, the list's virtual Add (slot 9).
// Shape: needs /Oa, the number through the array's inline GetAt and the registry and the sound in named locals: then the number is loaded and pushed before
//   the World -> m_pCursor -> World loads end (`mov edx,[ebp] ; push eax ; mov eax,[edx] ; mov ecx,[eax]`). Count and data are read again in every pass.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CGRIDCURSOR_LIFETIME
#define FABLE_RETAIL_CRESOURCEWORLD_LIFETIME
#define FABLE_RETAIL_AMBIENT_EMITTER_LIFETIME
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CResourceRegistry.h"
#define FABLE_RETAIL_CPTRARRAY_GETAT
#include "libpk/CDriverGroup.h"

void CAmbientEmitter::AcquireSounds()
{
    CPtrArray<CBlendEntry*>& drivers = Definition->Drivers->m_loopingDrivers;       // CDriver* in truth (libpk/CDriverGroup.h); a sound is known by the word of its driver
    for (unsigned long i = 0; i < drivers.m_count; ++i) {
        CResourceRegistry* registry = World->m_pCursor->World;
        CSoundResource* sound = registry->AcquireSound(reinterpret_cast<unsigned int>(drivers.GetAt(i)));
        Sounds.Add(sound);
    }
}
