// Behaviour test for 0x00AB6B10: the body verbatim from the row, DirectInput stubbed.
// Checks the success path (every call made in order with the retail property values, the device kept and Acquired set, return 0),
// a failure at each step (device released, return 1, joystick untouched), the buffer-size DI_POLLEDDEVICE acceptance, and the
// Acquire failure clearing Acquired.
#include <stdio.h>
#include <string.h>
static int g_fail = 0;
#define CHECK(c) do { if (!(c)) { g_fail++; printf("FAIL line %d: %s\n", __LINE__, #c); } } while (0)
struct _GUID; struct IUnknown; struct HWND__;
struct DIDEVICEINSTANCEW { unsigned long dwSize; unsigned char guidInstance[16]; };
struct DIDATAFORMAT { unsigned long dwSize; };
static const DIDATAFORMAT c_dfDIJoystick = { 0x18 };
struct DIPROPHEADER { unsigned long dwSize, dwHeaderSize, dwObj, dwHow; };
struct DIPROPDWORD { DIPROPHEADER diph; unsigned long dwData; };
struct DIPROPRANGE { DIPROPHEADER diph; long lMin, lMax; };
#define DIPH_DEVICE   0
#define DIPH_BYOFFSET 1
#define DIPROP_BUFFERSIZE (*(const _GUID*)1)
#define DIPROP_RANGE      (*(const _GUID*)4)
#define DIPROP_DEADZONE   (*(const _GUID*)5)
#define DISCL_EXCLUSIVE  0x00000001
#define DISCL_FOREGROUND 0x00000004
#define DI_OK            0
#define DI_POLLEDDEVICE  2
static int g_step, g_failAt, g_releases; static long g_bufResult; static char g_log[512]; static bool g_bad;
static long Step(const char* name) { strcat(g_log, name); strcat(g_log, " "); ++g_step; return g_step == g_failAt ? -1 : 0; }
struct IDirectInputDevice8W {
    long SetDataFormat(const DIDATAFORMAT* f) { if (f != &c_dfDIJoystick) g_bad = true; return Step("fmt"); }
    long SetCooperativeLevel(HWND__* w, unsigned long fl) { if (w != (HWND__*)0x1234 || fl != 5) g_bad = true; return Step("coop"); }
    long SetProperty(const _GUID& g, const DIPROPHEADER* h) {
        unsigned long id = (unsigned long)&g; char b[32];
        if (h->dwHeaderSize != 16) g_bad = true;
        if (id == 4) { const DIPROPRANGE* r = (const DIPROPRANGE*)h; if (h->dwSize != 24 || h->dwHow != 1 || r->lMin != 0 || r->lMax != 0x10000) g_bad = true; }
        else if (id == 5) { const DIPROPDWORD* d = (const DIPROPDWORD*)h; if (h->dwSize != 20 || h->dwHow != 1 || d->dwData != 2000) g_bad = true; }
        else if (id == 1) { const DIPROPDWORD* d = (const DIPROPDWORD*)h; if (h->dwSize != 20 || h->dwHow != 0 || h->dwObj != 0 || d->dwData != 64) g_bad = true;
                            sprintf(b, "p%lu.%lu", id, h->dwObj); long r = Step(b); return r ? r : g_bufResult; }
        sprintf(b, "p%lu.%lu", id, h->dwObj); return Step(b); }
    long Acquire() { return Step("acq"); }
    unsigned long Release() { ++g_releases; return 0; }
};
static IDirectInputDevice8W g_device;
static const unsigned char* g_guid;
struct IDirectInput8W {
    long CreateDevice(const _GUID& g, IDirectInputDevice8W** d, IUnknown* o) { if ((const unsigned char*)&g != g_guid || o) g_bad = true; *d = &g_device; return Step("create"); }
};
struct CInputManagerDX { IDirectInput8W* DInput; };
struct CSystemManager { HWND__* GetApplicationWinHandle() const { return (HWND__*)0x1234; } };
static CSystemManager g_sm; static CSystemManager* GFGetSystemManager() { return &g_sm; }
struct CJoystickDX {
    IDirectInputDevice8W* DJoystick; bool Acquired; CInputManagerDX* InputManagerDX;
    static int EnumAndInit(const DIDEVICEINSTANCEW* instance, void* context);
};
int CJoystickDX::EnumAndInit(const DIDEVICEINSTANCEW* instance, void* context)
{
    CJoystickDX* joystick = (CJoystickDX*)context;
    IDirectInputDevice8W* device;
    if (joystick->InputManagerDX->DInput->CreateDevice(*(const _GUID*)instance->guidInstance, &device, 0) != 0)
        return 1;
    if (device->SetDataFormat(&c_dfDIJoystick) != 0) {
        device->Release();
        return 1;
    }
    if (device->SetCooperativeLevel(GFGetSystemManager()->GetApplicationWinHandle(), DISCL_EXCLUSIVE | DISCL_FOREGROUND) != 0) {
        device->Release();
        return 1;
    }
    DIPROPRANGE range;
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwObj = 0;
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = 0;
    range.lMax = 0x10000;
    if (device->SetProperty(DIPROP_RANGE, &range.diph) != 0) {
        device->Release();
        return 1;
    }
    range.diph.dwSize = sizeof(DIPROPRANGE);
    range.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    range.diph.dwObj = 4;
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = 0;
    range.lMax = 0x10000;
    if (device->SetProperty(DIPROP_RANGE, &range.diph) != 0) {
        device->Release();
        return 1;
    }
    DIPROPDWORD deadZone;
    deadZone.diph.dwSize = sizeof(DIPROPDWORD);
    deadZone.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    deadZone.diph.dwObj = 0;
    deadZone.diph.dwHow = DIPH_BYOFFSET;
    deadZone.dwData = 2000;
    if (device->SetProperty(DIPROP_DEADZONE, &deadZone.diph) != 0) {
        device->Release();
        return 1;
    }
    deadZone.diph.dwSize = sizeof(DIPROPDWORD);
    deadZone.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    deadZone.diph.dwObj = 4;
    deadZone.diph.dwHow = DIPH_BYOFFSET;
    deadZone.dwData = 2000;
    if (device->SetProperty(DIPROP_DEADZONE, &deadZone.diph) != 0) {
        device->Release();
        return 1;
    }
    DIPROPDWORD buffer;
    buffer.diph.dwSize = sizeof(DIPROPDWORD);
    buffer.diph.dwHeaderSize = sizeof(DIPROPHEADER);
    buffer.diph.dwObj = 0;
    buffer.diph.dwHow = DIPH_DEVICE;
    buffer.dwData = 64;
    long result = device->SetProperty(DIPROP_BUFFERSIZE, &buffer.diph);
    if (result != DI_OK && result != DI_POLLEDDEVICE) {
        device->Release();
        return 1;
    }
    if (device->Acquire() != 0) {
        device->Release();
        joystick->Acquired = false;
        return 1;
    }
    joystick->Acquired = true;
    joystick->DJoystick = device;
    return 0;
}

