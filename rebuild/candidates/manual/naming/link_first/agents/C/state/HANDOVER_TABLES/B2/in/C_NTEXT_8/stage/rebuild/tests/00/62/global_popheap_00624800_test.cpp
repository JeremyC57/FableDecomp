// Behaviour test of 0x00624800, run on the object of the row: the top goes to the result, then the value sinks from the top
#define ROW "00624800"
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
class CTestQuest;
class CTestQuestNameCompare;
class CCharString;
class CCharString { public: ~CCharString(); public: CCharString const & operator=(CCharString const & a0); public: CCharString(CCharString const & a0);  public: long Id; CCharString() { ++g_live; } friend int __cdecl ::main(); };
class CTestQuest {  public: CCharString QuestName; CCharString HSPName; long ColourIndex; CCharString DisplayName; CCharString IniFile; CCharString OutiFile; CCharString QuestCardDefName; CTestQuest(long id = 0) { for (int i = 0; i < 7; ++i) ((long*)this)[i] = id * 10 + i; } long Id() const { return QuestName.Id / 10; } bool Whole() const { for (int i = 1; i < 7; ++i) if (((const long*)this)[i] != QuestName.Id + i) return false; return true; } friend int __cdecl ::main(); };
class CTestQuestNameCompare { public: long v; };
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __pop_heap(CTestQuest * a0, CTestQuest * a1, CTestQuest * a2, CTestQuest a3, CTestQuestNameCompare a4, int * a5); }
CCharString::~CCharString() { --g_live; }
CCharString const & CCharString::operator=(CCharString const & a0) { Id = a0.Id; return *this; }
CCharString::CCharString(CCharString const & a0) { Id = a0.Id; ++g_live; }
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __adjust_heap(CTestQuest * a0, int a1, int a2, CTestQuest a3, CTestQuestNameCompare a4); }
namespace std { template<> void __fastcall __adjust_heap<CTestQuest *, int, CTestQuest, CTestQuestNameCompare>(CTestQuest * a0, int a1, int a2, CTestQuest a3, CTestQuestNameCompare a4) { Did('a', (long)a0, a1, a2, a3.Id()); CHECK(a3.Whole()); } }
int main()
{
    { static CTestQuestNameCompare cmp;
    CTestQuest v[4]; for (int i = 0; i < 4; ++i) v[i] = CTestQuest(i + 1); g_did = 0;
    std::__pop_heap<CTestQuest*, CTestQuest, CTestQuestNameCompare, int>(v, v + 3, v + 3, CTestQuest(9), cmp, 0); WAS 'a', (long)v, 0, 3, 9); END; CHECK(v[3].Id() == 1 && v[3].Whole() && g_live == 24);
    }
    if (g_bad) { printf("00624800 FAIL\n"); return 1; }
    printf("00624800_TEST PASS\n");
    return 0;
}
