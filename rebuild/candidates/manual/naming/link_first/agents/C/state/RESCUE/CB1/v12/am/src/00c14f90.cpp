// PKCDeferredBank::~PKCDeferredBank() -- deletes the atmospheres and both registries
// Leaf: ??1PKCDeferredBank@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14F90, 248 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Table 0x012B29F8. Class: libpk/CSoundAtmos.h.
#define FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_INLINE
void __cdecl operator delete(void* block) throw();                      // MSVCR71 import thunk 0x00BFE9BC
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"

PKCDeferredBank::~PKCDeferredBank()
{
    CSoundAtmos* atmos;
    while ((atmos = m_atmospheres.GetFirst()) != 0)
        DeleteAtmos(atmos);
    delete m_pInstances;
    m_pInstances = 0;
    delete m_pResources;
    m_pResources = 0;
}
