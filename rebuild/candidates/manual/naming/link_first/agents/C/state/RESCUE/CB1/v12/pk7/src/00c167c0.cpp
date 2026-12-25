// PKCWideString::~PKCWideString() -- the array member (its own destructor stands at 0x00C169A0) expanded: free the text and clear the pointer.
// Leaf: ??1PKCWideString@@QAE@XZ
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?ReleaseAndFreeBuffer_00c167c0@@YIXPAUCActiveFile@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C167C0.
#include <new>
class PKCWideString { public:
    unsigned short* m_pData;
    unsigned long   m_count;
    ~PKCWideString();
};
PKCWideString::~PKCWideString()
{
    if (m_pData != 0) {
        operator delete(m_pData);
        m_pData = 0;
    }
}
