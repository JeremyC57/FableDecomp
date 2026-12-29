// Behaviour test for 0x00883180 the constructor of a struct with a thing pointer and a flag (name of the struct not known), linked with the row's object: the pointer is built from a null thing (SetPItem is called), the flag at +0x08 is false.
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
struct SThingPointerWithFlag_00883180 { SThingPointerWithFlag_00883180(); unsigned char Data[12]; };
inline void* operator new(size_t, void* at) { return at; }

int main()
{
    static CBaseIntelligentPointer plain; void* base = *(void**)&plain;
    Fill(); Start();
    SThingPointerWithFlag_00883180* p = new (g_object + 8) SThingPointerWithFlag_00883180;
    CHECK((void*)p == g_object + 8 && strcmp(g_log, "CS") == 0 && g_live == 1);
    CHECK(*(void**)p->Data != base && ItemAt(8) == 0 && p->Data[8] == 0);
    CHECK(OnlyChanged(8, 0x11, 0, 0));
    puts("00883180_TEST PASS");
    return 0;
}
