// Leaf: ?Visit@CGridEndVisitor@@UAEXPAX@Z
// 0x00C36CA0. Slot 0 at 012b51d8 is followed by the deleting destructor. CGridCursor::End at 00c36e50 dispatches this through Items. It forwards to 00c36210, applying the distance range at +0x44 to the cube at +0x4c.
struct CObject_00c36210 { void Method_00c36210(); }; // 00C36210 link spelling

struct CGridEndVisitor {
    virtual void Visit(void* item);
};

void CGridEndVisitor::Visit(void* item)
{
    static_cast<CObject_00c36210*>(item)->Method_00c36210();
}
