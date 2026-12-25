// PKCTRList<CStreamBuffer>::MorphToArray() -- the list passes the call on to its container implementation (+4, its slot 2)
// Forward to vtable slot 2 of the sub-object pointer at this+0x4, passing
// `this` as the argument. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c22f40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MorphToArray@?$PKCTRList@UCStreamBuffer@@@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 5. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CStreamBuffer>::MorphToArray();
