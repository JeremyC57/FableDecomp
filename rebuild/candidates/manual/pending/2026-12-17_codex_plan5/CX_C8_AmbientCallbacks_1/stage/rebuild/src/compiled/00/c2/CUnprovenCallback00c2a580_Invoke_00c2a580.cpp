// Leaf: ?Visit@CAllocateEmitterVisitor@@UAEXPAUCResourceWorld@@@Z
// 0x00C2A580. Slot 0 at 012b4180 is followed by the deleting destructor. Compares the held owner key against the resource world key, then calls AllocateFor 00c36180 on a match.
struct CAllocationKey {                 // the held owner (only its key field is read)
    void* _00;
    long m_key;                                 // +0x04
};
struct CResourceWorld {
    unsigned char _pad[0x04];
    long m_key;                                 // +0x04
    void AllocateFor(void* owner);                    // 0x00C36180
};
class CAllocateEmitterVisitor {                 // vtable 0x012B4180: { Visit, scalar deleting destructor }
public:
    virtual void Visit(CResourceWorld* host);
    virtual ~CAllocateEmitterVisitor();
    CAllocationKey* m_owner;              // +0x04
};
void CAllocateEmitterVisitor::Visit(CResourceWorld* host)
{
    CAllocationKey* owner = m_owner;
    if (host->m_key == owner->m_key)
        host->AllocateFor(owner);
}
