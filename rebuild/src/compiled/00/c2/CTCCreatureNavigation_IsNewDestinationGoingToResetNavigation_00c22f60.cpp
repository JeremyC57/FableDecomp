// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c22f60 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Find@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEPAVCUnprovenListItem_012b3a38@@PBV2@@Z
// Flags: /O2 /Oy /W3
// Descriptive: libpk list slot 7. The item spelling follows the landed GetFirst and GetCount forwarders.
#include "libpk/PKCTRList.h"

class CUnprovenListItem_012b3a38;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CUnprovenListItem_012b3a38* PKCTRList<CUnprovenListItem_012b3a38>::Find(const CUnprovenListItem_012b3a38* item);
