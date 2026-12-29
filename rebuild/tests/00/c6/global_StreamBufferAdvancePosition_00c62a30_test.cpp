// Behaviour test for 0x00C62A30: C16BitSamplePtr::Advance(frames)
// One, two and six channels, also backwards; the channel count stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self, void*, long frames);
#pragma comment(linker, "/alternatename:@Function@12=?Advance@C16BitSamplePtr@@QAEXJ@Z")
int main()
{
    static short samples[100]; for (long channels = 1; channels < 7; ++channels) for (long frames = -3; frames < 4; ++frames) { long cursor[2]; cursor[0] = (long)(samples + 50); cursor[1] = channels; Function(cursor, 0, frames); CHECK(cursor[0] == (long)(samples + 50 + channels * frames) && cursor[1] == channels); }
    printf(g_fails ? "00c62a30_TEST FAIL\n" : "STREAM_BUFFER_ADVANCE_PASS\n");
    return g_fails ? 1 : 0;
}
