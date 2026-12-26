// CResourceRegistry::HasEntry(unsigned long) -- true when the list by handle holds an entry with this handle
// Leaf: ?HasEntry@CResourceRegistry@@QAE_NK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2A320, 23 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Only caller: PKCDeferredBank::IsMapHandleActive 0x00C14970, which returns a bool. The list is asked through its slot 17.
// Shape: the conversion of the pointer to bool is `neg eax ; sbb eax,eax ; neg eax`.
#include "libpk/CSoundAtmos.h"
#include "libpk/CResourceRegistry.h"

bool CResourceRegistry::HasEntry(unsigned long handle)
{
    return m_byHandle.FindByKey(handle) != 0;
}
