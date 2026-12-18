// Leaf: ?Visit@CGridBeginVisitor@@UAEXPAX@Z
// 0x00C36C90. Slot 0 at 012b51d0 is followed by the deleting destructor. CGridCursor::Begin at 00c36e00 wraps the origin argument in this visitor. It passes the origin at +4 to 00c361f0.
struct CTarget { void Receive(long); }; // 00C361F0 link spelling

struct CGridBeginVisitor {
    virtual void Visit(void* item);
    long Origin;
};

void CGridBeginVisitor::Visit(void* item)
{
    static_cast<CTarget*>(item)->Receive(Origin);
}
