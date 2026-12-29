// Behaviour test of 0x00623F80, run on the object of the row: the hole moves up past every smaller parent, not above the top, and takes the value
#define ROW "00623f80"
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
class CCharString { public: ~CCharString(); public: CCharString const & operator=(CCharString const & a0);  public: long Id; CCharString() { ++g_live; } CCharString(const CCharString& other) : Id(other.Id) { ++g_live; } friend int __cdecl ::main(); };
class CTestQuest {  public: CCharString QuestName; CCharString HSPName; long ColourIndex; CCharString DisplayName; CCharString IniFile; CCharString OutiFile; CCharString QuestCardDefName; CTestQuest(long id = 0) { for (int i = 0; i < 7; ++i) ((long*)this)[i] = id * 10 + i; } long Id() const { return QuestName.Id / 10; } bool Whole() const { for (int i = 1; i < 7; ++i) if (((const long*)this)[i] != QuestName.Id + i) return false; return true; } friend int __cdecl ::main(); };
class CTestQuestNameCompare { public: bool operator()(CTestQuest const & a0, CTestQuest const & a1) const;  friend int __cdecl ::main(); };
namespace std { template <class A0, class A1, class A2, class A3> void __fastcall __push_heap(CTestQuest * a0, int a1, int a2, CTestQuest a3, CTestQuestNameCompare a4); }
CCharString::~CCharString() { --g_live; }
CCharString const & CCharString::operator=(CCharString const & a0) { Id = a0.Id; return *this; }
bool CTestQuestNameCompare::operator()(CTestQuest const & a0, CTestQuest const & a1) const { return a0.QuestName.Id < a1.QuestName.Id; }
int main()
{
    { static CTestQuestNameCompare cmp;
    CTestQuest v[7]; static const long id[7] = { 90, 70, 80, 30, 40, 50, 0 }; int i;
#define SET for (i = 0; i < 7; ++i) v[i] = CTestQuest(id[i])
#define PUSH std::__push_heap<CTestQuest*, int, CTestQuest, CTestQuestNameCompare>
    SET; PUSH(v, 6, 0, CTestQuest(99), cmp); CHECK(v[0].Id() == 99 && v[2].Id() == 90 && v[6].Id() == 80 && v[1].Id() == 70 && v[5].Id() == 50); for (i = 0; i < 7; ++i) CHECK(v[i].Whole());
    SET; PUSH(v, 6, 2, CTestQuest(99), cmp); CHECK(v[0].Id() == 90 && v[2].Id() == 99 && v[6].Id() == 80); SET; PUSH(v, 6, 0, CTestQuest(80), cmp); CHECK(v[2].Id() == 80 && v[6].Id() == 80 && v[6].Whole());
    SET; PUSH(v, 5, 0, CTestQuest(85), cmp); CHECK(v[0].Id() == 90 && v[2].Id() == 85 && v[5].Id() == 80 && v[6].Id() == 0); SET; PUSH(v, 0, 0, CTestQuest(5), cmp); CHECK(v[0].Id() == 5 && v[1].Id() == 70); CHECK(g_live == 42);
    }
    CHECK(g_live == 0);
    if (g_bad) { printf("00623f80 FAIL\n"); return 1; }
    printf("00623f80_TEST PASS\n");
    return 0;
}
