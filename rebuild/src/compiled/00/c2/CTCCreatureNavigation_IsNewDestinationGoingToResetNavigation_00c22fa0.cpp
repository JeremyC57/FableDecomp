// Forward to vtable slot 5 of the sub-object pointer at this+0x4, passing
// `this` and the stack argument. __fastcall this=ecx (ret 4).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c22fa0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Add@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEXPAVCUnprovenListItem_012b3a38@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 9. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3a38;

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CUnprovenListItem_012b3a38>::Add(CUnprovenListItem_012b3a38* item);
