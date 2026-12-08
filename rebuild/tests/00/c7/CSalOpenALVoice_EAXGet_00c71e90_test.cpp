// 00c71e90 test: CSalOpenALVoice::EAXGet resolves "EAXGet" once through CSalOpenAL::ALGetProcAddress, calls it with the voice's AL
// source (m_uiVoice) between the property and the value, and maps the AL error: 0 -> 0, AL_INVALID_NAME / VALUE / OPERATION -> -3,
// AL_OUT_OF_MEMORY -> -5, anything else -> -9.
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_EAX_ERRORS
#define FABLE_RETAIL_CSALOPENAL_EAXGET
#include "engine/CSalOpenALVoice.h"

int CSalOpenALVoice::EAXGet(const _GUID* guid, int property, void* pValue, int size)
{
    int error = GetOpenAL().EAXGet(guid, property, m_uiVoice, pValue, size);
    switch (error) {
    case AL_NO_ERROR:
        return C_OK;
    case AL_INVALID_NAME:
    case AL_INVALID_VALUE:
        return C_ERR_INVALIDPARAM;
    case AL_INVALID_OPERATION:
        return C_ERR_INVALIDPARAM;
    default:
        return GetOpenAL().EnumToCRESULT(error);
    }
}

// Test doubles for the out-of-line pieces the row links against.
extern "C" void* __cdecl CodaMalloc(unsigned int) { return 0; }
extern "C" void __cdecl CodaFree(void*) {}
CCodaObjectBase::~CCodaObjectBase() {}
CSalHw::~CSalHw() {}
CSalOpenAL::~CSalOpenAL() {}
CSalOpenAL g_OpenAL;
static int g_resolves, g_calls, g_ret;
static const char* g_name;
static const GUID* g_guid; static unsigned int g_prop, g_src, g_size; static void* g_val;
static int __cdecl FakeEAX(const GUID* guid, unsigned int prop, unsigned int src, void* val, unsigned int size)
{
    ++g_calls; g_guid = guid; g_prop = prop; g_src = src; g_val = val; g_size = size; return g_ret;
}
void* CSalOpenAL::ALGetProcAddress(unsigned char* name) { ++g_resolves; g_name = (const char*)name; return (void*)&FakeEAX; }

struct Probe : CSalOpenALVoice {
    static int Call(Probe* v, const _GUID* g, int p, void* val, int s) { return v->CSalOpenALVoice::EAXGet(g, p, val, s); }
    static unsigned int& Voice(Probe* v) { return v->m_uiVoice; }
};

int main()
{
    union { double align; unsigned char bytes[sizeof(CSalOpenALVoice) + 16]; } voice;
    memset(voice.bytes, 0, sizeof(voice.bytes));
    Probe* v = reinterpret_cast<Probe*>(voice.bytes);
    int ok = (unsigned int)((unsigned char*)&Probe::Voice(v) - voice.bytes) == 0x58;
    static const int al[] = { 0, 0xA001, 0xA002, 0xA003, 0xA004, 0xA005, 0xA006, -1, 7 };
    static const int want[] = { 0, -3, -9, -3, -3, -5, -9, -9, -9 };
    GUID guid; int value = 0;
    for (unsigned int k = 0; k != sizeof(al) / sizeof(al[0]); ++k) {
        Probe::Voice(v) = 0x4000u + k;
        g_ret = al[k];
        int r = Probe::Call(v, &guid, 11 + (int)k, &value, 4 + (int)k);
        ok = ok && r == want[k] && g_calls == (int)k + 1 && g_guid == &guid && g_prop == 11u + k && g_src == 0x4000u + k
             && g_val == &value && g_size == 4u + k;
    }
    ok = ok && g_resolves == 1 && g_name && strcmp(g_name, "EAXGet") == 0;
    printf(ok ? "00c71e90_TEST PASS\n" : "00c71e90_TEST FAIL\n");
    return ok ? 0 : 1;
}