// Behaviour test of 0x00636E50, run on the object of the row: a local player: the main input process joins the interface when the player is the main one, then the first mode is entered alone; not local: nothing
#define ROW "00636e50"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static bool g_main, g_leave; static unsigned char* g_local;
static bool __fastcall Add(void* self, int, long target) { Did('i', (long)self, target); if (g_leave) *g_local = 0; return true; }
class CPlayer;
enum EPlayerMode { };
class CPlayer { private: void InitModes(); public: void AddMode(EPlayerMode a0, bool a1); public: bool IsMainPlayer() const;  friend int __cdecl ::main(); };
void CPlayer::AddMode(EPlayerMode a0, bool a1) { Did('a', (long)this, a0, a1); }
bool CPlayer::IsMainPlayer() const { Did('m', (long)this); return g_main; }
static void Stack() { char room[0x400]; memset(room, 0x5A, sizeof room); }
int main()
{
    static long m[0x210 / 4], process[1]; static void* table[2] = { 0, (void*)Add }; CPlayer* p = (CPlayer*)m; long self = (long)m; process[0] = (long)table; m[0x100 / 4] = (long)process; m[0x0c / 4] = 0x77; unsigned char& local = ((unsigned char*)m)[0x208]; g_local = &local;
    Stack(); p->InitModes(); END; local = 1; Stack(); p->InitModes(); WAS 'm', self); WAS 'a', self, 0, 1); END; g_main = true; Stack(); p->InitModes(); WAS 'm', self); WAS 'i', (long)process, 0x77); WAS 'a', self, 0, 1); END;
    g_leave = true; Stack(); p->InitModes(); WAS 'm', self); WAS 'i', (long)process, 0x77); END; CHECK(local == 0);       // no longer local after the call
    if (g_bad) { printf("00636e50 FAIL\n"); return 1; }
    printf("00636e50_TEST PASS\n");
    return 0;
}
