// Behaviour model of CStreamBuffer::GetData 0x00C26240 (agent DEF68, run sbuf): the pool pointer of the buffer's handle plus the offset at +0x08.
// Pass: FILTEROFGROUP_OP_OK
#include <cstdio>

struct Pool {
    char* areas[4];
    void* GetPointerFromHandle(long handle) { return areas[handle]; }
};

struct Manager {
    char pad[0x360];
    Pool m_pool;                              // +0x360
};

struct StreamBuffer {
    void* m_pSample;                          // +0x00
    long m_handle;                            // +0x04
    long m_dataSize;                          // +0x08
    long GetData(Manager* manager) { return (long)manager->m_pool.GetPointerFromHandle(m_handle) + m_dataSize; }
};

int main()
{
    static char area[64];
    Manager m;
    m.m_pool.areas[0] = 0; m.m_pool.areas[1] = 0; m.m_pool.areas[2] = area; m.m_pool.areas[3] = 0;
    StreamBuffer b;
    b.m_pSample = 0; b.m_handle = 2; b.m_dataSize = 0;
    long r1 = b.GetData(&m);
    b.m_dataSize = 44;
    long r2 = b.GetData(&m);
    if (r1 == (long)area && r2 == (long)(area + 44)) {
        printf("FILTEROFGROUP_OP_OK\n");
        return 0;
    }
    printf("FAIL\n");
    return 1;
}
