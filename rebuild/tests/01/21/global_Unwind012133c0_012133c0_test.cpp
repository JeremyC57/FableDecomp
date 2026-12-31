// Behaviour test of 0x00C271F0, the parent of the unwind row 0x012133C0, run on the object of the row: a mono event with a position gets a 3D source, every other a 2D one; start position, envelope, sample record, loop and the order of the calls of the CODA library
#define ROW "012133c0"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
PKCCriticalSection g_soundLock; static int g_depth;
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { Fuse(); CHECK(lock == &g_soundLock); ++g_depth; m_words[0] = 0x4c4f434b; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { CHECK(m_words[0] == 0x4c4f434b); --g_depth; Step("U"); Late(); }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
struct CPhysicalPlayer; struct CCodaPlayback; class CSoundEventSet { public: void AddPlayback(CCodaPlayback*); }; struct CSoundEventManager; struct CStreamBuffer { long GetData(CSoundEventManager*); }; struct CAudioResources { void UpdateSourcePositions(); };
struct CAudioFormat { unsigned long GetBlockAlign(); long HasLoop(); unsigned long GetLoopStart() const; unsigned long GetLoopEnd() const; float GetBytesPerSample(); }; class C3DVector { public: float X, Y, Z; C3DVector SwapYZ() const; };
struct SPlayDesc { long Mode; float at[3]; long relative; float range[2]; float Pan; float least, most; }; struct CSoundEvent; struct SSamplePlaybackPosition { float Fraction; long LoopsRemaining; };
struct CPhysicalPlayer { void Play(CSoundEventManager*, SPlayDesc*, CSoundEvent*, SSamplePlaybackPosition*, float, float); void UpdateManagerTime(CSoundEventManager*); };
static long g_p[12], g_m[0x890 / 4], g_e[0xb4 / 4], g_b[11], g_r[8]; static SPlayDesc g_d; static const int SOURCE = 0x3300; static long g_source; static long g_sample[7]; static float g_env[6], g_gain[2], g_pitch, g_pan, g_pos[3]; static int g_gains; static unsigned long g_cursor; static long g_loop, g_align = 4, g_has;
#define FMT CHECK((void*)this == g_b + 6)
#define SRC CHECK(source == g_source && g_depth == 1)
unsigned long CAudioFormat::GetBlockAlign() { Fuse(); FMT; Step("a"); return g_align; } long CAudioFormat::HasLoop() { Fuse(); FMT; Step("h"); return g_has; } unsigned long CAudioFormat::GetLoopStart() const { FMT; return 100; } unsigned long CAudioFormat::GetLoopEnd() const { FMT; return 901; } float CAudioFormat::GetBytesPerSample() { FMT; return 1.5f; }
C3DVector C3DVector::SwapYZ() const { Fuse(); CHECK((void*)this == g_d.at); C3DVector v; v.X = X; v.Y = Z; v.Z = Y; Step("w"); return v; } long CStreamBuffer::GetData(CSoundEventManager* m) { Fuse(); CHECK((void*)this == g_b && (void*)m == g_m); Step("d"); return 0x4242; } void CAudioResources::UpdateSourcePositions() { Fuse(); CHECK((void*)this == g_r); Step("u"); }
void CSoundEventSet::AddPlayback(CCodaPlayback* p) { CHECK((void*)this == g_m + 11 && (void*)p == g_p && ((bool*)g_p)[0x26] == false && ((bool*)g_p)[0x27] == false); Step("A"); } void CPhysicalPlayer::UpdateManagerTime(CSoundEventManager* m) { Fuse(); CHECK((void*)this == g_p && (void*)m == g_m); Step("t"); } float __stdcall FullRange(long, long, long, long) { return 1.0f; }
static double __cdecl Ceil(double x) { Fuse(); CHECK(x == 1.5); Step("^"); return 2.0; } typedef float (__stdcall* RANGE)(long, long, long, long);
extern "C" { double (__cdecl* _imp__ceil)(double) = Ceil;
long __stdcall CODA_3DSourceCreate(unsigned int caps) { Fuse(); CHECK(caps == 0x100813); Step("3"); Throw(); return g_source = SOURCE + 3; } long __stdcall CODA_2DSourceCreate(unsigned int caps) { Fuse(); CHECK(caps == 0x10813); Step("2"); return g_source = SOURCE + 2; }
void __stdcall CODA_SourceSetLevelEnvelope(long source, const float* e) { Fuse(); SRC; memcpy(g_env, e, sizeof g_env); Step("e"); } long __stdcall CODA_BufferCreate(const long* record) { Fuse(); memcpy(g_sample, record, sizeof g_sample); Step("b"); return 0x5a3e; } void __stdcall CODA_3DSourceSetPosition(long source, const float* at) { Fuse(); SRC; memcpy(g_pos, at, sizeof g_pos); Step("p"); }
void __stdcall CODA_3DSourceSetDistanceCallback(long source, RANGE f, long zero) { Fuse(); SRC; CHECK(f == FullRange && !zero); Step("r"); } void __stdcall CODA_2DSourceSetPan(long source, float pan) { Fuse(); SRC; g_pan = pan; Step("n"); } void __stdcall CODA_SourceSetGain(long source, float gain) { Fuse(); SRC; g_gain[g_gains++ & 1] = gain; Step("g"); } void __stdcall CODA_SourceSetPitch(long source, float pitch) { Fuse(); SRC; g_pitch = pitch; Step("i"); }
int __stdcall CODA_SourceSetBuffer(long source, long sample) { Fuse(); SRC; CHECK(sample == 0x5a3e); Step("s"); return 1; } void __stdcall CODA_SourceSetPlayCursor(long source, unsigned long at) { Fuse(); SRC; g_cursor = at; Step("c"); } long __stdcall CODA_SourcePlay(long source, long looping) { Fuse(); SRC; g_loop = looping; Step("P"); return 0; } }
static void Set(long mode, unsigned short channels, unsigned short codec, long has) { memset(g_p, 0x55, sizeof g_p); memset(g_sample, 0x55, sizeof g_sample); g_d.Mode = mode; g_d.at[0] = 1.0f; g_d.at[1] = 2.0f; g_d.at[2] = 3.0f; g_d.Pan = 9.0f; g_b[6] = 1000; ((unsigned short*)g_b)[18] = channels; ((unsigned short*)g_b)[19] = codec; g_b[10] = 22050; g_has = has; g_gains = 0; g_loop = -5; g_cursor = 77; }
static void Run(float fraction, long loops, float pitch, float gain) { SSamplePlaybackPosition at = { fraction, loops }; Dirty((CPhysicalPlayer*)g_p)->Play((CSoundEventManager*)g_m, &g_d, (CSoundEvent*)g_e, &at, pitch, gain); }
#define KEPT(loops, point, armed, looping, is3d) CHECK(g_p[1] == (long)g_e && g_p[2] == 0x5a3e && g_p[3] == g_source && g_p[4] == loops && g_p[5] == point && g_p[6] == armed && g_p[7] == 7 && g_p[8] == 1000 && ((char*)g_p)[0x24] == looping && ((char*)g_p)[0x25] == is3d && !((char*)g_p)[0x26] && !((char*)g_p)[0x27] && g_p[0] == 0x55555555 && g_p[10] == 0x55555555 && !g_depth)
#define RECORD(type, channels, from, to) CHECK(g_sample[0] == type && g_sample[1] == channels && g_sample[2] == 22050 && g_sample[3] == 1000 && g_sample[4] == from && g_sample[5] == to && g_sample[6] == 0x4242)
#define ENVELOPE(attack) CHECK(g_env[0] == 0.0f && g_env[1] == attack && g_env[2] == 0.0f && g_env[3] == 0.0f && g_env[4] == 1.0f && g_env[5] == 0.25f)
int main()
{
    g_e[5] = 7; g_e[41] = (long)g_b; g_m[0x7bc / 4] = (long)g_r; *(float*)(g_m + 0x7c0 / 4) = 0.5f; *(float*)(g_m + 0x7d0 / 4) = 500.0f; *(float*)(g_m + 0x7d4 / 4) = 250.0f;
    // mono with a position, two loops over the loop of the format, from the start
    Set(1, 1, 1, 1); Run(0.0f, 2, 1.25f, 0.75f); ORDER("L3aeh^dbAwprtgiscuPgU"); KEPT(2, 499, 1, 1, 1); RECORD(8, 1, 100, 899); ENVELOPE(0.0f); CHECK(g_pos[0] == 1.0f && g_pos[1] == 3.0f && g_pos[2] == 2.0f && g_gain[0] == 0.0f && g_gain[1] == 0.75f && g_pitch == 1.25f && !g_cursor && g_loop == 1);
    // stereo with a position: a 2D source without position and pan; no loop; the start is rounded down to a block; the gain of the manager
    Set(9, 2, 0, 1); Run(0.3335f, 0, 1.0f, 0.75f); ORDER("L2aedbAtgiscuPgU"); KEPT(0, 1000, 0, 0, 0); RECORD(1, 2, 0, 0); ENVELOPE(0.5f); CHECK(g_gain[1] == 0.375f && g_cursor == 332 && g_loop == 0);
    // no position: the pan; for ever, the format has no loop: half the length; another codec leaves the type alone
    Set(0, 1, 0, 0); Run(0.5f, -1, 1.0f, 1.0f); ORDER("L2aehdbAntgiscuPgU"); KEPT(-1, 500, 1, 1, 0); RECORD(1, 1, 0, 0); CHECK(g_pan == 9.0f && g_gain[1] == 0.5f && g_cursor == 500 && g_loop == 1); Set(0, 1, 2, 0); Run(0.0f, 0, 1.0f, 1.0f); CHECK(g_sample[0] != 1 && g_sample[0] != 8 && g_sample[1] == 1); g_log[0] = 0;
    // at the end or behind it nothing starts; a length above 2^31 is a positive number
    Set(1, 1, 0, 0); Run(1.0f, 0, 1.0f, 1.0f); ORDER("L3aedbAU"); CHECK(g_gains == 0 && g_cursor == 77 && !g_depth); Set(0, 1, 0, 0); g_b[6] = 0x80000000; Run(0.25f, 0, 1.0f, 1.0f); CHECK(g_cursor == 0x20000000 && g_p[8] == 0x80000000 && g_p[5] == 0x80000000); g_log[0] = 0;
    Set(1, 1, 0, 0); UNW(Run(0.0f, 0, 1.0f, 1.0f), "L3U"); CHECK(!g_depth);
    SWEEP(Run(0.0f, 0, 1.0f, 1.0f), !g_depth, 40); LATE(Run(0.0f, 0, 1.0f, 1.0f), !g_depth);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("012133c0_TEST FAIL\n"); return 1; }
    printf("012133c0_TEST PASS\n");
    return 0;
}
