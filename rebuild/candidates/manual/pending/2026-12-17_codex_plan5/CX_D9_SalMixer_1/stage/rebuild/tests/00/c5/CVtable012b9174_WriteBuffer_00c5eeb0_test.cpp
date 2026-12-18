// Behaviour test for 0x00C5EEB0 (standalone copy of the model and logic)
#include <cstdio>
#include <cstring>

struct N { unsigned int m_readyCount, m_frameCount; void FrameUnlock(void*) { ++m_frameCount; } };
int main()
{
    N n; n.m_frameCount = 4; n.FrameUnlock(0); n.FrameUnlock(&n);
    if (n.m_frameCount != 6) { std::printf("00c5eeb0_TEST FAIL\n"); return 1; }
    std::printf("00c5eeb0_TEST PASS\n");
    return 0;
}
