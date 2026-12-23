// std::pair<const std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> >::~pair() -- the implicit destructor of the
// Leaf: ??1?$pair@$$CBU?$pair@VCCharString@@V1@@std@@V?$CInitialisedValue@K$0A@@?A0x89c16ccf@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0098C8A0; unreferenced in retail (no call, no data).
// value of CShaderStats::PixelShaderChanges / VertexShaderChanges (landed 0x0098DD10 has the types); 0x0098CEC0 is its _Destroy.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace {
template <class T, int Initial> class CInitialisedValue {
public:
    T Value;
};
}
typedef std::pair<const std::pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > Value;
namespace {
// Fidelity: scaffolding, not retail: emits the implicit destructor.
void DestroyLocalInput(const Value& other) { Value input(other); }
}
