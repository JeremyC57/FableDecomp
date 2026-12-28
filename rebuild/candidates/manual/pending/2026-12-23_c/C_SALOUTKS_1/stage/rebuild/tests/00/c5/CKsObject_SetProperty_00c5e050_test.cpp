// Behaviour test for 0x00C5E050: CSalKsPin::SetProperty(const GUID& propertySet, unsigned long id, void* value, unsigned long size)
// It links the row's own object. Expected from the code of Fable.exe: one DeviceIoControl for the handle at +4, control code 0x002F0003, with a request of 24 bytes (set, id, flags 2),
// the value and its size as the out buffer, a count that starts at 0, no overlapped; true when the call succeeds. The import is replaced in this program's own import table.
#include <stdio.h>
#include <string.h>
typedef void* HANDLE; typedef unsigned long DWORD;
struct GUID { unsigned long Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned int, DWORD, DWORD*);
#pragma comment(lib, "kernel32.lib")
static int g_fails, g_calls, g_answer;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" unsigned int __fastcall Function(void* object, void*, const GUID& set, unsigned long id, void* value, unsigned long size);
#pragma comment(linker, "/alternatename:@Function@24=?SetProperty@CSalKsPin@@QAE_NABU_GUID@@KPAXK@Z")
static const GUID g_set = { 0x1d58c920, 0xac9b, 0x11cf, { 0xa5, 0xd6, 0x28, 0xdb, 0x04, 0xc1, 0x00, 0x00 } };
static HANDLE g_object[3]; static unsigned long g_id, g_size; static char g_value[8];
static int __stdcall Control(HANDLE device, DWORD code, void* in, DWORD inSize, void* out, DWORD outSize, DWORD* returned, void* overlapped)
{
    ++g_calls; CHECK(device == g_object[1] && code == 0x002F0003 && inSize == 24 && out == g_value && outSize == g_size && *returned == 0 && !overlapped);
    CHECK(!memcmp(in, &g_set, sizeof g_set) && ((DWORD*)in)[4] == g_id && ((DWORD*)in)[5] == 2); *returned = 77; return g_answer;
}
int main()
{
    const unsigned char* code = (const unsigned char*)Function; if (*code == 0xE9) code += 5 + *(const int*)(code + 1);
    void** slot = 0; for (int i = 0; i < 109 - 6 && !slot; ++i) if (code[i] == 0xFF && code[i + 1] == 0x15) slot = *(void** const*)(code + i + 2);
    DWORD old; CHECK(slot != 0); if (slot) { CHECK(VirtualProtect(slot, 4, 4, &old)); void* real = *slot; *slot = (void*)Control;
        static const int answers[] = { 0, 1, 5, -1 };
        for (int a = 0; a < 4; ++a) for (g_id = 0; g_id < 4; ++g_id) for (g_size = 0; g_size < 12; g_size += 4) {
            g_object[0] = (HANDLE)0x11; g_object[1] = (HANDLE)(0x22 + a); g_object[2] = (HANDLE)0x33; g_calls = 0; g_answer = answers[a];
            CHECK((Function(g_object, 0, g_set, g_id, g_value, g_size) & 0xFF) == (g_answer != 0 ? 1u : 0u)); CHECK(g_calls == 1 && g_object[0] == (HANDLE)0x11 && g_object[1] == (HANDLE)(0x22 + a) && g_object[2] == (HANDLE)0x33);
        }
        *slot = real; }
    printf(g_fails ? "00c5e050_TEST FAIL\n" : "00c5e050_TEST PASS\n");
    return g_fails ? 1 : 0;
}
