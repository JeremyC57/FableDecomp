// CSalOpenAL::FindDefaultAudioDevice(char* name) -- the OpenAL device whose name starts with the name of Windows' preferred wave-out device
// Leaf: ?FindDefaultAudioDevice@CSalOpenAL@@AAE_NPAD@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C55DA0.
// Name: GameCODA SDK 2.10 CODAApi.lib SalOpenAL.obj ?FindDefaultAudioDevice@CSalOpenAL@@AAEPADPA_N@Z (the same callees and strings); retail's returns bool and fills the caller's buffer (LoadDLL 0x00C565F0 tests al and passes the buffer on).
// Naming (GEN5, 2026-12-22, kit GEN_SDK_5): the self was ?GetPreferredDeviceName@CAudioContext@@QAE_NPAD@Z.
// Retail-asm: 0x00C55DB4 `pushad` and 0x00C55DDA `popad` bracket the two winmm calls (registers saved around the driver
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared libpk/SaveAllRegisters.h (byte-matching path + FABLE_PORTABLE twin);
//   the row has no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family PUSHAD.
//   query): VC7.1 never emits pusha/popa from C or C++, so the original had `inline-asm pushad` / `inline-asm popad` statements;
//   everything else is compiler-emitted (the asm also forces the ebp frame and keeps the named bool in its frame byte).
#define FABLE_RETAIL_CSALOPENAL_LOAD_DLL
#define FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "engine/CSalOpenAL.h"
#include "libpk/SaveAllRegisters.h"
typedef unsigned int size_t;
extern "C" size_t __cdecl strlen(const char* s);
#pragma intrinsic(strlen)
extern "C" int __cdecl strncmp(const char* a, const char* b, size_t count);       // 0x00BFEAF8
extern "C" char* __cdecl strncpy(char* dest, const char* source, size_t count);   // 0x00BFE9C2

struct WAVEOUTCAPSA {                                   // mmsystem.h, 0x34 bytes
    unsigned short wMid;
    unsigned short wPid;
    unsigned int   vDriverVersion;
    char           szPname[32];
    unsigned long  dwFormats;
    unsigned short wChannels;
    unsigned short wReserved1;
    unsigned long  dwSupport;
};
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutMessage(void* hwo, unsigned int msg, unsigned long dw1, unsigned long dw2);   // IAT 0x0144049C
extern "C" __declspec(dllimport) unsigned int __stdcall waveOutGetDevCapsA(unsigned int deviceId, WAVEOUTCAPSA* caps, unsigned int size);  // IAT 0x014404A0
#define WAVE_MAPPER ((void*)-1)
#define DRVM_MAPPER_PREFERRED_GET 0x2015
#define ALC_DEFAULT_DEVICE_SPECIFIER 0x1004

bool CSalOpenAL::FindDefaultAudioDevice(char* name)
{
    unsigned long flags;
    unsigned int deviceId;
    WAVEOUTCAPSA caps;
    LIBPK_SAVE_ALL_REGISTERS();
    waveOutMessage(WAVE_MAPPER, DRVM_MAPPER_PREFERRED_GET, (unsigned long)&deviceId, (unsigned long)&flags);
    waveOutGetDevCapsA(deviceId, &caps, sizeof(caps));
    LIBPK_RESTORE_ALL_REGISTERS();

    const char* devices = (const char*)GetALCString(ALC_DEFAULT_DEVICE_SPECIFIER);
    bool enumeration = IsALCExtensionPresent("ALC_ENUMERATION_EXT");
    if (enumeration) {
        while (devices) {
            if (strncmp(devices, caps.szPname, 255) == 0)
                break;
            devices += strlen(devices);
            if (*devices == 0) {
                if (devices[1] == 0)
                    devices = 0;
                else
                    ++devices;
            }
        }
        if (!devices)
            return false;
    } else if (!devices || strncmp(devices, caps.szPname, 255) != 0)
        return false;
    strncpy(name, devices, 0x103);
    name[0x103] = 0;
    return true;
}
