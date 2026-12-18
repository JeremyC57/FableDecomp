// Leaf: ?Visit@CAmbientSourceUpdateVisitor@@UAEXPAVCAmbientSource@@@Z
// 0x00C37970. Slot 0 at 012b5284 is followed by the deleting destructor. Emitted by 00c37bf0 for the list at emitter +0x28. Dispatches to CAmbientSource::Update at 00c47300.
class CAmbientSource;
struct CObject_00c47300 { void CTCOnHeroPush_ProcessStateTransition(); }; // 00C47300 link spelling

struct CAmbientSourceUpdateVisitor {
    virtual void Visit(CAmbientSource* source);
};

void CAmbientSourceUpdateVisitor::Visit(CAmbientSource* source)
{
    reinterpret_cast<CObject_00c47300*>(source)->CTCOnHeroPush_ProcessStateTransition();
}
