// Leaf: ?Visit@CAmbientSourceUpdateVisitor@@UAEXPAVCAmbientSource@@@Z
// 0x00C37970. Slot 0 at 012b5284 is followed by the deleting destructor. Emitted by 00c37bf0 for the list at emitter +0x28. Dispatches to CAmbientSource::Update at 00c47300.
#include "libpk/CEmitterVisitors.h"
class CAmbientSource { public: void Update(); };                 // 0x00C47300

void CAmbientSourceUpdateVisitor::Visit(CAmbientSource* source)
{
    source->Update();
}
