#include <cstdio>
#include "engine/CPersistContext_TransferableSubComponent.h"
// Behaviour test for 00455fa0: CPersistContext_TransferableSubComponent<T>::Transfer of the shared header on a model component, called through the interface
class CPersistContext { public: int calls; };
struct Component {
    int transferred;
    unsigned char Setup : 1;
    unsigned char Template : 1;
    unsigned char DefaultValsApplied : 1;
    unsigned char Rest : 5;
    void Transfer(CPersistContext& context) { ++transferred; ++context.calls; }
    bool AreDefaultValsApplied() const { return DefaultValsApplied; }
    void SetDefaultValsApplied(bool value) { DefaultValsApplied = value; }
};
int main()
{
    Component c; c.transferred = 0; c.Setup = 1; c.Template = 0; c.DefaultValsApplied = 0; c.Rest = 0;
    Component other = c;
    CPersistContext_TransferableSubComponent<Component> wrapper(c);
    CPersistContext_TransferableSubComponentGenericType& item = wrapper;
    int ok = 1;
    CPersistContext context; context.calls = 0;
    item.Transfer(context); item.Transfer(context);
    if (c.transferred != 2 || context.calls != 2 || other.transferred != 0) ok = 0;
    if (c.Setup != 1 || c.Template != 0 || c.DefaultValsApplied != 0) ok = 0;
    if (!ok) { std::printf("00455fa0_TEST FAIL\n"); return 1; }
    std::printf("00455fa0_TEST PASS\n");
    return 0;
}
