// Behaviour test for 0x006C4CE0 CPersistTraits<CIntelligentPointer<CThing> >::CPersistTraits(), linked with the row's object: the base constructor runs once, the pointer gets the table of its own class and holds nothing.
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

class CThing { public: int Id; };
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer();
    CIntelligentPointer(T* item);
    CIntelligentPointer(const CIntelligentPointer& other);
};
template <class T> class CPersistTraits { public: T DefaultVal; CPersistTraits(); };
static CThing g_thing;
static unsigned char g_room[24];
typedef CPersistTraits<CIntelligentPointer<CThing> > TPointer;
inline void* operator new(size_t, void* at) { return at; }
static bool Around() { for (int i = 0; i < 24; ++i) if ((i < 8 || i >= 16) && g_room[i] != 0x5a) return false; return true; }
static void* BaseTable() { static CBaseIntelligentPointer plain; return *(void**)&plain; }

int main()
{
    void* base = BaseTable();
    memset(g_room, 0x5a, sizeof g_room); g_log[0] = 0;
    TPointer* p = new (g_room + 8) TPointer;
    CHECK((void*)p == g_room + 8 && strcmp(g_log, "C") == 0);
    CHECK(p->DefaultVal.Item == 0 && *(void**)p != base && *(void**)p != 0 && Around());
    puts("006c4ce0_TEST PASS");
    return 0;
}
