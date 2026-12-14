// Leaf: ?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CEAXLISTENER_PRIMARY_FX_SLOT
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#define FABLE_RETAIL_CEAXLISTENER_INLINE_CONTEXT_PASS33
#include "engine/CEAXListener.h"
#include <string.h>

int CEAXListener::SetEAX4ContextDistanceFactor(float value)
{
    if (value < 1.175494351e-38f || value > 3.402823466e+38f)
    {
        SetEAX4ErrorCode(-2);
        return -3;
    }
    if (value != m_Source.eax4Context.flDistanceFactor)
    {
        m_Source.eax4Context.flDistanceFactor = value;
        m_dwEAX3Changes |= 0x2000000;
    }
    return 0;
}

namespace {
// Fidelity: scaffolding, not retail. An explicit instantiation names the private member.
template <int (CEAXListener::*Member)(EAXCONTEXTPROPERTIES*)>
class CListenerMemberReference {
public:
    static int (CEAXListener::*Reference())(EAXCONTEXTPROPERTIES*) { return Member; }
};
template class CListenerMemberReference<&CEAXListener::SetEAX4ContextAll>;
}
