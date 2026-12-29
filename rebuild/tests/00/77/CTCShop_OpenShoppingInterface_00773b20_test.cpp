// Behaviour test for 0x00773B20 CTCShop::OpenShoppingInterface: a living hero with component 0x17 gets the thing of the shop; event 0x1a with the number of the main player and the word 0xc goes out in every case, linked with the row object.
#include <cstdio>
#include <cstring>
class CThing; class CThingPlayerCreature; class CPlayer; class CPlayerManager; class CMainGameComponent;
struct SThing { char Pad0[0x20]; unsigned long Bits[9]; void* MapFirst; void* MapLast; char Pad4C[0x91 - 0x4c]; unsigned char Flags; char Pad92[2]; };
struct SEvent { long Type; signed char Player; unsigned char Data[32]; unsigned char EndPos; bool Valid; bool Replacement; };
struct SMain { char Pad0[0x1c]; void* Manager; };
struct SMapEntry { long Type; void* Component; };
class CTCBase { public: void* Table; CThing* ParentThing; protected: const CMainGameComponent& PeekComponent() const; const CPlayerManager& PeekPlayerManager() const; };
class CTCShop : public CTCBase { public: void OpenShoppingInterface(); };     // the row
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };
class CPlayerManager { public: const CPlayer& GetMainPlayer() const; long GetMainPlayerNumber() const; };
class CGameEvent { public: void AddData(long size, const void* data); };
class CMainGameComponent { public: void AddGameEvent(const CGameEvent& event); protected: static CMainGameComponent* PMainGameComponent; public: static void Set(CMainGameComponent* p) { PMainGameComponent = p; } };
namespace NInventory { class CTCInventoryBase { public: void SetBuildingThing(CThing* thing); }; }
CMainGameComponent* CMainGameComponent::PMainGameComponent;
static SMain g_main; static SThing g_hero; static void* g_player; static char g_manager, g_component, g_game; static long g_number; static CThing* g_shop; static int g_sets = 0, g_events = 0; static SEvent g_last; static bool g_right = true;
const CMainGameComponent& CTCBase::PeekComponent() const { return (const CMainGameComponent&)g_main; }                                         // stub: 0x00686D60
const CPlayerManager& CTCBase::PeekPlayerManager() const { return (const CPlayerManager&)g_manager; }                                          // stub: 0x00686D50
const CPlayer& CPlayerManager::GetMainPlayer() const { g_right &= (const void*)this == &g_manager; return (const CPlayer&)g_player; }          // stub: 0x00449960
long CPlayerManager::GetMainPlayerNumber() const { g_right &= (const void*)this == &g_manager; return g_number; }                              // stub: 0x00449700
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { return *(CThingPlayerCreature* const*)this; }                                  // stub: 0x00487DC0
void NInventory::CTCInventoryBase::SetBuildingThing(CThing* thing) { g_right &= (void*)this == &g_component; ++g_sets; g_shop = thing; }       // stub: 0x005BC4CB
void CGameEvent::AddData(long size, const void* data) { SEvent* e = (SEvent*)this; memcpy(e->Data + e->EndPos, data, size); e->EndPos = (unsigned char)(e->EndPos + size); }   // stub: 0x009F1760
void CMainGameComponent::AddGameEvent(const CGameEvent& event) { g_right &= (void*)this == &g_game; ++g_events; g_last = (const SEvent&)event; }                               // stub: 0x0041649C
static bool Event(int n) { unsigned long word; memcpy(&word, g_last.Data, 4); return g_events == n && g_last.Type == 0x1a && g_last.Player == g_number && word == 0xc && g_last.EndPos == 4 && g_last.Valid && !g_last.Replacement; }

int main()
{
    SMapEntry map[3] = { { 0x10, 0 }, { 0x17, &g_component }, { 0x20, 0 } }; char thing; CTCShop shop; shop.Table = 0; shop.ParentThing = (CThing*)&thing;
    g_main.Manager = &g_manager; CMainGameComponent::Set((CMainGameComponent*)&g_game); g_player = &g_hero; g_number = 1;
    g_hero.Bits[0] = 1UL << 0x17; g_hero.MapFirst = map; g_hero.MapLast = map + 3;
    shop.OpenShoppingInterface(); bool ok = g_sets == 1 && g_shop == (CThing*)&thing && Event(1);
    g_number = 3; g_hero.Flags = 1; shop.OpenShoppingInterface(); ok &= g_sets == 1 && Event(2);          // dead
    g_hero.Flags = 0; g_hero.Bits[0] = ~(1UL << 0x17); shop.OpenShoppingInterface(); ok &= g_sets == 1 && Event(3);   // no such component
    g_player = 0; shop.OpenShoppingInterface(); ok &= g_sets == 1 && Event(4) && g_right;                 // no hero
    std::printf(ok ? "00773b20_TEST PASS\n" : "00773b20_TEST FAIL\n");
    return ok ? 0 : 1;
}
