// Behaviour test for 0x0080E200 std::make_pair(const CIntelligentPointer<CThing>&, const int&), linked with the row's object: the first member is a copy of the pointer, the second the value; the source pointer keeps its item.
#include <stdio.h>
#include <string.h>

static char g_log[64];                                                  // the calls in their order: C constructor, S SetPItem, G GetPItem, D destructor
static int g_live = 0;
static void Log(char what) { size_t n = strlen(g_log); if (n < 60) { g_log[n] = what; g_log[n + 1] = 0; } }
class CBaseObject { public: int Id; };
#pragma pack(push, 1)
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();                                          // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                                 // 0x00A01C10
    CBaseObject* GetPItem() const;                                      // 0x00A01B50
    void SetPItem(CBaseObject* item);                                   // 0x00A01B90
    CBaseObject* Item;                                                  // +0x04 (the engine keeps a link record here, the test the item itself)
};
#pragma pack(pop)
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item(0) { Log('C'); ++g_live; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D'); --g_live; Item = (CBaseObject*)0xdddddddd; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G'); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S'); Item = item; }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (log %s)\n", __LINE__, #c, g_log); return 1; } } while (0)

static unsigned char g_object[32], g_before[32];
static bool OnlyChanged(int from, int to, int from2, int to2)           // no byte outside the two ranges differs from before
{
    for (int i = 0; i < 32; ++i) if (g_object[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2)) return false;
    return true;
}
static void Fill() { memset(g_object, 0x5a, 32); }
static void PutPointer(int at, CBaseObject* item)                       // a live pointer inside the object
{
    static CBaseIntelligentPointer plain; plain.Item = item; memcpy(g_object + at, &plain, 8);
}
static CBaseObject* ItemAt(int at) { return ((CBaseIntelligentPointer*)(g_object + at))->Item; }
static void Start() { memcpy(g_before, g_object, 32); g_log[0] = 0; g_live = 0; }
class CThing;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer(const CIntelligentPointer& other); };
namespace std {
template <class A, class B> struct pair { pair(const pair& other); A first; B second; };
template <class A, class B> pair<A, B> make_pair(const A& first, const B& second);
}
typedef CIntelligentPointer<CThing> TPointer; typedef std::pair<TPointer, int> TPair;
typedef TPair* (__cdecl *TMakePair)(void* result, const TPointer& first, const int& second);   // the pair comes back through a hidden pointer

int main()
{
    static CBaseObject thing; static unsigned char from[8]; void* base;
    { CBaseIntelligentPointer plain; plain.Item = &thing; memcpy(from, &plain, 8); base = *(void**)from; }
    const int value = -7;
    Fill(); Start();
    TPair (__cdecl *make)(const TPointer&, const int&) = &std::make_pair<TPointer, int>;
    TPair* p = (*(TMakePair*)&make)(g_object + 8, *(const TPointer*)from, value);
    CHECK((void*)p == g_object + 8);
    CHECK(strcmp(g_log, "CGS") == 0 && g_live == 1);
    CHECK(ItemAt(8) == &thing && *(void**)(g_object + 8) != base && *(const int*)(g_object + 0x10) == -7);
    CHECK(((TPointer*)from)->Item == &thing && value == -7 && OnlyChanged(8, 0x14, 0, 0));
    puts("0080e200_TEST PASS");
    return 0;
}
