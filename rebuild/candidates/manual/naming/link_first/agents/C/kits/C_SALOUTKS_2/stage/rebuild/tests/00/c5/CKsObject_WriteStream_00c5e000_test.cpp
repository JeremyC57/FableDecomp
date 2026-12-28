// Behaviour test for 0x00C5E000: CSalKsPin::WriteData(KSSTREAM_HEADER*, OVERLAPPED*)
// It links the row's own object. Expected from the code of Fable.exe: one DeviceIoControl for the handle at +4 with code 0x002F8013, no in buffer, the header as out buffer with its own size.
// False when the call succeeds at once; else true if there is an OVERLAPPED, or if the count equals the size of the header, read again after the call.
#include <stdio.h>
#include <string.h>
typedef void* HANDLE; typedef unsigned long DWORD;
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned int, DWORD, DWORD*);
#pragma comment(lib, "kernel32.lib")
// the slot of this program's own import table that the function calls through
static void** Slot(const void* function, int size) { const unsigned char* code = (const unsigned char*)function; if (*code == 0xE9) code += 5 + *(const int*)(code + 1); for (int i = 0; i < size - 5; ++i) if (code[i] == 0xFF && code[i + 1] == 0x15) return *(void** const*)(code + i + 2); return 0; }
struct Header { DWORD Size; DWORD rest[13]; };
extern "C" unsigned int __fastcall Function(void* object, int, Header* header, void* signal);
#pragma comment(linker, "/alternatename:@Function@16=?WriteData@CSalKsPin@@QAE_NPAUKSSTREAM_HEADER@@PAU_OVERLAPPED@@@Z")
extern "C" void __cdecl Unused() { CHECK(!"another function of the file"); }
static HANDLE g_object[3]; static Header g_header; static void* g_signal; static int g_calls, g_answer; static DWORD g_size, g_later, g_count;
static int __stdcall Control(HANDLE device, DWORD code, void* in, DWORD inSize, void* out, DWORD outSize, DWORD* returned, void* signal)
{
    ++g_calls; CHECK(device == g_object[1] && code == 0x002F8013 && !in && !inSize && out == &g_header && outSize == g_size && signal == g_signal && returned != 0);
    g_header.Size = g_later; *returned = g_count; return g_answer;
}
int main()
{
    void** slot = Slot((const void*)Function, 72); DWORD old; CHECK(slot != 0);
    if (slot) { CHECK(VirtualProtect(slot, 4, 4, &old)); void* real = *slot; *slot = (void*)Control; static const int answers[] = { 0, 1, -1 }; static int overlapped[5];
        for (int a = 0; a < 3; ++a) for (int s = 0; s < 2; ++s) for (g_count = 0; g_count < 4; ++g_count) for (g_later = 0; g_later < 4; ++g_later) for (g_size = 1; g_size < 4; ++g_size) {
            g_object[0] = (HANDLE)0x11; g_object[1] = (HANDLE)(0x22 + a); g_object[2] = (HANDLE)0x33; g_answer = answers[a]; g_signal = s ? overlapped : 0; g_header.Size = g_size; g_calls = 0;
            unsigned int want = !g_answer && (s || g_count == g_later);
            CHECK((Function(g_object, 0, &g_header, g_signal) & 0xFF) == want); CHECK(g_calls == 1 && g_object[0] == (HANDLE)0x11 && g_object[1] == (HANDLE)(0x22 + a) && g_object[2] == (HANDLE)0x33);
        }
        *slot = real; }
    printf(g_fails ? "00c5e000_TEST FAIL\n" : "00c5e000_TEST PASS\n");
    return g_fails ? 1 : 0;
}
