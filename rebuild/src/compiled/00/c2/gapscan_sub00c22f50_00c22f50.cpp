// PKCTRList<CStreamBuffer>::MorphToTree() -- the list passes the call on to its container implementation (+4, its slot 3)
// Forward to vtable slot 3 of the sub-object pointer at this+0x4, passing
// `this` as the argument. __fastcall this=ecx.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c22f50 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?MorphToTree@?$PKCTRList@UCStreamBuffer@@@@UAEXXZ
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 6. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CStreamBuffer>::MorphToTree();
