// CCodaEAX::SetEAX4Source applies a source property and forwards committed changes.
// Leaf: ?SetEAX4Source@CCodaEAX@@AAEHIPAXIPAUEAXSOURCE_tag@@@Z
#define FABLE_RETAIL_CODA_EAX_SET_BUFFER_INLINES_PASS30
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"

// Emit the private inline member exactly as in its callers.
namespace {
typedef int (CCodaEAX::*SourceMethod)(unsigned int, void*, unsigned int, EAXSOURCE_tag*);
template<SourceMethod Method> class SourceReference {
public:
    static SourceMethod Reference() { return Method; }
};
template class SourceReference<&CCodaEAX::SetEAX4Source>;
}
