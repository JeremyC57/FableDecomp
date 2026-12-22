// Behaviour test for 0x00C49C90: the section first, then that many frame slots, none in use; the row's own source is compiled in.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c4/CLocalDetailPrimitiveRepeatedMesh_CLocalDetailPrimitiveRepeatedMesh_00c49c90.cpp"

PKCCriticalSection::PKCCriticalSection() { }
static int g_sections = 0;                              // critical sections destroyed
PKCCriticalSection::~PKCCriticalSection() { ++g_sections; }
static unsigned int g_bytes = 0;
void* __cdecl operator new[](unsigned int size) { g_bytes = size; return std::malloc(size); }
CLockedRingBuffer::~CLockedRingBuffer() { }
int main()
{
    int ok = 1;
    CLockedRingBuffer ring(3);
    if (g_bytes != 12 || ring.m_capacity != 3 || ring.m_pSlots == 0 || ring.m_count != 0 || ring.m_tail != 0 || sizeof(ring) != 0x28) ok = 0;
    std::free(ring.m_pSlots);
    std::printf(ok ? "00c49c90_TEST PASS\n" : "00c49c90_TEST FAIL\n");
    return ok ? 0 : 1;
}
