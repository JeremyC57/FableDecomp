#include <cstdio>
// Behaviour test for 0x008D6A30: NCreatureMode::CModeDragonHover::OnActivate() runs the stand mode's OnActivate once, then CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false) once.
static int g_order = 0, g_base = 0, g_set = 0; static bool g_value = true; static void* g_thing = 0;
class CThing { public: int unused; };
class CTCWillResponse { public: static void SetThingIsEpicSpellable(CThing* thing, bool value) { g_set = ++g_order; g_thing = thing; g_value = value; } };
class CModeStandBase { public: CModeStandBase(CThing& thing) : ParentThing(thing) {} virtual ~CModeStandBase() {} virtual void OnActivate() { g_base = ++g_order; } protected: CThing& ParentThing; };
class CModeDragonHover : public CModeStandBase { public: CModeDragonHover(CThing& thing) : CModeStandBase(thing) {}
    virtual void OnActivate() { CModeStandBase::OnActivate(); CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false); } };
int main()
{
    CThing thing; CModeDragonHover mode(thing); mode.OnActivate();
    if (g_order != 2 || g_base != 1 || g_set != 2) { std::printf("BAD_CALL\n"); return 1; }
    if (g_value) { std::printf("BAD_VALUE\n"); return 1; }
    if (g_thing != &thing) { std::printf("BAD_THING\n"); return 1; }
    std::printf("008d6a30_TEST PASS\n"); return 0;
}
