// Leaf: ?Visit@CEmitterAddCellVisitor@@UAEXPAVCAmbientEmitter@@@Z
// 0x00C36250. Slot 0 at 012b50e4 is followed by the deleting destructor. Sends the index at +4 to 00c44b50, which checks capacity and appends to the cell array at emitter +0x80 through 00c61be0.
#include "libpk/CAmbientEmitterVisitors.h"
class CAmbientEmitter { public: void AddCell(unsigned long index); };    // 0x00C44B50

void CEmitterAddCellVisitor::Visit(CAmbientEmitter* emitter)
{
    emitter->AddCell(Index);
}
