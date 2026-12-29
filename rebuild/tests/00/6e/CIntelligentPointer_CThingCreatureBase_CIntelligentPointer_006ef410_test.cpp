// Behaviour test for 0x006EF410 CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(const CIntelligentPointer&), linked with the object of the row. The functions of CBaseIntelligentPointer
// are recorders: the base constructor runs, the item of the other pointer is asked for, then this one takes it.
// The class table that the constructor stored is not the one of the base class; its first entry destroys the object and frees it only when asked.
#include <cstdio>
#include <cstring>

class CBaseObject;
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer();                 // 0x00A01B10
    virtual ~CBaseIntelligentPointer();        // 0x00A01C10
    CBaseObject* GetPItem() const;             // 0x00A01B50
    void SetPItem(CBaseObject* item);          // 0x00A01B90
    CBaseObject* Item;
};
static char g_log[32]; static int g_n = 0;     // the order of the calls: C constructor, D destructor, G GetPItem, S SetPItem, X operator delete
static const void* g_ptr[32];                  // and the object of each
static void* const kNoItem = (void*)0x11111111;
static void Log(char what, const void* p) { if (g_n < 31) { g_log[g_n] = what; g_ptr[g_n++] = p; g_log[g_n] = 0; } }
static void Clear() { g_n = 0; g_log[0] = 0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log('C', this); Item = (CBaseObject*)kNoItem; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D', this); }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G', this); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S', this); Item = item; }
static int Fail(int line) { std::printf("FAIL line %d log %s\n", line, g_log); return 1; }
static bool g_watch = false;
void __cdecl operator delete(void* p) { if (g_watch) Log('X', p); }           // records only, nothing is released
static int CheckTable(void* object)                                          // slot 0 of the class table that the constructor stored
{
    CBaseIntelligentPointer plain;                                           // the base class has another table
    if (*(void**)object == *(void**)&plain) return 1;
    Clear();
    ((CBaseIntelligentPointer*)object)->~CBaseIntelligentPointer();          // through the table, flag 0: destroyed, not freed
    if (std::strcmp(g_log, "D") != 0 || g_ptr[0] != object) return 2;
    return 0;
}
static int CheckDelete(void* object)                                         // the same with flag 1: destroyed, then freed
{
    Clear(); g_watch = true; delete (CBaseIntelligentPointer*)object; g_watch = false;
    if (std::strcmp(g_log, "DX") != 0 || g_ptr[0] != object || g_ptr[1] != object) return 3;
    return 0;
}
class CThingCreatureBase;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    CIntelligentPointer(const CIntelligentPointer& other);
    virtual ~CIntelligentPointer();
};
inline void* operator new(unsigned int, void* where) { return where; }
typedef CIntelligentPointer<CThingCreatureBase> TPointer;
struct SFrame { unsigned long Before; unsigned long Object[2]; unsigned long After; };
int main()
{
    static SFrame f = { 0x12345678, { 0, 0 }, 0x87654321 };
    int a;
    CBaseIntelligentPointer from; from.Item = (CBaseObject*)&a;
    const TPointer& other = *(const TPointer*)&from;
    Clear();
    TPointer* p = new (f.Object) TPointer(other);
    if (std::strcmp(g_log, "CGS") != 0 || g_ptr[0] != p || g_ptr[1] != &from || g_ptr[2] != p || (void*)p != f.Object) return Fail(__LINE__);
    if (p->Item != (CBaseObject*)&a || from.Item != (CBaseObject*)&a) return Fail(__LINE__);
    from.Item = 0; Clear();
    new (f.Object) TPointer(other);                                          // an empty pointer gives an empty one
    if (std::strcmp(g_log, "CGS") != 0 || p->Item != 0) return Fail(__LINE__);
    if (f.Before != 0x12345678 || f.After != 0x87654321) return Fail(__LINE__);
    if (CheckTable(f.Object) != 0) return Fail(__LINE__);
    if (CheckDelete(f.Object) != 0) return Fail(__LINE__);
    std::printf("006ef410_TEST PASS\n");
    return 0;
}
