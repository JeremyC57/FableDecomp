// 00ac20d0 test: CVertexBufferBase::Sizeof on the shared header, linked against the row object (the call reaches DoSizeof).
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#include "engine/CVertexBufferBase.h"
#include <stdio.h>
// The out-of-line base members (0x0099A2D0 / 0x0099A2E0 / 0x0099A2F0 / 0x0099A300) are not in this test: inert definitions.
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
// A test double for the private virtuals: records what reached it.
static int g_calls = 0;
class CTestVertexBuffer : public CVertexBufferBase {
public:
    CTestVertexBuffer(unsigned long size) : m_size(size) { PVertexBuffer = 0; Stride = 0; }
private:
    unsigned char* DoLock(unsigned long, unsigned long, unsigned long) { g_calls += 100; return 0; }
    void DoUnlock() { g_calls += 100; }
    bool DoIsBusy() const { g_calls += 100; return false; }
    unsigned long DoSizeof() const { g_calls += 1; return m_size; }
    unsigned long m_size;
};

int main()
{
    CTestVertexBuffer a(0x1234), b(7);
    const CVertexBufferBase& ra = a;
    const CVertexBufferBase& rb = b;
    if (ra.Sizeof() != 0x1234 || rb.Sizeof() != 7 || g_calls != 2) { printf("00ac20d0_TEST FAIL\n"); return 1; }
    printf("00ac20d0_TEST PASS\n"); return 0;
}
