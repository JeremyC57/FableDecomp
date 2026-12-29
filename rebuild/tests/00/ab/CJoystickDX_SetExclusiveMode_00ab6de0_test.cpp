// Behaviour test for 0x00AB6DE0 CJoystickDX::SetExclusiveMode(exclusive), linked with the row object.
#include <cstdio>
#include <cstring>
struct DIDEVICEINSTANCEW;
static char g_log[64]; static void* g_new; static long g_words[0xd80 / 4];
#define S(n) virtual long __stdcall n() { std::strcat(g_log, "?"); return 0; }
struct SDevice { S(S0) S(S1) virtual long __stdcall Release() { std::strcat(g_log, "R"); return 0; }
    S(S3) S(S4) S(S5) S(S6) S(S7) virtual long __stdcall Unacquire() { std::strcat(g_log, g_words[0xd38 / 4] ? "U" : "u"); return 0; } };
typedef int (__stdcall* TCallback)(const DIDEVICEINSTANCEW*, void*);
class CJoystickDX { protected: static int __stdcall EnumAndInit(const DIDEVICEINSTANCEW* instance, void* context); friend TCallback Callback();
public: virtual bool SetExclusiveMode(bool exclusive); };                      // the row
int __stdcall CJoystickDX::EnumAndInit(const DIDEVICEINSTANCEW*, void*) { return 0; }   // stub: 0x00AB6B10
TCallback Callback() { return &CJoystickDX::EnumAndInit; }
struct SInput { S(S0) S(S1) S(S2) S(S3)
    virtual long __stdcall EnumDevices(unsigned long kind, TCallback callback, void* ref, unsigned long flags) {
        std::strcat(g_log, kind == 4 && callback == Callback() && ref == g_words && flags == 1 && !g_words[0xd38 / 4] && ((unsigned char*)g_words)[0xd08] == 1 ? "E" : "?"); g_words[0xd38 / 4] = (long)g_new; return 0; } };

int main()
{
    static long manager[0x100 / 4]; SDevice device, second; SInput input; bool ok = true; manager[0x80 / 4] = (long)&input;
    for (int i = 0; i < 8; ++i) {
        std::memset(g_words, 0x55, sizeof g_words); g_words[0xd40 / 4] = (long)manager; g_words[0xd38 / 4] = i & 1 ? (long)&device : 0; g_new = i & 2 ? &second : 0; g_log[0] = 0;
        bool r = ((CJoystickDX*)g_words)->CJoystickDX::SetExclusiveMode((i & 4) != 0);       // the argument is not read
        ok &= r == (g_new != 0) && std::strcmp(g_log, i & 1 ? "URE" : "E") == 0 && ((unsigned char*)g_words)[0xd09] == 0x55 && g_words[0xd3c / 4] == 0x55555555;
    }
    std::printf(ok ? "00ab6de0_TEST PASS\n" : "00ab6de0_TEST FAIL\n");
    return ok ? 0 : 1;
}
