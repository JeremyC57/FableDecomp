// Behaviour test for 0x0042DC94: CNewFrontendGameComponent::Update() -- the message about the controller comes and goes, then the front end gets the time since the last update, at most a tenth of a second
// Every combination of the three answers, times under, at and over the limit.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Update@CNewFrontendGameComponent@@AAEXXZ")
static unsigned char g_component[0xD0], g_ui[0xB0]; static long g_front; static double g_now; static float g_dt; static bool g_gone, g_attract; static int g_clock;
extern "C" double __fastcall GetTime() { Log("time"); return g_clock++ ? 500.0 : g_now; }
extern "C" bool __fastcall Gone(void* self) { CHECK(self == g_component); Log("gone"); return g_gone; }
extern "C" bool __fastcall Attract(void* self) { CHECK(self == &g_front); Log("attract"); return g_attract; }
extern "C" void* __fastcall Instance() { return g_ui; }
extern "C" void __fastcall ShowError(long type) { CHECK(type == 0); Log("show"); }
extern "C" void __fastcall ClearError(void* self) { CHECK(self == g_ui); Log("clear"); }
extern "C" void __fastcall UpdateFront(void* self, void*, float dt) { CHECK(self == &g_front); g_dt = dt; Log("update"); }
#pragma comment(linker, "/alternatename:?GFGetTime@@YINXZ=@GetTime@0")
#pragma comment(linker, "/alternatename:?IsControllerDisconnected@CNewFrontendGameComponent@@AAE_NXZ=@Gone@4")
#pragma comment(linker, "/alternatename:?CanStartAttractMode@CFrontEndManager@NUISystem@@QAE_NXZ=@Attract@4")
#pragma comment(linker, "/alternatename:?GetInstance@CManager@NUISystem@@SIPAV12@XZ=@Instance@0")
#pragma comment(linker, "/alternatename:?ShowErrorMessage@@YIXW4ERRORMESSAGE_TYPE@@@Z=@ShowError@4")
#pragma comment(linker, "/alternatename:?ClearErrorMessage@CManager@NUISystem@@QAEXXZ=@ClearError@4")
#pragma comment(linker, "/alternatename:?Update@CFrontEndManager@NUISystem@@QAEXM@Z=@UpdateFront@12")
int main()
{
    char* const level = Here();
    static const double steps[] = { 0, 0.0625, 0.099, 0.101, 0.125, 7, -1 }; At<void*>(g_component, 0xB4) = &g_front;
    for (int k = 0; k < 8; ++k) for (int s = 0; s < 7; ++s) { g_gone = k & 1; g_attract = (k & 2) != 0; const bool message = (k & 4) != 0; memset(g_ui, message ? 0 : 0xFF, sizeof g_ui); g_ui[0x9C] = message; At<double>(g_component, 0xC0) = 100; g_now = 100 + steps[s]; g_clock = 0; char want[100];
        strcpy(want, "time gone "); if (g_gone) strcat(want, "attract "); if (g_gone && !g_attract) strcat(want, message ? "" : "show "); else if (message) strcat(want, "clear "); strcat(want, "update time ");
        Dirty(); Function(g_component); EXPECT(want); CHECK(g_dt == (steps[s] > 0.1 ? 0.1f : (float)(g_now - 100)) && At<double>(g_component, 0xC0) == 500.0); }
    CHECK(Here() == level);
    printf(g_fails ? "0042dc94_TEST FAIL\n" : "0042dc94_TEST PASS\n");
    return g_fails ? 1 : 0;
}
