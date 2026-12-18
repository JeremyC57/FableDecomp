// Leaf: ?Visit@CEmitterClearCellsVisitor@@UAEXPAVCAmbientEmitter@@@Z
// 0x00C36240. Slot 0 at 012b50dc is followed by the deleting destructor. Calls 00c44b40, clearing the count of the cell array at emitter +0x80 via 00c61c50.
class CAmbientEmitter;
struct CObject_00c44b40 { void Method_00c44b40(); }; // 00C44B40 link spelling

struct CEmitterClearCellsVisitor {
    virtual void Visit(CAmbientEmitter* emitter);
};

void CEmitterClearCellsVisitor::Visit(CAmbientEmitter* emitter)
{
    reinterpret_cast<CObject_00c44b40*>(emitter)->Method_00c44b40();
}
