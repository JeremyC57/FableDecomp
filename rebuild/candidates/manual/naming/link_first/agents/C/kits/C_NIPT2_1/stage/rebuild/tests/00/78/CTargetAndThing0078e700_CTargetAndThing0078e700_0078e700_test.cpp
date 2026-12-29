// Behaviour test for 0x0078E700 the constructor of a struct with two intelligent pointers and three flags (name of the struct not known), linked with the row's object: both pointers (+0x00, +0x0c) are built empty with the table of their own class, the flags (+0x14..+0x16) are false, the value at +0x08 stays unset.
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

static unsigned char g_object[48], g_before[48];
static bool OnlyChanged(int from, int to, int from2, int to2)           // no byte outside the two ranges differs from before
{
    for (int i = 0; i < 48; ++i) if (g_object[i] != g_before[i] && !(i >= from && i < to) && !(i >= from2 && i < to2)) return false;
    return true;
}
static void Fill() { memset(g_object, 0x5a, 48); }
static void PutPointer(int at, CBaseObject* item)                       // a live pointer inside the object
{
    static CBaseIntelligentPointer plain; plain.Item = item; memcpy(g_object + at, &plain, 8);
}
static CBaseObject* ItemAt(int at) { return ((CBaseIntelligentPointer*)(g_object + at))->Item; }
static void Start() { memcpy(g_before, g_object, 48); g_log[0] = 0; g_live = 0; }
struct CTargetAndThing_0078e700 { CTargetAndThing_0078e700(long unused); unsigned char Data[0x18]; };
inline void* operator new(size_t, void* at) { return at; }

int main()
{
    static CBaseIntelligentPointer plain; void* base = *(void**)&plain;
    Fill(); Start();
    CTargetAndThing_0078e700* p = new (g_object + 8) CTargetAndThing_0078e700(7);
    CHECK((void*)p == g_object + 8 && strcmp(g_log, "CC") == 0 && g_live == 2);
    void* table1; void* table2; memcpy(&table1, p->Data, 4); memcpy(&table2, p->Data + 0xc, 4);
    CHECK(table1 != base && table2 != base && table1 != table2);        // a creature pointer and a thing pointer
    CHECK(ItemAt(8) == 0 && ItemAt(8 + 0xc) == 0);
    CHECK(p->Data[0x14] == 0 && p->Data[0x15] == 0 && p->Data[0x16] == 0);
    CHECK(OnlyChanged(8, 0x10, 0x14, 0x1f));                            // the value at +0x08 and the byte at +0x17 are not written
    puts("0078e700_TEST PASS");
    return 0;
}
