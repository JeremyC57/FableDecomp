// Behaviour test for 0x00C5EE60 (standalone copy of the model and logic)
#include <cstdio>
#include <cstring>

struct N { unsigned int m_readyCount, m_frameCount; bool m_frameReady;
    bool FrameIsReady()
    {
        if (m_frameCount >= m_readyCount) {
            if (!m_frameReady) { m_frameReady = true; return false; }
            m_frameReady = false; m_frameCount = 0;
        }
        return true;
    } };
int main()
{
    N n; n.m_readyCount = 2; n.m_frameCount = 1; n.m_frameReady = false;
    if (!n.FrameIsReady() || n.m_frameCount != 1) { std::printf("00c5ee60_TEST FAIL\n"); return 1; }
    n.m_frameCount = 2;
    if (n.FrameIsReady() || !n.m_frameReady || n.m_frameCount != 2) { std::printf("00c5ee60_TEST FAIL\n"); return 1; }
    if (!n.FrameIsReady() || n.m_frameReady || n.m_frameCount != 0) { std::printf("00c5ee60_TEST FAIL\n"); return 1; }
    std::printf("00c5ee60_TEST PASS\n");
    return 0;
}
