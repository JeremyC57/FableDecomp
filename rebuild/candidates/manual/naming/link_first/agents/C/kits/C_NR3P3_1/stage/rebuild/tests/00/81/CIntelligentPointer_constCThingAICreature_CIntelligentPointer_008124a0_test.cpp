// Behaviour test for 0x008124A0 CIntelligentPointer<const CThingAICreature>::CIntelligentPointer(const CIntelligentPointer&), linked with the row's
// object (the test only declares the constructor and defines the four members of the base class): base constructor, own vtable, then SetPItem with the
// item of the other pointer. The deleting destructor in the object's vtable goes to the base destructor and frees the pointer.
#include <stdio.h>
#include <string.h>
#include <new>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[32]; static void Log(char c) { int n = (int)strlen(g_log); if (n < 31) { g_log[n] = c; g_log[n + 1] = 0; } }
class CBaseObject;
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item);
    void* PData;
};
static void* g_baseTable = 0; static const void* g_from = 0; static CBaseObject* g_set = 0; static void* g_this = 0; static void* g_deleted = 0;
static void* Table(const void* p) { return *(void* const*)p; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log('B'); g_this = this; PData = 0; }                                  // 0x00A01B10
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D'); g_this = this; }                                            // 0x00A01C10
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G'); g_from = this; return (CBaseObject*)PData; }             // 0x00A01B50
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log(Table(this) == g_baseTable ? 's' : 'S'); g_this = this; g_set = item; PData = item; }   // 0x00A01B90; 's': the own vtable is missing
void __cdecl operator delete(void* p) { Log('F'); g_deleted = p; }                                                           // nothing is released
class CThingAICreature;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer(const CIntelligentPointer& other); virtual ~CIntelligentPointer(); };
typedef CIntelligentPointer<const CThingAICreature> Pointer;
int main()
{
    CBaseIntelligentPointer plain; g_baseTable = Table(&plain);
    void* area[6]; void** at = area + 2; int i; for (i = 0; i < 6; ++i) area[i] = (void*)0x5A5A5A5A;
    g_log[0] = 0;
    void* source[2]; source[0] = 0; source[1] = (void*)0x12345678;
    Pointer* p = new (at) Pointer(*(const Pointer*)source);
    CHECK((void*)p == at && strcmp(g_log, "BGS") == 0 && g_from == source && g_this == at && g_set == (CBaseObject*)0x12345678 && at[1] == (void*)0x12345678);
    source[1] = 0; g_log[0] = 0; p = new (at) Pointer(*(const Pointer*)source);
    CHECK((void*)p == at && strcmp(g_log, "BGS") == 0 && g_set == 0 && at[1] == 0 && source[0] == 0);
    CHECK(area[0] == (void*)0x5A5A5A5A && area[1] == (void*)0x5A5A5A5A && area[4] == (void*)0x5A5A5A5A && area[5] == (void*)0x5A5A5A5A);
    CHECK(Table(at) != g_baseTable);                           // the vtable of this instantiation; its only slot is the deleting destructor
    g_log[0] = 0; g_deleted = 0; delete p;
    CHECK(strcmp(g_log, "DF") == 0 && g_this == at && g_deleted == at);
    printf("008124a0_TEST PASS\n");
    return 0;
}
