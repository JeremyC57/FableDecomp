// Behaviour test for 0x00C5E2B0 (standalone copy of the model and logic)
#include <cstdio>
#include <cstring>

struct SKsStreamBlock { unsigned int Size; unsigned char _h[0x24]; void* Data; unsigned int Options; unsigned char ov[0x14]; unsigned int pad; };
struct K { SKsStreamBlock* m_pPacketHeaderTable; unsigned int m_nFrameIndex; void* FrameLock() { return m_pPacketHeaderTable[m_nFrameIndex].Data; } };
int main()
{
    static int x, y; SKsStreamBlock blocks[2]; blocks[0].Data = &x; blocks[1].Data = &y;
    K k; k.m_pPacketHeaderTable = blocks; k.m_nFrameIndex = 1;
    if (k.FrameLock() != &y) { std::printf("00c5e2b0_TEST FAIL\n"); return 1; }
    k.m_nFrameIndex = 0;
    if (k.FrameLock() != &x) { std::printf("00c5e2b0_TEST FAIL\n"); return 1; }
    std::printf("00c5e2b0_TEST PASS\n");
    return 0;
}
