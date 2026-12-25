// Behaviour test for PKCBinaryDataWriterStream::Invoke (0x00C088B0): the wrapper runs slot 0 of the object it wraps, not its own state.
#include <stdio.h>
struct PKCBinaryDataWriterStream {
    PKCBinaryDataWriterStream* m_pTarget;
    PKCBinaryDataWriterStream() : m_pTarget(0) { }
    virtual void Invoke();
};
void PKCBinaryDataWriterStream::Invoke()
{
    m_pTarget->Invoke();
}
struct Leaf : PKCBinaryDataWriterStream {
    int calls;
    Leaf() : calls(0) { }
    virtual void Invoke() { ++calls; }
};
int main(void)
{
    Leaf leaf; PKCBinaryDataWriterStream inner; PKCBinaryDataWriterStream outer;
    inner.m_pTarget = &leaf; outer.m_pTarget = &inner;
    inner.Invoke();
    outer.Invoke();      // two hops
    if (leaf.calls != 2) { printf("00c088b0_TEST FAIL\n"); return 1; }
    printf("00c088b0_TEST PASS\n");
    return 0;
}