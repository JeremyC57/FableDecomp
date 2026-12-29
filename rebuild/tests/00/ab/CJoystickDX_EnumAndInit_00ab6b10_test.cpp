// Behaviour test for 0x00AB6B10 CJoystickDX::EnumAndInit(instance, context), linked with the row object: the nine calls with their arguments, and each of them failing.
#include <cstdio>
#include <cstring>
struct _GUID { unsigned char Byte[16]; };
struct DIDEVICEINSTANCEW { unsigned long dwSize; _GUID guidInstance; };
struct DIDATAFORMAT { long Word[6]; }; extern "C" const DIDATAFORMAT c_dfDIJoystick = { 0x18, 0x10, 1, 0x50, 44, 0 };
struct HWND__; static char g_window;
static char g_log[1024]; static int g_step, g_fail; static long g_code; static const DIDEVICEINSTANCEW* g_instance;
static long Step() { return g_step++ == g_fail ? g_code : 0; }
struct SDevice {                                                              // IDirectInputDevice8W
    virtual long __stdcall S0() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S1() { std::strcat(g_log, "?"); return 0; }
    virtual unsigned long __stdcall Release() { std::strcat(g_log, "R"); return 0; }
    virtual long __stdcall S3() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S4() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S5() { std::strcat(g_log, "?"); return 0; }
    virtual long __stdcall SetProperty(unsigned long id, const long* p) { char t[96]; std::sprintf(t, "P%lu:%ld,%ld,%ld,%ld,%ld", id, p[0], p[1], p[2], p[3], p[4]); std::strcat(g_log, t); if (id == 4) { std::sprintf(t, ",%ld", p[5]); std::strcat(g_log, t); } std::strcat(g_log, " "); return Step(); }
    virtual long __stdcall Acquire() { std::strcat(g_log, "A"); return Step(); }
    virtual long __stdcall S8() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S9() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S10() { std::strcat(g_log, "?"); return 0; }
    virtual long __stdcall SetDataFormat(const DIDATAFORMAT* f) { std::strcat(g_log, f == &c_dfDIJoystick ? "F " : "?"); return Step(); }
    virtual long __stdcall S12() { std::strcat(g_log, "?"); return 0; }
    virtual long __stdcall SetCooperativeLevel(HWND__* w, unsigned long flags) { std::strcat(g_log, w == (HWND__*)&g_window && flags == 5 ? "W " : "?"); return Step(); }
};
static SDevice g_device;
struct SInput {                                                               // IDirectInput8W
    virtual long __stdcall S0() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S1() { std::strcat(g_log, "?"); return 0; }  virtual long __stdcall S2() { std::strcat(g_log, "?"); return 0; }
    virtual long __stdcall CreateDevice(const _GUID* id, SDevice** device, void* outer) { std::strcat(g_log, id == &g_instance->guidInstance && !outer ? "C " : "?"); long r = Step(); if (!r) *device = &g_device; return r; }
};
class CSystemManager { public: long Word[0x100 / 4]; }; static CSystemManager g_system;
CSystemManager* __fastcall GFGetSystemManager() { return &g_system; }         // stub: 0x009A4EC0
class CJoystickDX { protected: static int __stdcall EnumAndInit(const DIDEVICEINSTANCEW* instance, void* context); friend int Run(void*); };   // the row
int Run(void* joystick) { return CJoystickDX::EnumAndInit(g_instance, joystick); }

int main()
{
    static const char* part[9] = { "C ", "F ", "W ", "P4:24,16,0,1,0,65536 ", "P4:24,16,4,1,0,65536 ", "P5:20,16,0,1,2000 ", "P5:20,16,4,1,2000 ", "P1:20,16,0,0,64 ", "A" };
    static long joystick[0xd80 / 4], manager[0x100 / 4]; static DIDEVICEINSTANCEW instance; SInput input; int old; bool ok = true;
    g_instance = &instance; g_system.Word[0x94 / 4] = (long)&g_window; manager[0x80 / 4] = (long)&input;
    for (int code = 0; code < 3; ++code)
        for (g_fail = 0; g_fail <= 9; ++g_fail) {
            g_code = code == 0 ? 1 : code == 1 ? 2 : -5; g_step = 0; g_log[0] = 0; char want[1024] = "";
            std::memset(joystick, 0x55, sizeof joystick); joystick[0xd40 / 4] = (long)manager; old = joystick[0xd38 / 4];
            bool good = g_fail == 9 || (g_fail == 7 && g_code == 2);          // DI_POLLEDDEVICE for the buffer size is no error
            for (int i = 0; i < 9 && (good || i <= g_fail); ++i) std::strcat(want, part[i]);
            if (!good && g_fail > 0) std::strcat(want, "R");
            int r = Run(joystick);
            ok &= r == (good ? 0 : 1) && std::strcmp(g_log, want) == 0 && joystick[0xd38 / 4] == (good ? (long)&g_device : old);
            ok &= ((unsigned char*)joystick)[0xd3c] == (good ? 1 : g_fail == 8 ? 0 : 0x55) && ((unsigned char*)joystick)[0xd3d] == 0x55;
        }
    std::printf(ok ? "00ab6b10_TEST PASS\n" : "00ab6b10_TEST FAIL\n");
    return ok ? 0 : 1;
}
