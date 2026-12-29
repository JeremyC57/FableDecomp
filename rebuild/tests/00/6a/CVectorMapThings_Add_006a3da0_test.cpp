// Behaviour test for 0x006A3DA0 CVectorMap<long, CIntelligentPointer<CThing>, ..>::Insert(const long&, const CIntelligentPointer<CThing>&), linked with the row's object: a pair of the key and a copy of the pointer goes to the vector at +0x00, the map is marked dirty (+0x0d).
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

class CThing; template <class T> class CIntelligentPointer { unsigned char Raw[8]; };
template <class K, class V> class CKeyPairCompareLess;
namespace std { template <class A, class B> struct pair { A first; B second; }; template <class T> class allocator; template <class T, class A> class vector { public: void push_back(const T& value); }; }
template <class K, class V, class C> class CVectorMap { public: void Insert(const K& key, const V& value); };
typedef CIntelligentPointer<CThing> TPointer; typedef std::pair<long, TPointer> TPair; typedef std::vector<TPair, std::allocator<TPair> > TPairs;
typedef CVectorMap<long, TPointer, CKeyPairCompareLess<long, TPointer> > TMap;
static CBaseObject g_item; static unsigned char g_map[0x20]; static int g_pushes; static bool g_good; static void* g_base;
template <> void TPairs::push_back(const TPair& value)                  // 0x006A3CD0
{
    const unsigned char* p = (const unsigned char*)&value; const CBaseIntelligentPointer* copy = (const CBaseIntelligentPointer*)(p + 4);
    ++g_pushes; g_good = (void*)this == g_map && *(const long*)p == -5 && copy->Item == &g_item && *(void**)copy != g_base && g_live == 1 && g_map[0xd] == 0x5a;
}

int main()
{
    static unsigned char from[8]; { CBaseIntelligentPointer plain; plain.Item = &g_item; memcpy(from, &plain, 8); g_base = *(void**)from; }
    long key = -5;
    memset(g_map, 0x5a, sizeof g_map); g_live = 0; g_log[0] = 0;
    ((TMap*)g_map)->Insert(key, *(const TPointer*)from);
    CHECK(g_pushes == 1 && g_good && g_live == 0 && strcmp(g_log, "CGSD") == 0);
    for (int i = 0; i < 0x20; ++i) CHECK(g_map[i] == (i == 0xd ? 1 : 0x5a));   // only the flag is written here
    CHECK(((CBaseIntelligentPointer*)from)->Item == &g_item && key == -5);
    puts("006a3da0_TEST PASS");
    return 0;
}
