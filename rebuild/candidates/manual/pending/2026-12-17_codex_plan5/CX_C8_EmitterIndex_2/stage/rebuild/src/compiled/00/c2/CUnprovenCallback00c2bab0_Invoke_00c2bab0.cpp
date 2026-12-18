// CEmitterCreateEntryVisitor::Invoke(void* item) -- when the host's key field (+0x08) matches the held key's (+4), run host->CreateEntry(key)
// Leaf: ?Invoke@CEmitterCreateEntryVisitor@@UAEXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00c2bab0, 27 bytes, thiscall, `ret 4` (or a tail jump).
// Identity (descriptive): slot 0 of the two-entry non-RTTI vtable 0x012B44B8 (slot 1 0x00C2BF40); it tail-calls the landed CEntryHost_00c37990::CreateEntry(void*) 0x00C37990 (which names 0x00C2BAB0 as one of its forwarders). libpk: no PDB, no RTTI; the callback class and its slot are named descriptively, the
//   host and its operation keep the landed names.
// Callees: CEntryHost_00c37990::CreateEntry(void*) 0x00C37990 (thiscall; reached by a tail jump with the key written over the argument slot).
// Shape (family L126): the held key is loaded first, the two key fields compared, then the call in tail position.
struct CEmitterEntryKey {                 // the held key (only its key field is read)
    void* _00;
    long m_key;                                 // +0x04
};
struct CEntryHost_00c37990 {
    unsigned char _pad[0x08];
    long m_key;                                 // +0x08
    void CreateEntry(void* key);                    // 0x00C37990
};
class CEmitterCreateEntryVisitor {                 // vtable 0x012B44B8: { Invoke, scalar deleting destructor }
public:
    virtual void Invoke(void* item);
    virtual ~CEmitterCreateEntryVisitor();
    CEmitterEntryKey* m_key;              // +0x04
};
void CEmitterCreateEntryVisitor::Invoke(void* item)
{
    CEntryHost_00c37990* host = static_cast<CEntryHost_00c37990*>(item);
    CEmitterEntryKey* key = m_key;
    if (host->m_key == key->m_key)
        host->CreateEntry(key);
}