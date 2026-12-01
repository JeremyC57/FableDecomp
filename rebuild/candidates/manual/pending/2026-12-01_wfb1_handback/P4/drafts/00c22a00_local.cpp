// probe only (not landable): the destructor on the witness row 0x00C23C10's row-local class
// Leaf: ??1CEventSubscription_00c23c10@@QAE@XZ
void __cdecl operator delete[](void* block);        // 0x00BFEB1C
struct SEntry_00c23c10 { unsigned char _body[0x14]; };
struct CEventSubscription_00c23c10 {
    virtual void v00();
    unsigned long m_count;                 // +4
    long m_8;
    long m_c;
    SEntry_00c23c10* m_pEntries;           // +0x10
    long* m_pSlots;                        // +0x14
    ~CEventSubscription_00c23c10();
};
CEventSubscription_00c23c10::~CEventSubscription_00c23c10()
{
    delete[] m_pSlots;
    delete[] m_pEntries;
}
