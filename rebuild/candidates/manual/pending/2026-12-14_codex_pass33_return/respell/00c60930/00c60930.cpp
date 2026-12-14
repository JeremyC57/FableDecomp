// Leaf: ??1CEAXListener@@UAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CEAXListener.h"

inline CCodaObjectBase::~CCodaObjectBase() {}

CEAXListener::~CEAXListener()
{
    DeleteChangesList();
    CEAXBufferList* node = m_lpBufferList;
    while (m_lpBufferList)
    {
        m_lpBufferList = node->lpNext;
        delete node;
        node = m_lpBufferList;
    }
}
