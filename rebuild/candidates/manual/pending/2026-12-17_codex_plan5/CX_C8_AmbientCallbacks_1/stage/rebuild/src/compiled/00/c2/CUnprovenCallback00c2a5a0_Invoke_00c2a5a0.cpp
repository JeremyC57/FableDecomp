// Leaf: ?Visit@CReleaseEmitterVisitor@@UAEXPAUCResourceWorld@@@Z
// 0x00C2A5A0. Slot 0 at 012b4188 is followed by the deleting destructor. Compares the same owner and world keys, calling FreeAllocation 00c36290 on a match.
struct CAllocationKey {                 // the held owner (only its key field is read)
    void* _00;
    long m_key;                                 // +0x04
};
struct CResourceWorld {
    unsigned char _pad[0x04];
    long m_key;                                 // +0x04
    void FreeAllocation(void* owner);                    // 0x00C36290
};
class CReleaseEmitterVisitor {                 // vtable 0x012B4188: { Visit, scalar deleting destructor }
public:
    virtual void Visit(CResourceWorld* host);
    virtual ~CReleaseEmitterVisitor();
    CAllocationKey* m_owner;              // +0x04
};
void CReleaseEmitterVisitor::Visit(CResourceWorld* host)
{
    CAllocationKey* owner = m_owner;
    if (host->m_key == owner->m_key)
        host->FreeAllocation(owner);
}
