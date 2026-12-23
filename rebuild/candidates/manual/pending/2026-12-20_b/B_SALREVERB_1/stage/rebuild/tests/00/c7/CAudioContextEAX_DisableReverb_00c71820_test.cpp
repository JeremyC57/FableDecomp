// Behaviour test of 0x00C71820: links with the row's object, the callees are supplied here.
#include <stdio.h>
#include <string.h>
class CSalOpenALReverb { public: virtual void Release(); unsigned char m_raw[0x21c]; };
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail = 1; printf("check failed: line %d\n", __LINE__); } } while (0)
struct _GUID { unsigned long a; unsigned short b, c; unsigned char d[8]; };
extern const _GUID SAL_EAX30_ListenerProperties; const _GUID SAL_EAX30_ListenerProperties = { 1, 2, 3, { 4 } };
typedef int (__cdecl* EAXSETFN)(const _GUID*, unsigned int, unsigned int, void*, unsigned int);
class CSalOpenAL { public: void* ALGetProcAddress(unsigned char* name); unsigned char m_raw[0xf0]; EAXSETFN m_pEAXSet; unsigned char m_rest[0x200]; };
CSalOpenAL g_OpenAL;
static int g_sets = 0; static int g_resolved = 0;
static int __cdecl Set(const _GUID* guid, unsigned int property, unsigned int source, void* value, unsigned int size)
{
    CHECK(guid == &SAL_EAX30_ListenerProperties && property == 5 && source == 0 && size == 4 && *(int*)value == -10000);   // the room level of the listener
    ++g_sets;
    return 0;
}
void* CSalOpenAL::ALGetProcAddress(unsigned char* name) { CHECK(this == &g_OpenAL && strcmp((char*)name, "EAXSet") == 0); ++g_resolved; return (void*)Set; }
int main()
{
    static CSalOpenALReverb reverb;
    memset(reverb.m_raw, 0xAB, sizeof(reverb.m_raw));
    reverb.CSalOpenALReverb::Release();
    CHECK(g_sets == 1 && g_resolved == 1 && reverb.m_raw[0] == 0 && reverb.m_raw[1] == 0xAB);
    reverb.CSalOpenALReverb::Release();
    CHECK(g_sets == 2 && g_resolved == 1);                                      // the entry point is asked for once
    if (g_fail) return 1;
    printf("00c71820_TEST PASS\n");
    return 0;
}
