#include "rebuild_abi.h"
#include <cstdio>
#include <cstring>
// Behaviour test for 0x008D6A30: NCreatureMode::CModeDragonHover::OnActivate() runs the stand mode's OnActivate once, then CTCWillResponse::SetThingIsEpicSpellable(&ParentThing, false) once.
static int g_order = 0, g_base = 0, g_set = 0; static bool g_value = true; static void* g_thing = 0;
class CThing { public: int unused; };
class CTCWillResponse { public: static void FABLE_FASTCALL SetThingIsEpicSpellable(CThing* thing, bool value); };
void FABLE_FASTCALL CTCWillResponse::SetThingIsEpicSpellable(CThing* thing, bool value) { g_set = ++g_order; g_thing = thing; g_value = value; }
class CModeStandBase { public: virtual void OnActivate(); };
void CModeStandBase::OnActivate() { g_base = ++g_order; }
namespace NCreatureMode { class CModeDragonHover : public CModeStandBase { public: virtual void OnActivate(); }; }   // the landed row, linked from its object
int main()
{
    static CThing thing; static char mode[0x100]; void* p = &thing; std::memcpy(mode + 4, &p, sizeof(p));   // ParentThing +4
    reinterpret_cast<NCreatureMode::CModeDragonHover*>(mode)->NCreatureMode::CModeDragonHover::OnActivate();
    if (g_order != 2 || g_base != 1 || g_set != 2) { std::printf("BAD_CALL\n"); return 1; }
    if (g_value) { std::printf("BAD_FLAG\n"); return 1; }
    if (g_thing != &thing) { std::printf("BAD_THIS\n"); return 1; }
    std::printf("DESTVALV_008d6a30_OK\n"); return 0;
}
