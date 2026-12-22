// PKCStaticQueue<CCodaFrame*>::OldestIndex() -- the write index minus the count, wrapped by the capacity.
// Leaf: ?OldestIndex@?$PKCStaticQueue@PAVCCodaFrame@@@@QAEHXZ
// Class: PKCStaticQueue<CCodaFrame*> of libpk/PKCStaticQueue.h, table 0x012B80C8; descriptive (no PDB covers libpk).
// Called by Pop 0x00C49F10. Was CAIStateGroup_HoverHornetQueen::GetNextCirclePoint_g, a propagated label.
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

template<class T> int PKCStaticQueue<T>::OldestIndex()
{
    int index = (int)(m_writeIndex - m_used);
    if (index < 0)
        index += m_capacity;
    return index;
}

template int PKCStaticQueue<CCodaFrame*>::OldestIndex();
