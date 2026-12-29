// Behaviour test for 0x00698430 CGameCameraManager::IsLineOfSightToPos(const C3DVector&) const, linked with the row's object: asks the camera tools (+0x78) for the line from the position (+0x54) of the current mode (+0x98) to the position, everything but creatures; their answer comes back.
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

class CThing; class C3DVector { public: float X, Y, Z; };
namespace NCameraModes { class CTools { public: enum ELOSTest { TEST_FORCE = 0x7fffffff };
    bool IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const; }; }
static unsigned char g_manager[0xa0], g_mode[0x60]; static C3DVector g_pos; static int g_calls, g_good; static bool g_answer;
bool NCameraModes::CTools::IsLineOfSight(const C3DVector& from, const C3DVector& to, C3DVector& hitPos, C3DVector& hitNormal, float& distance, const CThing** hitThing, ELOSTest test, bool flag) const   // 0x00877C40
{
    ++g_calls; g_good = (void*)this == g_manager + 0x78 && (void*)&from == g_mode + 0x54 && &to == &g_pos && test == 7 && flag;
    hitPos.X = hitPos.Y = hitPos.Z = 1.0f; hitNormal.X = hitNormal.Y = hitNormal.Z = 2.0f; distance = 3.0f; *hitThing = 0;   // five separate places: none may hurt another
    g_good = g_good && hitPos.Z == 1.0f && hitPos.X == 1.0f && hitNormal.X == 2.0f && hitNormal.Z == 2.0f && distance == 3.0f;
    return g_answer;
}
class CGameCameraManager { public: virtual bool IsLineOfSightToPos(const C3DVector& pos) const; };

int main()
{
    void* mode = g_mode; memset(g_manager, 0x5a, sizeof g_manager); memcpy(g_manager + 0x98, &mode, 4);
    const CGameCameraManager* manager = (const CGameCameraManager*)g_manager;
    g_answer = true;  CHECK(manager->CGameCameraManager::IsLineOfSightToPos(g_pos) && g_calls == 1 && g_good);
    g_answer = false; CHECK(!manager->CGameCameraManager::IsLineOfSightToPos(g_pos) && g_calls == 2 && g_good);
    puts("00698430_TEST PASS");
    return 0;
}
