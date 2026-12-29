// CResourceRegistry::AcquireSound(unsigned int number) -- the sound with this number, made when the list has none; either way one reference more
// Leaf: ?AcquireSound@CResourceRegistry@@QAEPAUCSoundResource@@I@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A3D0, length 113 bytes, __fastcall, `ret 4`.
// Name: descriptive (libpk has no PDB or RTTI); pair of ReleaseSound 0x00C2A600. The catalog's `CWStringParser_FindOrCreate` is propagated.
// Caller: CAmbientEmitter::AcquireSounds 0x00C44CE0 (at 0x00C44D0D).
// Callees: FindByKey of the list of the sounds (+0x38, slot 17, +0x44), operator new (MSVCR71, thunk 0x00BFEA1A), CSoundResource(registry, number) 0x00C37770.
// Shape: built under /EHsc, the `new` expression's state 0 frees the block if the constructor throws. The number is converted to the list's key type, unsigned long, in
//   a temporary that lives in the dead argument slot (`mov [esp+20h],edi`), so the parameter is not an unsigned long itself.
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CResourceRegistry.h"

CSoundResource* CResourceRegistry::AcquireSound(unsigned int number)
{
    CSoundResource* sound = m_sounds.FindByKey(number);
    if (!sound)
        sound = new CSoundResource(this, number);
    ++sound->m_refCount;
    return sound;
}
