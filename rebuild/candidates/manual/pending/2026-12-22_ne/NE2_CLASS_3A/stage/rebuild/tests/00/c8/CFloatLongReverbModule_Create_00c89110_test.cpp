// Behaviour test for 00c89110: CReverbDiffuserStage::Allocate -- size the ring as (length + 131) & ~3 floats, take/clear it from the cursor, reset the gain, total the bytes
#include <cstdio>
#include <cstring>

#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#include "engine/CReverbDspProcessor.h"
CReverbDspProcessor::CReverbDspProcessor() {}
CReverbDspProcessor::~CReverbDspProcessor() {}
static int g_resets = 0;
struct CDspGain : CReverbDspProcessor {
    float m_gain[4];
    void Reset() { ++g_resets; m_gain[0] = m_gain[1] = m_gain[2] = m_gain[3] = 1.0f; }
};
struct CRingBuffer {
    float* m_data;
    unsigned int m_size;
    unsigned int m_pos;
    void Clear() { std::memset(m_data, 0, m_size * sizeof(float)); }
};

struct CReverbDiffuserStage : CReverbDspProcessor {
    CRingBuffer m_ring;
    CDspGain m_gain;
    unsigned int m_index;
    void Allocate(unsigned int length, float** pMemory, unsigned int* pBytes, unsigned int index);
};

void CReverbDiffuserStage::Allocate(unsigned int length, float** pMemory, unsigned int* pBytes, unsigned int index)
{
    unsigned int size = (length + 131) & ~3u;
    if (*pMemory) {
        m_index = index;
        m_ring.m_data = *pMemory;
        m_ring.m_size = size;
        m_ring.m_pos = 0;
        m_ring.Clear();
        *pMemory += size;
        m_gain.Reset();
    }
    *pBytes += size * sizeof(float);
}

int main()
{
    CReverbDiffuserStage a, b;
    unsigned int bytes = 0;
    float* none = 0;
    a.m_ring.m_data = 0; a.m_index = 99;
    a.Allocate(5, &none, &bytes, 3);          // (5 + 131) & ~3 = 136 floats
    b.Allocate(10, &none, &bytes, 4);         // (10 + 131) & ~3 = 140 floats
    int ok = bytes == (136 + 140) * 4 && none == 0 && a.m_index == 99 && a.m_ring.m_data == 0 && g_resets == 0;
    static float block[276 + 8];
    for (int i = 0; i < 284; i++) block[i] = 7.0f;
    float* cursor = block;
    unsigned int bytes2 = 0;
    a.m_ring.m_pos = 55;
    a.Allocate(5, &cursor, &bytes2, 3);
    b.Allocate(10, &cursor, &bytes2, 4);
    ok = ok && bytes2 == bytes && cursor == block + 276 && g_resets == 2
        && a.m_ring.m_data == block && a.m_ring.m_size == 136 && a.m_ring.m_pos == 0 && a.m_index == 3
        && b.m_ring.m_data == block + 136 && b.m_ring.m_size == 140 && b.m_index == 4 && a.m_gain.m_gain[2] == 1.0f;
    for (int i = 0; ok && i < 276; i++) if (block[i] != 0.0f) ok = 0;
    ok = ok && block[276] == 7.0f;
    if (!ok) { std::printf("00c89110_TEST FAIL\n"); return 1; }
    std::printf("00c89110_TEST PASS\n");
    return 0;
}