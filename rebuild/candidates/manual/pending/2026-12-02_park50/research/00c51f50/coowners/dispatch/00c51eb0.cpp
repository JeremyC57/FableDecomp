#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

int CCodaEAX::SetEAX4FXSlot(unsigned int slot, unsigned int property, void* data, unsigned int size, EAXSOURCE_tag* source)
{
    _CHANGES* changes = 0;
    int result = m_pEAXListener->EAX4FXSlot(slot, property, data, size, &changes);
    ProcessChanges(changes, source);
    return result;
}