static int Run(int failAt, long bufResult, CJoystickDX& j)
{
    static IDirectInput8W di; static CInputManagerDX im; static DIDEVICEINSTANCEW inst;
    im.DInput = &di; j.InputManagerDX = &im; j.DJoystick = 0; j.Acquired = (failAt == 9);
    g_step = 0; g_failAt = failAt; g_releases = 0; g_bufResult = bufResult; g_log[0] = 0; g_bad = false; g_guid = inst.guidInstance;
    return CJoystickDX::EnumAndInit(&inst, &j);
}
int main()
{
    CJoystickDX j;
    CHECK(Run(0, 0, j) == 0 && j.DJoystick == &g_device && j.Acquired && g_releases == 0 && !g_bad);
    CHECK(strcmp(g_log, "create fmt coop p4.0 p4.4 p5.0 p5.4 p1.0 acq ") == 0);
    CHECK(Run(1, 0, j) == 1 && g_releases == 0 && j.DJoystick == 0);          // CreateDevice failed: nothing to release
    for (int k = 2; k <= 8; ++k) { CHECK(Run(k, 0, j) == 1 && g_releases == 1 && j.DJoystick == 0); }
    CHECK(Run(0, 2, j) == 0 && j.DJoystick == &g_device);                      // DI_POLLEDDEVICE accepted
    CHECK(Run(0, 1, j) == 1 && g_releases == 1 && j.DJoystick == 0);          // any other result refused
    CHECK(Run(9, 0, j) == 1 && g_releases == 1 && !j.Acquired && j.DJoystick == 0);   // Acquire failed
    puts(g_fail ? "00ab6b10_TEST FAIL" : "00ab6b10_TEST PASS");
    return g_fail ? 1 : 0;
}
