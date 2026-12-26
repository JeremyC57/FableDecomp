#include <cstdio>
#include "engine/CPersistContext_TransferableSubComponent.h"
// Behaviour test for 00455fb4: CPersistContext_TransferableSubComponent<T>::SetDefaulValsApplied of the shared header on a model component, called through the interface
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
    item.SetDefaulValsApplied(true);
    if (c.DefaultValsApplied != 1 || c.Setup != 1 || c.Template != 0 || c.Rest != 0) ok = 0;
    item.SetDefaulValsApplied(false);
    if (c.DefaultValsApplied != 0 || c.Setup != 1 || c.Template != 0 || c.Rest != 0) ok = 0;
    if (c.transferred != 0 || other.DefaultValsApplied != 0) ok = 0;
    if (!ok) { std::printf("00455fb4_TEST FAIL\n"); return 1; }
    std::printf("00455fb4_TEST PASS\n");
    return 0;
}
