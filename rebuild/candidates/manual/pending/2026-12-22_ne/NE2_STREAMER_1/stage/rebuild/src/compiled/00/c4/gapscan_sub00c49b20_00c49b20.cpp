// PKCStaticQueue<CCodaFrame*>::IsFull() -- slot 3: has the count reached the capacity?
// Leaf: ?IsFull@?$PKCStaticQueue@PAVCCodaFrame@@@@UAEJXZ
// Class: PKCStaticQueue<CCodaFrame*> of libpk/PKCStaticQueue.h, table 0x012B80C8; descriptive (no PDB covers libpk).
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

template<class T> long PKCStaticQueue<T>::IsFull() { return m_used >= m_capacity; }

template long PKCStaticQueue<CCodaFrame*>::IsFull();
