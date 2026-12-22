// Behaviour test for 0x00C2A6B0: the visitor's constructor keeps the owner at +0x4
#include <cstdio>
struct CAllocationKey { void* _00; long m_key; };
struct CReleaseEmitterVisitor { virtual void Visit(void*) { } CAllocationKey* m_owner; CReleaseEmitterVisitor(CAllocationKey* owner) : m_owner(owner) { } };
int main()
{
    CAllocationKey key; CReleaseEmitterVisitor visitor(&key), empty(0);
    if (visitor.m_owner != &key || empty.m_owner != 0) { std::printf("00c2a6b0_TEST FAIL\n"); return 1; }
    std::printf("00c2a6b0_TEST PASS\n");
    return 0;
}
