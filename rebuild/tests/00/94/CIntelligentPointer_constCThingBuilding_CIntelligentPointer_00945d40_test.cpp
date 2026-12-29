// Behaviour test for 0x00945D40, the constructor of CIntelligentPointer<const CThingBuilding> from a pointer, linked with the row object: the base
// constructor runs on the object, the object gets the table of its own class, then SetPItem gets the pointer unchanged (null too). The base class is a recorder here.
#include <cstdio>

class CBaseObject; class CThingBuilding;
#pragma pack(push, 1)
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();
    virtual ~CBaseIntelligentPointer();
    void SetPItem(CBaseObject* item);
private:
    void* PData;
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer(T* pointer); };   // the row; nothing else is asked for
#pragma pack(pop)

static int g_step, g_ctorStep, g_setStep; static const void* g_ctor; static const void* g_set; static CBaseObject* g_item; static void* g_baseTable; static void* g_tableAtSet;
static int g_dtor;
CBaseIntelligentPointer::CBaseIntelligentPointer() { PData = 0; g_ctor = this; g_ctorStep = ++g_step; g_baseTable = *(void**)this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { ++g_dtor; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { g_set = this; g_item = item; g_setStep = ++g_step; g_tableAtSet = *(void**)this; }

typedef CIntelligentPointer<const CThingBuilding> Pointer;
static long g_room[4];
inline void* operator new(unsigned int, void* p, int) { return p; }

static bool Run(const CThingBuilding* building)
{
    g_step = g_ctorStep = g_setStep = g_dtor = 0; g_item = (CBaseObject*)1; g_room[0] = g_room[1] = 0; g_room[2] = 0x5a5a5a5a;
    CBaseIntelligentPointer* p = new (g_room, 0) Pointer(building);
    if (p != (CBaseIntelligentPointer*)g_room || g_step != 2 || g_ctor != g_room || g_ctorStep != 1 || g_set != g_room || g_setStep != 2) return false;
    if (g_item != (CBaseObject*)building || g_tableAtSet == g_baseTable || *(void**)g_room != g_tableAtSet || g_room[2] != 0x5a5a5a5a) return false;
    p->~CBaseIntelligentPointer();                                  // through the table that the row gave the object
    return g_dtor == 1;
}

int main()
{
    static long building;
    bool ok = Run((const CThingBuilding*)&building) && Run(0);
    printf(ok ? "00945d40_TEST PASS\n" : "00945d40_TEST FAIL\n");
    return ok ? 0 : 1;
}
