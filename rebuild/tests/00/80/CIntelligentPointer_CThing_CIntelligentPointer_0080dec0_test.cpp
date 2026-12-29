// Behaviour test for 0x0080DEC0 the copy constructor of `anonymous namespace'::CIsFirstElementEqualTo, called through the user in the row's file (the class is local to that file), linked with the row's object: base constructor, own table, then the item of the other predicate is read and set; the source keeps it.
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
void* Copy_CIsFirstElementEqualTo(void* to, const void* from);
static CThing g_thing;
static unsigned char g_room[24];
static bool Around() { for (int i = 0; i < 24; ++i) if ((i < 8 || i >= 16) && g_room[i] != 0x5a) return false; return true; }
static void* BaseTable() { static CBaseIntelligentPointer plain; return *(void**)&plain; }

int main()
{
    void* base = BaseTable();
    static unsigned char from[8]; { CBaseIntelligentPointer plain; plain.Item = (CBaseObject*)&g_thing; memcpy(from, &plain, 8); }
    memset(g_room, 0x5a, sizeof g_room); g_log[0] = 0;
    void* made = Copy_CIsFirstElementEqualTo(g_room + 8, from);
    const CBaseIntelligentPointer* value = (const CBaseIntelligentPointer*)(g_room + 8);   // the only member, Value, stands at +0x00
    CHECK(made == g_room + 8 && strcmp(g_log, "CGS") == 0);
    CHECK((void*)value->Item == &g_thing && *(void**)value != base && Around());
    CHECK((void*)((CBaseIntelligentPointer*)from)->Item == &g_thing && *(void**)from == base);   // the source is not changed
    puts("0080dec0_TEST PASS");
    return 0;
}
