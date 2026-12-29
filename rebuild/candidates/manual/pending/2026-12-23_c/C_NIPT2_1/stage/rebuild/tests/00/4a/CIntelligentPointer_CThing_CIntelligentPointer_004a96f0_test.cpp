// Behaviour test for 0x004A96F0 CIntelligentPointer<CThing>::CIntelligentPointer(CThing*), linked with the row's object: base constructor, own table, then SetPItem with the thing; a null thing is set too.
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
static CThing g_thing;
static unsigned char g_room[24];
typedef CIntelligentPointer<CThing> TPointer;
inline void* operator new(size_t, void* at) { return at; }
static bool Around() { for (int i = 0; i < 24; ++i) if ((i < 8 || i >= 16) && g_room[i] != 0x5a) return false; return true; }
static void* BaseTable() { static CBaseIntelligentPointer plain; return *(void**)&plain; }

int main()
{
    void* base = BaseTable();
    memset(g_room, 0x5a, sizeof g_room); g_log[0] = 0;
    TPointer* p = new (g_room + 8) TPointer(&g_thing);
    CHECK((void*)p == g_room + 8 && strcmp(g_log, "CS") == 0);
    CHECK((void*)p->Item == &g_thing && *(void**)p != base && Around());
    g_log[0] = 0; p = new (g_room + 8) TPointer((CThing*)0);
    CHECK(strcmp(g_log, "CS") == 0 && p->Item == 0 && Around());
    puts("004a96f0_TEST PASS");
    return 0;
}
