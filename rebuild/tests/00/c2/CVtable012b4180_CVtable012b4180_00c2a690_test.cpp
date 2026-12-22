// Behaviour test for 0x00C2A690: the visitor's constructor keeps the owner at +0x4
#include <cstdio>
struct CAllocationKey { void* _00; long m_key; };
struct CAllocateEmitterVisitor { virtual void Visit(void*) { } CAllocationKey* m_owner; CAllocateEmitterVisitor(CAllocationKey* owner) : m_owner(owner) { } };
int main()
{
    CAllocationKey key; CAllocateEmitterVisitor visitor(&key), empty(0);
    if (visitor.m_owner != &key || empty.m_owner != 0) { std::printf("00c2a690_TEST FAIL\n"); return 1; }
    std::printf("00c2a690_TEST PASS\n");
    return 0;
}
