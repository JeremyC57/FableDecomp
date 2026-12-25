// CSentinelPair_00c4d850::CSentinelPair_00c4d850() -- two sentinel-marked longs (0xC0DAF00D) followed by two zeroed longs
// Leaf: ??0CSalOpenALBuffer@@QAE@XZ
// Naming (R1, 2026-12-24): the self was ??0CSentinelPair_00c4d850@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D850, length 24 bytes. No callees.
// The manifest label (C3DDummyObject::C3DDummyObject) is propagated; C3DDummyObject is 52 bytes
// and this object is 16. The body stores the four dwords from the top down (+0xc, +8, +4, +0):
// two chained assignments (the right-most member is stored first). Named by what it holds.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALOPENALBUFFER_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_METHODS
#include "engine/CSalOpenALBuffer.h"

CSalOpenALBuffer::CSalOpenALBuffer()
{
    m_pDesc = 0;
    m_ffStatus = 0;
    m_uiBuffer[0] = m_uiBuffer[1] = 0xC0DAF00D;
}
