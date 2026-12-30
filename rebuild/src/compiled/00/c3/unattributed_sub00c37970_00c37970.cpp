// Leaf: ?Visit@CAmbientSourceUpdateVisitor@@UAEXPAVCAmbientSource@@@Z
// 0x00C37970. Slot 0 at 012b5284 is followed by the deleting destructor. Emitted by 00c37bf0 for the list at emitter +0x28. Dispatches to CAmbientSource::Update at 00c47300.
#define FABLE_RETAIL_CAMBIENTSOURCE_UPDATE_ONE
#include "libpk/CAmbientSource.h" // 00C47300 link spelling

struct CAmbientSourceUpdateVisitor {
    virtual void Visit(CAmbientSource* source);
};

void CAmbientSourceUpdateVisitor::Visit(CAmbientSource* source)
{
    source->Update();
}
