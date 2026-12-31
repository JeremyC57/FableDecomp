// Behaviour test for 0x00C59D40 CSalBaseVoice::CalcLinearDelta: links the row's object. The step per frame is the distance over the frames of TimeToFrames, and the whole distance for zero frames.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?TimeToFrames@CSalBaseVoice@@KAHM@Z=_Frames")
#pragma comment(linker, "/alternatename:_DeltaRow=?CalcLinearDelta@CSalBaseVoice@@KAMMMM@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
extern "C" float __cdecl DeltaRow(float from, float to, float seconds);
static float g_seconds; static int g_frames, g_calls;
extern "C" int __cdecl Frames(float seconds) { WANT(seconds == g_seconds); ++g_calls; return g_frames; }
static float Delta(float from, float to, float seconds, int frames) { g_seconds = seconds; g_frames = frames; g_calls = 0; float d = DeltaRow(from, to, seconds); WANT(g_calls == 1); return d; }
int main()
{
    WANT(Delta(0.0f, 1.0f, 3.0f, 4) == 0.25f);           // a rise over four frames
    WANT(Delta(1.0f, 0.5f, 0.75f, 8) == -0.0625f);       // a fall over eight
    WANT(Delta(0.25f, 1.0f, 5.0f, 1) == 0.75f);          // one frame
    WANT(Delta(0.25f, 1.0f, 7.0f, 0) == 0.75f);          // no frame: the whole distance
    WANT(Delta(2.0f, 2.0f, 7.0f, 0) == 0.0f && Delta(2.0f, 2.0f, 7.0f, 3) == 0.0f);
    printf(g_bad ? "00c59d40_TEST FAIL\n" : "00c59d40_TEST PASS\n");
    return g_bad ? 1 : 0;
}
