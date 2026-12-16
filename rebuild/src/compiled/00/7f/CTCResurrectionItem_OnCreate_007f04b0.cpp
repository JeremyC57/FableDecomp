// CTCResurrectionItem::OnCreate() -- passes the member at +0xc by address to the method @ 0x005C0CFB of the object at +0x70 of the object at +0x4
// Leaf: ?OnCreate@CTCResurrectionItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F04B0, oracle length 16 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  lea eax, [ecx + 0xc] ; mov ecx, dword ptr [ecx + 4] ; mov ecx, dword ptr [ecx + 0x70] ; push eax ; call 0x5c0cfb ; ret 
// Tiny-body shape `RegisterWith` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
struct SEntry { long m_value; };

struct CRegistry {
    void Register(SEntry* entry);          // 0x005C0CFB
};

struct COwner {
    unsigned char _pad[0x70];
    CRegistry* m_pRegistry;                // +0x70
};

class CTCResurrectionItem { public:
    COwner* m_pOwner;                      // +0x4
    unsigned char _pad1[0x4];
    SEntry m_entry;                        // +0xc
    virtual void OnCreate();
};

void CTCResurrectionItem::OnCreate()
{
    m_pOwner->m_pRegistry->Register(&m_entry);
}