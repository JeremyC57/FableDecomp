// PKCStaticQueue<CCodaFrame*>::GetCount() -- slot 2: the number of queued items.
// Leaf: ?GetCount@?$PKCStaticQueue@PAVCCodaFrame@@@@UAEKXZ
// Class: PKCStaticQueue<CCodaFrame*> of libpk/PKCStaticQueue.h, table 0x012B80C8; descriptive (no PDB covers libpk).
#define FABLE_RETAIL_CCODAFRAMESTREAMER_PASS23
#include "libpk/CCodaFrameStreamer.h"

template<class T> unsigned long PKCStaticQueue<T>::GetCount() { return m_used; }

template unsigned long PKCStaticQueue<CCodaFrame*>::GetCount();
