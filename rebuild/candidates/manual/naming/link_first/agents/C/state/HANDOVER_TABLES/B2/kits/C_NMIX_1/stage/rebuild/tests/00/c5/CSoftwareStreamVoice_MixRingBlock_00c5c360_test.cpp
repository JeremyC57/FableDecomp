// Behaviour test for 0x00C5C360: CSoftwareStreamVoice::MixRingBlock() -- mixes the block at the read position of the ring at the levels of the voice
// One, two, four, five and six channels, steady and with new levels pending: which function of the mixer runs, its source, the levels it sees, the steps (rounded towards 0), the levels afterwards.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?MixRingBlock@CSoftwareStreamVoice@@QAEXXZ")
extern "C" { char g_sal[0x1D8]; void* g_salPointer = g_sal; }
#pragma comment(linker, "/alternatename:?g_pSal@@3PAVCSalPlatform@@A=_g_salPointer")
static char g_self[0x250], g_mixer[4], g_data[16]; static const unsigned short g_old[6] = { 0, 0x7FFF, 1000, 1127, 0xFFFF, 5 }, g_new[6] = { 0x7FFF, 0, 1127, 1000, 5, 0xFFFF };
static void Note(const char* what, void* mixer, const short* source, const unsigned short* levels, const short* steps)
{
    CHECK(mixer == g_mixer && (const char*)source == g_data + 5 * 0x100 && (const char*)levels == g_self + 0x22A && !memcmp(levels, g_old, 12) && !At<bool>(g_self, 0x228));
    if (steps) for (int i = 0; i < 6; ++i) CHECK(steps[i] == (short)((g_new[i] - g_old[i]) / 128)); Log(what);
}
extern "C" void __fastcall MixFrameMono(void* mixer, void*, const short* source, const unsigned short* levels) { Note("MixFrameMono", mixer, source, levels, 0); }
#pragma comment(linker, "/alternatename:?MixFrameMono@CSalMixer@@QAEXPBFQBG@Z=@MixFrameMono@16")
extern "C" void __fastcall MixFrameMonoFade(void* mixer, void*, const short* source, const unsigned short* levels, const short* steps) { Note("MixFrameMonoFade", mixer, source, levels, steps); }
#pragma comment(linker, "/alternatename:?MixFrameMonoFade@CSalMixer@@QAEXPBFQBGQBF@Z=@MixFrameMonoFade@20")
extern "C" void __fastcall MixFrameDiscreteStereo(void* mixer, void*, const short* source, const unsigned short* levels) { Note("MixFrameDiscreteStereo", mixer, source, levels, 0); }
#pragma comment(linker, "/alternatename:?MixFrameDiscreteStereo@CSalMixer@@QAEXPBFQBG@Z=@MixFrameDiscreteStereo@16")
extern "C" void __fastcall MixFrameDiscreteStereoFade(void* mixer, void*, const short* source, const unsigned short* levels, const short* steps) { Note("MixFrameDiscreteStereoFade", mixer, source, levels, steps); }
#pragma comment(linker, "/alternatename:?MixFrameDiscreteStereoFade@CSalMixer@@QAEXPBFQBGQBF@Z=@MixFrameDiscreteStereoFade@20")
extern "C" void __fastcall MixFrameDiscreteQuad(void* mixer, void*, const short* source, const unsigned short* levels) { Note("MixFrameDiscreteQuad", mixer, source, levels, 0); }
#pragma comment(linker, "/alternatename:?MixFrameDiscreteQuad@CSalMixer@@QAEXPBFQBG@Z=@MixFrameDiscreteQuad@16")
extern "C" void __fastcall MixFrameDiscreteQuadFade(void* mixer, void*, const short* source, const unsigned short* levels, const short* steps) { Note("MixFrameDiscreteQuadFade", mixer, source, levels, steps); }
#pragma comment(linker, "/alternatename:?MixFrameDiscreteQuadFade@CSalMixer@@QAEXPBFQBGQBF@Z=@MixFrameDiscreteQuadFade@20")
extern "C" void __fastcall MixFrameDiscrete5Point1(void* mixer, void*, const short* source, const unsigned short* levels) { Note("MixFrameDiscrete5Point1", mixer, source, levels, 0); }
#pragma comment(linker, "/alternatename:?MixFrameDiscrete5Point1@CSalMixer@@QAEXPBFQBG@Z=@MixFrameDiscrete5Point1@16")
extern "C" void __fastcall MixFrameDiscrete5Point1Fade(void* mixer, void*, const short* source, const unsigned short* levels, const short* steps) { Note("MixFrameDiscrete5Point1Fade", mixer, source, levels, steps); }
#pragma comment(linker, "/alternatename:?MixFrameDiscrete5Point1Fade@CSalMixer@@QAEXPBFQBGQBF@Z=@MixFrameDiscrete5Point1Fade@20")
int main()
{
    At<void*>(g_sal, 0x58) = g_mixer; static const int channels[5] = { 1, 2, 4, 5, 6 }; static const char* names[5] = { "MixFrameMono", "MixFrameDiscreteStereo", "MixFrameDiscreteQuad", "MixFrameDiscrete5Point1", "MixFrameDiscrete5Point1" };
    for (int k = 0; k < 10; ++k) {
        bool pending = (k & 1) != 0; memset(g_self, 0x5A, sizeof g_self); At<int>(g_self, 0x5C) = channels[k / 2]; At<char*>(g_self, 0x1F4) = g_data; At<int>(g_self, 0x1FC) = 0x100; At<int>(g_self, 0x204) = 5; At<bool>(g_self, 0x228) = pending; memcpy(g_self + 0x22A, g_old, 12); memcpy(g_self + 0x236, g_new, 12); Function(g_self);
        char text[64]; strcpy(text, names[k / 2]); strcat(text, pending ? "Fade " : " "); EXPECT(text); CHECK(!At<bool>(g_self, 0x228) && !memcmp(g_self + 0x22A, pending ? g_new : g_old, 12) && !memcmp(g_self + 0x236, g_new, 12));
    }
    printf(g_fails ? "00c5c360_TEST FAIL\n" : "00c5c360_TEST PASS\n");
    return g_fails ? 1 : 0;
}
