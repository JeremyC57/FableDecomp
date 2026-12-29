// Behaviour test for 0x00C62790: CPKDecompressedStream::Read(destination, frames)
// No decoder, an error before, finished, no frames; whole and short reads, no more loops, counted and endless loops, a failed rewind, a failed decode, a decoder that throws. Position, loops, end mark, the cursor and its end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" long __fastcall Function(void* self, void*, long* destination, unsigned long frames);
#pragma comment(linker, "/alternatename:@Function@16=?Read@CPKDecompressedStream@@QAEJPAVC16BitSamplePtr@@K@Z")
static void __cdecl Wrong() { printf("a slot that nobody asks for\n"); exit(1); }
static void* g_table[40]; static void* TableWith(int slot, void* function) { for (int i = 0; i < 40; ++i) if (!g_table[i]) g_table[i] = (void*)Wrong; g_table[slot] = function; return g_table; }
static char g_stream[0x14]; static void* g_decoder; static short g_samples[8]; static long g_script[8], g_asked[8]; static int g_step, g_seek, g_throw, g_ended; static long g_cursor;
extern "C" long __fastcall Decode(void* self, void*, long* cursor, long frames) { CHECK(self == &g_decoder && cursor[0] == g_cursor && cursor[1] == 2 && frames == g_asked[g_step]); Log("decode"); if (g_throw) throw 5; return g_script[g_step++]; }
extern "C" long __fastcall Seek(void* self, void*, long position, int exact) { CHECK(self == &g_decoder && position == 0 && (exact & 0xFF) == 1); Log("seek"); return g_seek; }
extern "C" void __fastcall Advance(long* self, void*, long frames) { self[0] += 4 * frames; g_cursor = self[0]; Log("advance"); }
extern "C" void __fastcall End(void* self) { ++g_ended; }
#pragma comment(linker, "/alternatename:?Advance@C16BitSamplePtr@@QAEXJ@Z=@Advance@12")
#pragma comment(linker, "/alternatename:??1C16BitSamplePtr@@QAE@XZ=@End@4")
static long Run(long frames, long loops, long position, bool finished, int seek, long a0, long s0, long a1, long s1, long a2, long s2)
{
    long destination[2]; destination[0] = (long)g_samples; destination[1] = 2; g_cursor = destination[0]; g_step = g_ended = 0; g_seek = seek; g_asked[0] = a0; g_script[0] = s0; g_asked[1] = a1; g_script[1] = s1; g_asked[2] = a2; g_script[2] = s2;
    At<void*>(g_stream, 4) = &g_decoder; At<long>(g_stream, 8) = position; At<long>(g_stream, 0xc) = loops; At<bool>(g_stream, 0x10) = finished; long read = Function(g_stream, 0, destination, frames); CHECK(destination[0] == (long)g_samples && destination[1] == 2); return read;
}
static void After(long position, long loops, bool finished, int ended) { CHECK(At<long>(g_stream, 8) == position && At<long>(g_stream, 0xc) == loops && At<bool>(g_stream, 0x10) == finished && g_ended == ended); }
int main()
{
    TableWith(2, (void*)Seek); g_decoder = TableWith(3, (void*)Decode); CHECK(Function(g_stream, 0, 0, 5) == -1);
    CHECK(Run(10, 0, -1, false, 0, 0, 0, 0, 0, 0, 0) == -1); EXPECT(""); After(-1, 0, false, 0); CHECK(Run(10, 0, 5, true, 0, 0, 0, 0, 0, 0, 0) == 0); EXPECT(""); After(5, 0, true, 0); CHECK(Run(0, 3, 5, false, 0, 0, 0, 0, 0, 0, 0) == 0); EXPECT(""); After(5, 3, false, 1);
    CHECK(Run(10, 0, 5, false, 0, 10, 10, 0, 0, 0, 0) == 10); EXPECT("decode advance "); After(15, 0, false, 1); CHECK(Run(10, 0, 5, false, 0, 10, 4, 0, 0, 0, 0) == 4); EXPECT("decode advance "); After(9, 0, true, 1); CHECK(Run(10, 0, 5, false, 0, 10, 0, 0, 0, 0, 0) == 0); EXPECT("decode "); After(5, 0, true, 1);
    CHECK(Run(10, 2, 5, false, 0, 10, 4, 6, 3, 3, 3) == 10); EXPECT("decode advance seek decode advance seek decode advance "); After(3, 0, false, 1); CHECK(Run(10, -1, 5, false, 1, 10, 4, 6, 0, 6, 6) == 10); EXPECT("decode advance seek decode seek decode advance "); After(7, -1, false, 1);
    CHECK(Run(10, 2, 5, false, -3, 10, 4, 0, 0, 0, 0) == -1); EXPECT("decode advance seek "); After(-3, 2, false, 1); CHECK(Run(10, 2, 5, false, 0, 10, 4, 6, -9, 0, 0) == -1); EXPECT("decode advance seek decode "); After(-1, 1, false, 1);
    g_throw = 1; int caught = 0; try { Run(10, 0, 5, false, 0, 10, 0, 0, 0, 0, 0); } catch (int value) { caught = value; } CHECK(caught == 5 && g_ended == 1); EXPECT("decode ");                 // the unwind function ends the cursor
    printf(g_fails ? "00c62790_TEST FAIL\n" : "00c62790_TEST PASS\n");
    return g_fails ? 1 : 0;
}
