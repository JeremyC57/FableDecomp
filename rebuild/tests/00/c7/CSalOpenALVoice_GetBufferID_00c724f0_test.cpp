// 00c724f0 test: CSalOpenALVoice::GetBufferID hands back the buffer's first AL id (CSalBuffer +0x30) and returns 0.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALBUFFER_OPENALVOICE_FRIEND
#define FABLE_RETAIL_CSALOPENALBUFFER_GETID_INLINE
#include "engine/CSalOpenALVoice.h"
#include "engine/CSalBuffer.h"

int CSalOpenALVoice::GetBufferID(CSalBuffer& rBuffer, unsigned int& ruiID)
{
    ruiID = rBuffer.m_OALBuffer.GetID();
    return 0;
}

struct Probe : CSalOpenALVoice {
    static int Call(Probe* v, CSalBuffer& b, unsigned int& id) { return v->CSalOpenALVoice::GetBufferID(b, id); }
};

int main()
{
    union { double align; unsigned char bytes[sizeof(CSalBuffer) + 16]; } buf;
    union { double align; unsigned char bytes[sizeof(CSalOpenALVoice) + 16]; } voice;
    int ok = sizeof(CSalBuffer) >= 0x3C;
    for (unsigned int k = 0; k != 3; ++k) {
        memset(buf.bytes, 0x5A, sizeof(buf.bytes));
        memset(voice.bytes, 0xC3, sizeof(voice.bytes));
        unsigned int ids[2] = { 0x1000u + k * 7u, 0x2000u + k };
        memcpy(buf.bytes + 0x30, ids, sizeof(ids));
        unsigned int out = 0xDEADBEEFu;
        int r = Probe::Call(reinterpret_cast<Probe*>(voice.bytes), *reinterpret_cast<CSalBuffer*>(buf.bytes), out);
        ok = ok && r == 0 && out == ids[0];
        for (unsigned int b = 0; b != sizeof(buf.bytes); ++b)
            if ((b < 0x30 || b >= 0x38) && buf.bytes[b] != 0x5A) ok = 0;
        for (unsigned int b = 0; b != sizeof(voice.bytes); ++b)
            if (voice.bytes[b] != 0xC3) ok = 0;
    }
    if (!ok) { printf("00c724f0_TEST FAIL\n"); return 1; }
    printf("00c724f0_TEST PASS\n");
    return 0;
}