// Links the row's object: CDeferredCommand::CDeferredCommand(queue, outer, phr, executor, time, iid, method, flags, args ...). Holds everything as told, the time in units of 100 ns, the result E_ABORT; asks the executor for the interface, loads the type
// information of the Quartz library (registered, else "control.tlb"), gives both back and hands itself to the queue; the first failure goes to *phr. A put (flags 4) names its one argument DISPID_PROPERTYPUT. When something throws, the
// parts built so far are taken down: the type information is given back, the arguments at +0x34 and the base are destroyed (the three clean-up parts of the object). The game interface, the things, the strings and the
// thread's end question are the test's: every call is written down as text and answered by chance, the thread ends at each question in turn. The same story told by the test (Told) must give the same text, and no string or thing may be
// left over.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
#include <cwchar>
struct GUID { unsigned long a; unsigned short b, c; unsigned char d[8]; }; typedef void* HMODULE; extern "C" __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*); extern "C" __declspec(dllimport) void __stdcall SetLastError(unsigned long);
static char g_log[2048]; static int g_said = 0; static void Say(const char* form, ...) { va_list a; va_start(a, form); g_said += std::vsprintf(g_log + g_said, form, a); va_end(a); g_log[g_said++] = ' '; g_log[g_said] = 0; }
struct Face { const void* const* Table; int Kind; }; struct Command { const void* Table; unsigned long a[2]; const void* Second; Face* Queue; Face* Exec; __int64 Time; const void* Iid; long Method; short Flags, b; const void* Result; int Stream; const void* Args; long* Named; unsigned long Count, NamedCount, Id; Face* Info; long HResult; unsigned long After; };
static Command g_command; static Face g_queue, g_exec, g_other, g_lib, g_info; static GUID g_iid; static int g_args = 0, g_result = 0; static long g_hr = 0;
static long g_ask = 0, g_reg = 0, g_load = 0, g_of = 0, g_put = 0; static int g_module = 0, g_throw = 0;
static void MaybeThrow(int place) { if (g_throw == place) throw place; }
static long __stdcall Release(Face* self) { Say("release%d", self->Kind); return 0; } static long __stdcall AddRef(Face* self) { Say("addref%d", self->Kind); MaybeThrow(3); return 0; }
static long __stdcall Ask(Face* self, const GUID* iid, Face** to) { CHECK(self == &g_exec && iid == &g_iid); Say("ask"); MaybeThrow(2); *to = &g_other; return g_ask; }
static long __stdcall InfoOf(Face* self, const GUID* iid, Face** to) { CHECK(self == &g_lib && iid == &g_iid && to == &g_command.Info); Say("info"); if (g_of >= 0) *to = &g_info; return g_of; }
static long __fastcall Insert(Face* self, int, Command* command) { CHECK(self == &g_queue && command == &g_command); Say("insert"); MaybeThrow(4); return g_put; }
static long __stdcall Wrong() { CHECK(!"another slot"); return 0; }
static const void* const g_table[7] = { (void*)Ask, (void*)AddRef, (void*)Release, (void*)Wrong, (void*)Wrong, (void*)Wrong, (void*)InfoOf }; static const void* const g_queue_table[3] = { (void*)Wrong, (void*)Wrong, (void*)Insert };
extern "C" const GUID Library = { 1, 2, 3, { 4, 5, 6, 7, 8, 9, 10, 11 } };
extern "C" long __stdcall RegLib(const GUID* id, unsigned short major, unsigned short minor, unsigned long language, Face** to) { CHECK(id == &Library && major == 1 && minor == 0 && language == 0); Say("registered"); *to = &g_lib; return g_reg; }
extern "C" long __stdcall FileLib(const unsigned short* name, Face** to) { CHECK(std::wcscmp((const wchar_t*)name, L"control.tlb") == 0); Say("file"); *to = &g_lib; return g_load; }
#pragma comment(linker, "/export:LoadRegTypeLib=_RegLib@20")
#pragma comment(linker, "/export:LoadTypeLib=_FileLib@8")
extern "C" HMODULE __cdecl Module() { Say("module"); SetLastError(77); return g_module == 0 ? 0 : g_module == 1 ? GetModuleHandleA(0) : GetModuleHandleA("kernel32.dll"); }
extern "C" void* __fastcall BaseMake(Command* self, int, const wchar_t* name, void* outer) { CHECK(self == &g_command && name == 0 && outer == (void*)0x77); Say("base"); return self; }
extern "C" void __fastcall BaseGone(void* self, int) { Say("~base%d", (int)((char*)self - (char*)&g_command)); }
extern "C" void* __fastcall ArgsMake(const void** self, int, unsigned int n, void* args, long* phr) { CHECK((void*)self == &g_command.Args && args == &g_args && phr == &g_hr && n == 5); Say("args"); MaybeThrow(1); self[0] = args; self[1] = 0; self[2] = (void*)n; self[3] = 0; return self; }
extern "C" void __fastcall ArgsGone(void* self, int) { Say("~args%d", (int)((char*)self - (char*)&g_command)); }
extern "C" void __fastcall DispatchGone(Face** self, int) { CHECK(self == &g_command.Info); if (*self) Release(*self); }
#pragma comment(linker, "/alternatename:_LIBID_QuartzTypeLib=_Library")
#pragma comment(linker, "/alternatename:?LoadOLEAut32@@YAPAUHINSTANCE__@@XZ=_Module")
#pragma comment(linker, "/alternatename:??0CUnknown@@QAE@PBGPAUIUnknown@@@Z=@BaseMake@16")
#pragma comment(linker, "/alternatename:??1CMyBaseObject@@QAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??0CDispParams@@QAE@IPAUtagVARIANT@@PAJ@Z=@ArgsMake@20")
#pragma comment(linker, "/alternatename:??1CDispParams@@QAE@XZ=@ArgsGone@8")
#pragma comment(linker, "/alternatename:??1CBaseDispatch@@QAE@XZ=@DispatchGone@8")
extern "C" const void* const TableA[]; extern "C" const void* const TableB[];
#pragma comment(linker, "/alternatename:_TableA=??_7CDeferredCommand@@6BCUnknown@@@")
#pragma comment(linker, "/alternatename:_TableB=??_7CDeferredCommand@@6BIDeferredCommand@@@")
extern "C" void* __fastcall Row(Command* self, int, Face* queue, void* outer, long* phr, Face* exec, double time, const GUID* iid, long method, short flags, long count, void* args, void* result, short* bad, int stream);
#pragma comment(linker, "/alternatename:@Row@64=??0CDeferredCommand@@QAE@PAVCCmdQueue@@PAUIUnknown@@PAJ1NPAU_GUID@@JFJPAUtagVARIANT@@4PAFH@Z")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
extern "C" unsigned long g_nothing[256]; unsigned long g_nothing[256];
#pragma comment(linker, "/alternatename:?GetHResult@CDeferredCommand@@UAGJPAJ@Z=_Never")
#pragma comment(linker, "/alternatename:?Postpone@CDeferredCommand@@UAGJN@Z=_Never")
#pragma comment(linker, "/alternatename:?Confidence@CDeferredCommand@@UAGJPAJ@Z=_Never")
#pragma comment(linker, "/alternatename:?Cancel@CDeferredCommand@@UAGJXZ=_Never")
#pragma comment(linker, "/alternatename:?NonDelegatingRelease@CUnknown@@UAGKXZ=_Never")
#pragma comment(linker, "/alternatename:?NonDelegatingAddRef@CUnknown@@UAGKXZ=_Never")
#pragma comment(linker, "/alternatename:?NonDelegatingQueryInterface@CDeferredCommand@@UAGJABU_GUID@@PAPAX@Z=_Never")
#pragma comment(linker, "/alternatename:__imp__GetProcAddress@8=_g_nothing")
#pragma comment(linker, "/alternatename:__imp__GetLastError@0=_g_nothing")
static void Run(short flags, double time, const char* log, long hr)
{
    std::memset(&g_command, 0x5A, sizeof(g_command)); g_said = 0; g_log[0] = 0; g_hr = 0x1111; int thrown = 0; bool put = false; g_queue.Table = g_queue_table; g_exec.Table = g_other.Table = g_lib.Table = g_info.Table = g_table; g_exec.Kind = 1; g_other.Kind = 2; g_lib.Kind = 3; g_info.Kind = 4;
    try { CHECK(Row(&g_command, 0, &g_queue, (void*)0x77, &g_hr, &g_exec, time, &g_iid, 1234, flags, 5, &g_args, &g_result, 0, 99) == &g_command); } catch (int n) { thrown = n; }
    CHECK(thrown == g_throw); if (std::strcmp(g_log, log) != 0) { std::printf("%s\n%s\n", g_log, log); ++g_bad; } CHECK(g_hr == hr); if (thrown) return; Command& c = g_command; put = flags == 4 && std::strstr(log, "insert") != 0;
    CHECK(c.Table == TableA && c.Second == TableB && c.a[0] == 0x5A5A5A5A && c.a[1] == 0x5A5A5A5A && c.Queue == &g_queue && c.Exec == &g_exec && c.Time == (__int64)(time * 10000000.0) && c.Iid == &g_iid && c.Method == 1234 && c.Flags == flags && c.b == 0x5A5A && c.Result == &g_result && c.Stream == 99 && c.Args == &g_args && c.Count == 5);
    CHECK(c.Named == (put ? (long*)&c.Id : 0) && c.NamedCount == (put ? 1u : 0u) && c.Id == (put ? 0xFFFFFFFD : 0x5A5A5A5A) && c.HResult == (long)0x80004004 && c.After == 0x5A5A5A5A); CHECK(c.Info == (std::strstr(log, "addref4") ? &g_info : 0));
}
int main()
{
    const long bad = (long)0x80001234; g_module = 1; const char* start = "base args ask release2 module "; static char t[512]; short flags;
    for (flags = 1; flags <= 8; ++flags) { std::sprintf(t, "%s%s", start, "registered info release3 addref4 release4 insert "); Run(flags, flags * 1.75, t, 0x1111); }
    g_reg = 1; Run(4, 300.0, t, 0x1111); g_put = bad; Run(2, 0.5, t, bad); g_put = 1; Run(4, 0.5, t, 0x1111); g_put = 0;
    g_reg = bad; std::sprintf(t, "%s%s", start, "registered file info release3 addref4 release4 insert "); Run(4, 1.0, t, 0x1111); g_load = bad - 1; std::sprintf(t, "%s%s", start, "registered file "); Run(4, 1.0, t, bad - 1); g_load = 0; g_reg = 0;
    g_of = bad + 2; std::sprintf(t, "%s%s", start, "registered info release3 "); Run(4, 1.0, t, bad + 2); g_of = 0; g_ask = bad + 3; Run(4, 1.0, "base args ask ", bad + 3); g_ask = 0;
    g_module = 0; Run(4, 1.0, start, (long)0x8007004D); g_module = 2; Run(4, 1.0, start, (long)0x8007007F); g_module = 1;
    g_throw = 1; Run(4, 1.0, "base args ~base4 ", 0x1111); g_throw = 2; Run(4, 1.0, "base args ask ~args52 ~base4 ", 0x1111); std::sprintf(t, "%s%s", start, "registered info release3 addref4 release4 ~args52 ~base4 "); g_throw = 3; Run(4, 1.0, t, 0x1111);
    std::sprintf(t, "%s%s", start, "registered info release3 addref4 release4 insert release4 ~args52 ~base4 "); g_throw = 4; Run(4, 1.0, t, 0x1111); if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("012171e8_TEST PASS\n");
    return 0;
}
