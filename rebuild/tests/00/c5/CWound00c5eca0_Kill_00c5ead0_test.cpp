// Behaviour test for 0x00C5EAD0: CSalOutputKS::ReleaseBuffer()
// It links the row's own object. Expected from the code of Fable.exe: with an open pin (+10h) the pin is paused and stopped (SetProperty, connection state 2 and 0), the terminate event
// (+30h) is set, the notify thread (+38h) is waited for, then thread, event and pin are closed; in every case the frame count (+24h) is 0, each event of the table (+18h) is closed,
// and the event table, the packet headers (+14h) and the buffer (+1Ch) are given back in this order. The handles, the event and the thread are real ones.
typedef void* HANDLE; typedef unsigned long DWORD;
struct GUID { unsigned long Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern "C" {
__declspec(dllimport) int __stdcall GetHandleInformation(HANDLE, DWORD*);
__declspec(dllimport) int __stdcall CloseHandle(HANDLE);
__declspec(dllimport) HANDLE __stdcall CreateEventA(void*, int, int, const char*);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE, DWORD);
__declspec(dllimport) HANDLE __stdcall CreateThread(void*, DWORD, DWORD (__stdcall*)(void*), void*, DWORD, DWORD*);
__declspec(dllimport) void __stdcall Sleep(DWORD);
}
#pragma comment(lib, "kernel32.lib")
#include <stdio.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static bool IsOpen(HANDLE h) { DWORD flags; return GetHandleInformation(h, &flags) != 0; }
extern "C" void __fastcall Function(void* object);
#pragma comment(linker, "/alternatename:@Function@4=?ReleaseBuffer@CSalOutputKS@@UAEXXZ")
static char g_object[0x60], g_log[256]; static HANDLE g_pin, g_event, g_thread; static bool g_ended; static bool g_threadRuns;
extern "C" int __fastcall SetProperty(void* pin, void*, const GUID& set, unsigned long id, const long* state, unsigned long size)
{
    static const GUID connection = { 0x1d58c920, 0xac9b, 0x11cf, { 0xa5, 0xd6, 0x28, 0xdb, 0x04, 0xc1, 0x00, 0x00 } };
    CHECK(pin == g_object + 0xC && !memcmp(&set, &connection, sizeof connection) && id == 0 && size == 4 && IsOpen(g_pin) && WaitForSingleObject(g_event, 0) == 0x102);
    char b[16]; sprintf(b, "state%d ", (int)*state); strcat(g_log, b); return 1;
}
#pragma comment(linker, "/alternatename:?SetProperty@CSalKsPin@@QAE_NABU_GUID@@KPAXK@Z=@SetProperty@24")
extern "C" void __cdecl CodaFree(void* p) { char b[16]; sprintf(b, "free%d ", (int)p); strcat(g_log, b); if (g_threadRuns) CHECK(g_ended && !IsOpen(g_thread) && !IsOpen(g_event) && !IsOpen(g_pin)); }
static DWORD __stdcall Notify(void*) { WaitForSingleObject(g_event, 0xFFFFFFFF); Sleep(20); g_ended = true; return 0; }
static HANDLE g_table[3];
int main()
{
    // pin 0: closed, 1: open, 2: open with a thread; frames -1: no event table; parts: packet headers and buffer
    for (int pin = 0; pin < 3; ++pin) for (int frames = -1; frames < 4; ++frames) for (int parts = 0; parts < 4; ++parts) {
        char want[sizeof g_object], text[256] = ""; DWORD id; HANDLE made[3]; int k; memset(g_object, 0x5A, sizeof g_object); g_log[0] = 0; g_ended = false; g_threadRuns = pin == 2;
        g_pin = pin ? CreateEventA(0, 1, 0, 0) : (HANDLE)-1; g_event = pin ? CreateEventA(0, 1, 0, 0) : 0; g_thread = pin == 2 ? CreateThread(0, 0, Notify, 0, 0, &id) : 0;
        for (k = 0; k < 3; ++k) made[k] = g_table[k] = CreateEventA(0, 1, 0, 0);
        At<HANDLE>(g_object, 0x10) = g_pin; At<HANDLE>(g_object, 0x30) = g_event; At<HANDLE>(g_object, 0x38) = g_thread; At<unsigned int>(g_object, 0x20) = frames < 0 ? 3 : frames;
        At<void*>(g_object, 0x18) = frames < 0 ? 0 : g_table; At<int>(g_object, 0x14) = parts & 1 ? 11 : 0; At<int>(g_object, 0x1C) = parts & 2 ? 22 : 0;
        memcpy(want, g_object, sizeof want); At<int>(want, 0x24) = At<int>(want, 0x18) = At<int>(want, 0x14) = At<int>(want, 0x1C) = 0;
        if (pin) { strcat(text, "state2 state0 "); At<HANDLE>(want, 0x10) = (HANDLE)-1; At<HANDLE>(want, 0x30) = 0; At<HANDLE>(want, 0x38) = 0; }
        if (frames >= 0) sprintf(text + strlen(text), "free%d ", (int)g_table); if (parts & 1) strcat(text, "free11 "); if (parts & 2) strcat(text, "free22 ");
        Function(g_object); CHECK(!strcmp(g_log, text)); CHECK(!memcmp(g_object, want, sizeof want));
        if (pin) CHECK(!IsOpen(g_pin) && !IsOpen(g_event)); if (pin == 2) CHECK(g_ended && !IsOpen(g_thread));
        for (k = 0; k < 3; ++k) { CHECK(IsOpen(made[k]) == (k >= frames)); if (IsOpen(made[k])) CloseHandle(made[k]); }
    }
    printf(g_fails ? "00c5ead0_TEST FAIL\n" : "00c5ead0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
