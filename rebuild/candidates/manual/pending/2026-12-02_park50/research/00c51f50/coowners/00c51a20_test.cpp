#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _MSC_VER
#define __cdecl
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#endif
#define FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#include "engine/CCodaEAX.h"

extern "C" const GUID DSPROPSETID_EAX30_ListenerProperties = { 0xa8fa6882u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
extern "C" const GUID DSPROPSETID_EAX30_BufferProperties = { 0xa8fa6881u, 0xb476, 0x11d3, {0xbd,0xb9,0,0xc0,0xf0,0x2d,0xdf,0x87} };
typedef void (CCodaEAX::*ChangeMethod)(_CHANGES*, EAXSOURCE_tag*);
static ChangeMethod processChanges;
static CCodaEnvironment* environment;
int CCodaEAX::Create()
{
    processChanges = &CCodaEAX::ProcessChanges;
    m_pEnvFX = environment;
    m_EAX3State.ulFlags = 0x3f;
    return 0;
}
CCodaObjectBase::~CCodaObjectBase() {}
extern "C" void __cdecl CodaFree(void* p) { free(p); }
struct Call { const GUID* set; unsigned int id; EAXSOURCE_tag* voice; void* data; unsigned int size; unsigned int value; };
static Call g_calls[64];
static int g_n;
int CCodaEAX::EAXSet(const GUID* set, unsigned int id, EAXSOURCE_tag* voice, void* data, unsigned int size)
{
    if (g_n == 64) abort();
    unsigned int value;
    memcpy(&value, data, sizeof(value));
    Call call = {set, id, voice, data, size, value};
    g_calls[g_n++] = call;
    return 0;
}
static int fail(int n) { printf("00c51a20_TEST FAIL %d\n", n); return 1; }

int main()
{
    CCodaEAX m; m.Create();
    EAXSOURCE_tag v = {};
    static const unsigned int bufOff[23] = { 0, 0, 16, 24, 40, 0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 48, 52, 56, 60, 64, 68 };
    static const unsigned int bufSize[23] = { 0, 0x48, 8, 16, 8, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };
    _CHANGES n[23] = {};
    for (int p = 1; p <= 22; ++p) { n[p].id = EAX3BUFFER; n[p].property = p; n[p].next = p < 22 ? &n[p + 1] : 0; }
    (m.*processChanges)(&n[1], &v);
    if (g_n != 22) return fail(1);
    for (int p = 1; p <= 22; ++p)
    {
        Call& c = g_calls[p - 1];
        if (c.set != &DSPROPSETID_EAX30_BufferProperties || c.id != (unsigned)p || c.voice != &v || c.size != bufSize[p]
            || (char*)c.data != (char*)&n[p].Buffer.eax30BP + bufOff[p]) return fail(2);
    }
    static const unsigned int lisOff[26] = { 0, 0, 0, 4, 8, 12, 16, 20, 24, 28, 32, 36, 40, 44, 56, 60, 64, 76, 80, 84, 88, 92, 96, 100, 104, 108 };
    _CHANGES l[26];
    for (int p = 1; p <= 25; ++p) { memset(&l[p], 0, sizeof(l[p])); l[p].id = EAX3LISTENER; l[p].property = p; l[p].next = p < 25 ? &l[p + 1] : 0; }
    l[3].eax30LP.flEnvironmentSize = 7.5f;
    g_n = 0;
    environment = reinterpret_cast<CCodaEnvironment*>(&m); m.Create();
    (m.*processChanges)(&l[1], &v);
    if (g_n != 27) return fail(3);
    int k = 0;
    for (int p = 1; p <= 25; ++p)
    {
        if (p == 3)
        {
            if (g_calls[k].id != 25 || g_calls[k].value != 0 || g_calls[k].size != 4) return fail(4);
            if (g_calls[k + 1].id != 3 || g_calls[k + 1].data != &l[3].eax30LP.flEnvironmentSize) return fail(5);
            if (g_calls[k + 2].id != 25 || g_calls[k + 2].value != 0x3f || g_calls[k + 2].voice != 0) return fail(6);
            k += 3; continue;
        }
        Call& c = g_calls[k++];
        unsigned int size = p == 1 ? 0x70 : (p == 13 || p == 16) ? 12 : 4;
        if (c.set != &DSPROPSETID_EAX30_ListenerProperties || c.id != (unsigned)p || c.voice != 0 || c.size != size
            || (char*)c.data != (char*)&l[p].eax30LP + lisOff[p]) return fail(7);
    }
    _CHANGES other; other.id = LISTENERUPDATE; other.property = 2; other.next = 0;
    _CHANGES bad; bad.id = EAX3BUFFER; bad.property = 23; bad.next = &other;
    g_n = 0; (m.*processChanges)(&bad, &v); (m.*processChanges)(0, &v);
    if (g_n != 0) return fail(8);
    printf("00c51a20_TEST PASS\n");
    return 0;
}