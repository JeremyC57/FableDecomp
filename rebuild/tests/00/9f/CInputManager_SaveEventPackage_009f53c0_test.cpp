// Behaviour test for 0x009F53C0 CInputManager::SaveEventPackage(), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct SPackage { char* Events[3]; long TimeStamp; long Checksum[4]; float Mouse[2]; float Joystick[2]; };      // CInputEventPackage, 0x30 bytes
static long g_manager[0x80 / 4];
static char g_copies[4][0x34];                                                   // CInputEvent has 0x34 bytes
static int g_copied = 0, g_saves = 0, g_checksums = 0, g_unevents = 0, g_frees = 0, g_wrong = 0;
static SPackage g_saved;
extern "C" void* __fastcall CopyEvents(char** self, void*, char** other) { ++g_copied; if (other != (char**)(g_manager + 0x10 / 4)) ++g_wrong; self[0] = g_copies[0]; self[1] = self[2] = g_copies[0] + (other[1] - other[0]); return self; }
extern "C" void __fastcall Save(const SPackage* self, void*, void* file) { ++g_saves; g_saved = *self; if (file != g_manager + 0x60 / 4 || g_unevents) ++g_wrong; }
extern "C" unsigned long __fastcall InternalChecksum(void* self) { ++g_checksums; if (self != g_manager || g_copied) ++g_wrong; return 0xC0FFEE; }
extern "C" void __fastcall Unevent(void* self) { if (self != g_copies[g_unevents]) ++g_wrong; ++g_unevents; }
extern "C" void __cdecl free(void* block) { if (block == g_copies[0]) ++g_frees; }
static void __fastcall WrongSlot(void*) { ++g_wrong; }
static void __fastcall MousePos(void*, void*, float* out) { out[0] = 320.5f; out[1] = 240.25f; }                  // CMouse slot 1
static float __fastcall AxisX(void*) { return 0.25f; }                          // CJoystick slot 3
static float __fastcall AxisY(void*) { return -0.75f; }                         // CJoystick slot 4
static void* g_mouse_table[3] = { (void*)WrongSlot, (void*)MousePos, (void*)WrongSlot };
static void* g_joystick_table[6] = { (void*)WrongSlot, (void*)WrongSlot, (void*)WrongSlot, (void*)AxisX, (void*)AxisY, (void*)WrongSlot };
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?SaveEventPackage@CInputManager@@IAEXXZ")
#pragma comment(linker, "/alternatename:??1CInputEvent@@QAE@XZ=@Unevent@4")
#pragma comment(linker, "/alternatename:??0?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAE@ABV01@@Z=@CopyEvents@12")
#pragma comment(linker, "/alternatename:?Save@CInputEventPackage@@QAEXAAVCAFile@@@Z=@Save@12")
#pragma comment(linker, "/alternatename:?CalculateInternalChecksum@CInputManager@@QBEKXZ=@InternalChecksum@4")

#define CHECK(x) if (!(x)) { printf("009f53c0_TEST FAIL: %s\n", #x); return 1; }

static void Run() { g_copied = g_saves = g_checksums = g_unevents = g_frees = 0; Row(g_manager); }

int main()
{
    static char events[3][0x34]; static void* mouse[1] = { g_mouse_table }; static void* joystick[1] = { g_joystick_table };
    void* joysticks[4] = { joystick, 0, 0, 0 };                                  // CCountedPointer<CJoystick>[2]
    g_manager[0x10 / 4] = (long)events[0]; g_manager[0x14 / 4] = (long)(events[0] + sizeof events); g_manager[0x18 / 4] = g_manager[0x14 / 4];
    g_manager[0x24 / 4] = (long)mouse; g_manager[0x2c / 4] = (long)joysticks; g_manager[0x30 / 4] = (long)(joysticks + 4);
    g_manager[0x3c / 4] = 101; g_manager[0x40 / 4] = 102; g_manager[0x44 / 4] = 103; g_manager[0x48 / 4] = 104; g_manager[0x5c / 4] = 777;

    Run();                                                                       // NoStoredEvents is 0
    CHECK(g_copied + g_saves + g_checksums + g_frees == 0 && g_manager[0x48 / 4] == 104);
    g_manager[0x1c / 4] = 3;
    Run();
    CHECK(g_copied == 1 && g_saves == 1 && g_checksums == 1 && g_unevents == 3 && g_frees == 1 && g_wrong == 0);
    CHECK(g_saved.Events[0] == g_copies[0] && g_saved.Events[1] == g_copies[3] && g_saved.TimeStamp == 777);
    CHECK(g_saved.Checksum[0] == 101 && g_saved.Checksum[1] == 102 && g_saved.Checksum[2] == 103 && g_saved.Checksum[3] == 0xC0FFEE && g_manager[0x48 / 4] == 0xC0FFEE);
    CHECK(g_saved.Mouse[0] == 320.5f && g_saved.Mouse[1] == 240.25f && g_saved.Joystick[0] == 0.25f && g_saved.Joystick[1] == -0.75f);
    g_manager[0x24 / 4] = 0; joysticks[0] = 0;                                   // no mouse, no joystick: zero positions
    Run();
    CHECK(g_saves == 1 && g_saved.Mouse[0] == 0.0f && g_saved.Mouse[1] == 0.0f && g_saved.Joystick[0] == 0.0f && g_saved.Joystick[1] == 0.0f && g_wrong == 0);
    printf("009f53c0_TEST PASS\n");
    return 0;
}
