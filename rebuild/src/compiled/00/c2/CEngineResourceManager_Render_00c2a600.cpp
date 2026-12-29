// CResourceRegistry::ReleaseSound(CSoundResource* sound) -- take one reference off; the last one deletes the sound
// Leaf: ?ReleaseSound@CResourceRegistry@@QAEXPAUCSoundResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A600, 30 bytes.
// Name: descriptive (libpk has no PDB or RTTI); pair of AcquireSound 0x00C2A3D0. Caller: CAmbientEmitter::ReleaseSounds 0x00C44B80.
// Callees: ~CSoundResource 0x00C37930, operator delete 0x00BFE9BC. The registry itself is not used.
#define FABLE_RETAIL_CSOUNDRESOURCE_MEMBERS
#include "libpk/CResourceRegistry.h"

void CResourceRegistry::ReleaseSound(CSoundResource* sound)
{
    if (--sound->m_refCount == 0)
        delete sound;
}
