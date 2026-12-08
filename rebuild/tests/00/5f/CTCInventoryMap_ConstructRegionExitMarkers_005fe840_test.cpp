// Behaviour test for 0x005FE840 CTCInventoryMap::ConstructRegionExitMarkers (B12A run 14): the row body verbatim (from `void
// CTCInventoryMap::ConstructRegionExitMarkers` to its closing brace) over small mocks of the engine. Scenario: three quest cards
// (core / optional-on-minimap / optional-off-minimap, one dead), region exits (drawn or not, active or not, hidden, NoQuestRoute,
// reversed, with/without physics) and scripted hooks (hidden, dead entrance, reversed); checks each created marker name, the
// recorded name, region, angles, positions and DefNameLength, in order.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
static int g_fail = 0;
static void check(bool c, const char* what) { if (!c) { std::printf("FAIL %s\n", what); ++g_fail; } }
class CCharString { public:
    std::string s;
    CCharString() { }
    CCharString(const char* t) : s(t) { }
    bool operator!=(const char* t) const { return s != t; }
    long GetLength() const { return (long)s.size(); }
};
class C3DVector { public: float X, Y, Z; };
class C2DVector { public: float X, Y; C2DVector() { } };
enum ETCInterfaceType { TCI_QUEST_CARD = 1, TCI_REGION_EXIT = 100, TCI_ACTION_USE_SCRIPTED_HOOK = 194 };
class CThing;
class CTCQuestCard { public:
    std::string region; bool core, minimap;
    CCharString GetRegionName() const { return CCharString(region.c_str()); }
    bool IsCore() const { return core; }
    bool IsRouteToAppearOnMinimap() const { return minimap; }
};
class CTCDRegionExit { public:
    bool active, hidden, reversed; CCharString connects;
    static ETCInterfaceType StatGetInterfaceType() { return TCI_REGION_EXIT; }
    bool IsActive() const { return active; }
    bool IsHiddenOnMiniMap() const { return hidden; }
    bool IsReversedOnMiniMap() const { return reversed; }
    const CCharString& GetNameOfRegionConnectingTo() const { return connects; }
};
class CTCActionUseScriptedHook { public:
    bool hidden, reversed; CThing* entrance;
    bool IsHiddenOnMiniMap() const { return hidden; }
    bool IsReversedOnMiniMap() const { return reversed; }
    CThing* GetPEntranceConnectedTo() const { return entrance; }
};
class CTCPhysicsBase { public: float facing; float GetFacingAngleXY() const { return facing; } };
class CThing { public:
    bool dead; C3DVector pos; CCharString script; CTCPhysicsBase* phys;
    const CTCQuestCard* card; const CTCDRegionExit* exitd; const CTCActionUseScriptedHook* hook;
    CThing() : dead(false), phys(0), card(0), exitd(0), hook(0) { pos.X = pos.Y = pos.Z = 0.0f; }
    bool IsDead() const { return dead; }
    const C3DVector& GetPos() const { return pos; }
    const CCharString& GetScriptName() const { return script; }
    const CTCPhysicsBase* GetPhysicsTC() const { return phys; }
    bool PeekTC(const CTCQuestCard** r) const { if (!card) return false; *r = card; return true; }
    bool PeekTC(const CTCActionUseScriptedHook** r) const { if (!hook) return false; *r = hook; return true; }
    bool PeekTCDriver(const CTCDRegionExit** r) const { if (!exitd) return false; *r = exitd; return true; }
};
template<class T> bool IS_THING_ALIVE(const T& p) { return p != 0 && !p->IsDead(); }
template<class T> class CIntelligentPointer { public: T* p; CIntelligentPointer(T* q) : p(q) { } T* Get() const { return p; } };
class CThingFilter_HasTC { public: ETCInterfaceType t; CThingFilter_HasTC(ETCInterfaceType x) : t(x) { } };
template<class T> class CThingFilter_HasTCOfLeafType { public: };
static std::list<const CThing*> g_exits, g_hooks;
class CThingSearchTools { public:
    template<class T> void GetAllThings(const CThingFilter_HasTC& f, std::list<const CThing*>& out) const { check(f.t == TCI_REGION_EXIT, "exit filter"); out = g_exits; }
    template<class T> void GetAllThings(const CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>&, std::list<const CThing*>& out) const { out = g_hooks; }
};
static long RegionNo(const std::string& n) { return (long)std::atoi(n.c_str()); }
class CWorldMap { public:
    long GetRegionNumberFromName(const CCharString& n) const { return RegionNo(n.s); }
    long GetNextRegionOnRouteTo(long from, long to) const { return to == 9 ? 0 : from * 10 + to; }
    long GetMapNumberAt(const C3DVector& p) const { return (long)p.Z; }
    long GetRegionNumberMapIsIn(long map) const { return map + 1000; }
};
class CWorld { public:
    CWorldMap wm; CThingSearchTools st;
    const CWorldMap& PeekWorldMap() const { return wm; }
    const CThingSearchTools& PeekThingSearchTools() const { return st; }
};
static CWorld g_world;
class CMainGameComponent { public: static CMainGameComponent* Get() { static CMainGameComponent c; return &c; } const CWorld& PeekWorld() const { return g_world; } };
class CQuestManager { public:
    std::list<CIntelligentPointer<CThing> > cards;
    static CQuestManager& Get() { static CQuestManager q; return q; }
    const std::list<CIntelligentPointer<CThing> >& GetActiveQuestCards() const { return cards; }
};
class CRegion { public: CCharString name; const CCharString& GetName() const { return name; } };
template<class T> class CCountedPointer { public:
    T* p; CCountedPointer() : p(0) { }
    void Reset(T* q) { p = q; }
    T* Get() const { return p; }
    T* operator->() const { return p; }
};
namespace NUISystem { class CComponent; }
static std::vector<NUISystem::CComponent*> g_children;
namespace NUISystem {
class CUIState { public: C2DVector Position; };
class CComponent { public:
    std::string def; std::map<unsigned long, CUIState> states; float angle; int angles;
    CComponent() : angle(-1.0f), angles(0) { }
    virtual ~CComponent() { }
    std::map<unsigned long, CUIState>& GetStates() { return states; }
    void AddChild(CCountedPointer<CComponent>& c) { g_children.push_back(c.Get()); }
};
class CSprite : public CComponent { public: void SetAngle(float a) { angle = a; ++angles; } };
}
namespace NUISystem {
class CManager { public:
    static CManager* GetInstance() { static CManager m; return &m; }
    CComponent* CreateComponent(const CCharString& n, bool) { CSprite* s = new CSprite; s->def = n.s; return s; }
};
}
class CTCInventoryMap { public:
    class CUIMiniMapMarker { public:
        long Region; CCharString UIDefName; C2DVector Position; long DefNameLength; long GraphicIndex; float Angle;
        CUIMiniMapMarker() : Region(0), UIDefName(""), DefNameLength(0), GraphicIndex(0), Angle(0.0f) { Position.X = Position.Y = 0.0f; }
    };
    std::vector<CUIMiniMapMarker> MiniMapMarkers;
    bool clipY;
    CTCInventoryMap() : clipY(false) { }
    const CWorld& PeekWorld() const { return g_world; }
    bool IsThingAsPosBeingDrawn(const C3DVector& pos) const { return !(clipY && pos.Y > 50.0f); }
    void GetRelativePosOnMiniMap(CRegion&, const C3DVector& p, C2DVector& r) const { r.X = p.X * 0.5f; r.Y = p.Y * 0.25f; }
    void ConstructRegionExitMarkers(NUISystem::CComponent* pmini_map, CRegion& region);
};

#define for if (0) {} else for
void CTCInventoryMap::ConstructRegionExitMarkers(NUISystem::CComponent* pmini_map, CRegion& region)
{
    const CWorld& world = CMainGameComponent::Get()->PeekWorld();
    const CWorldMap& world_map = world.PeekWorldMap();
    const long current_region = world_map.GetRegionNumberFromName(region.GetName());
    CCountedPointer<NUISystem::CComponent> psprite;
    NUISystem::CManager* pmanager = NUISystem::CManager::GetInstance();
    NUISystem::CSprite* psprite_real;

    std::set<long> core_quest_next_regions;
    std::set<long> optional_quest_next_regions;
    const std::list<CIntelligentPointer<CThing> >& active_quest_cards = CQuestManager::Get().GetActiveQuestCards();
    for (std::list<CIntelligentPointer<CThing> >::const_iterator quest_card_it = active_quest_cards.begin(); quest_card_it != active_quest_cards.end(); ++quest_card_it)
    {
        const CThing* pquest_card = quest_card_it->Get();
        if (IS_THING_ALIVE(pquest_card))
        {
            const CTCQuestCard* ptc_quest_card = 0;
            pquest_card->PeekTC(&ptc_quest_card);

            long quest_region_id = world_map.GetRegionNumberFromName(ptc_quest_card->GetRegionName());
            if (quest_region_id > 0)
            {
                long next_region = world_map.GetNextRegionOnRouteTo(current_region, quest_region_id);
                if (next_region > 0)
                {
                    if (ptc_quest_card->IsCore())
                    {
                        core_quest_next_regions.insert(next_region);
                    }
                    else if (ptc_quest_card->IsRouteToAppearOnMinimap())
                    {
                        optional_quest_next_regions.insert(next_region);
                    }
                }
            }
        }
    }

    std::list<const CThing*> exit_list;
    world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTC(CTCDRegionExit::StatGetInterfaceType()), exit_list);
    for (std::list<const CThing*>::const_iterator it = exit_list.begin(); it != exit_list.end(); ++it)
    {
        const CThing* pthing = *it;
        if (IsThingAsPosBeingDrawn(pthing->GetPos()))
        {
            const CTCDRegionExit* ptcd_region_exit;
            pthing->PeekTCDriver(&ptcd_region_exit);
            if (ptcd_region_exit->IsActive() && !ptcd_region_exit->IsHiddenOnMiniMap())
            {
                CUIMiniMapMarker marker;
                marker.UIDefName = CCharString("UI_EXIT_MARKER");
                marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                long connected_region_id = world_map.GetRegionNumberFromName(ptcd_region_exit->GetNameOfRegionConnectingTo());

                if (pthing->GetScriptName() != "NoQuestRoute")
                {
                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_CORE_MARKER");
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_OPTIONAL_MARKER");
                    }
                }

                psprite.Reset(pmanager->CreateComponent(marker.UIDefName, false));
                psprite_real = (NUISystem::CSprite*)psprite.Get();
                marker.UIDefName = CCharString("UI_EXIT_MARKER");
                if (pthing->GetPhysicsTC())
                {
                    marker.Angle = 1.0f - pthing->GetPhysicsTC()->GetFacingAngleXY();
                    psprite_real->SetAngle(marker.Angle);
                    if (ptcd_region_exit->IsReversedOnMiniMap())
                    {
                        marker.Angle += 0.5f;
                        psprite_real->SetAngle(marker.Angle);
                    }
                }
                C2DVector relative_pos;
                GetRelativePosOnMiniMap(region, pthing->GetPos(), relative_pos);
                psprite->GetStates()[0].Position = relative_pos;
                pmini_map->AddChild(psprite);
                marker.Position = relative_pos;
                marker.DefNameLength = marker.UIDefName.GetLength();
                MiniMapMarkers.push_back(marker);
            }
        }
    }

    std::list<const CThing*> objects_list;
    world.PeekThingSearchTools().GetAllThings<CThing>(CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook>(), objects_list);
    for (std::list<const CThing*>::const_iterator it = objects_list.begin(); it != objects_list.end(); ++it)
    {
        const CThing* pthing = *it;
        if (IsThingAsPosBeingDrawn(pthing->GetPos()))
        {
            const CTCActionUseScriptedHook* ptc_scripted_hook;
            pthing->PeekTC(&ptc_scripted_hook);
            if (!ptc_scripted_hook->IsHiddenOnMiniMap())
            {
                CThing* pentrance = ptc_scripted_hook->GetPEntranceConnectedTo();
                if (IS_THING_ALIVE(pentrance))
                {
                    CUIMiniMapMarker marker;
                    marker.UIDefName = CCharString("UI_EXIT_MARKER");
                    marker.Region = PeekWorld().PeekWorldMap().GetRegionNumberFromName(region.GetName());
                    long connected_region_id = world_map.GetRegionNumberMapIsIn(world_map.GetMapNumberAt(pentrance->GetPos()));

                    if (core_quest_next_regions.find(connected_region_id) != core_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_CORE_MARKER");
                    }
                    else if (optional_quest_next_regions.find(connected_region_id) != optional_quest_next_regions.end())
                    {
                        marker.UIDefName = CCharString("UI_EXIT_OPTIONAL_MARKER");
                    }

                    psprite.Reset(pmanager->CreateComponent(marker.UIDefName, false));
                    psprite_real = (NUISystem::CSprite*)psprite.Get();
                    marker.UIDefName = CCharString("UI_EXIT_MARKER");
                    if (pthing->GetPhysicsTC())
                    {
                        marker.Angle = 1.0f - pthing->GetPhysicsTC()->GetFacingAngleXY();
                        psprite_real->SetAngle(marker.Angle);
                        if (ptc_scripted_hook->IsReversedOnMiniMap())
                        {
                            marker.Angle += 0.5f;
                            psprite_real->SetAngle(marker.Angle);
                        }
                    }
                    C2DVector relative_pos;
                    GetRelativePosOnMiniMap(region, pthing->GetPos(), relative_pos);
                    psprite->GetStates()[0].Position = relative_pos;
                    pmini_map->AddChild(psprite);
                    marker.Position = relative_pos;
                    marker.DefNameLength = marker.UIDefName.GetLength();
                    MiniMapMarkers.push_back(marker);
                }
            }
        }
    }
}
#undef for

static CThing* Card(const char* region, bool core, bool minimap, bool dead)
{
    CTCQuestCard* c = new CTCQuestCard; c->region = region; c->core = core; c->minimap = minimap;
    CThing* t = new CThing; t->card = c; t->dead = dead; return t;
}
static CThing* Exit(const char* connects, bool active, bool hidden, bool reversed, float facing, bool phys, float x, float y, const char* script)
{
    CTCDRegionExit* e = new CTCDRegionExit; e->connects = CCharString(connects); e->active = active; e->hidden = hidden; e->reversed = reversed;
    CThing* t = new CThing; t->exitd = e; t->pos.X = x; t->pos.Y = y; t->script = CCharString(script);
    if (phys) { t->phys = new CTCPhysicsBase; t->phys->facing = facing; }
    return t;
}
static CThing* Hook(CThing* entrance, bool hidden, bool reversed, float facing, bool phys, float x, float y)
{
    CTCActionUseScriptedHook* h = new CTCActionUseScriptedHook; h->entrance = entrance; h->hidden = hidden; h->reversed = reversed;
    CThing* t = new CThing; t->hook = h; t->pos.X = x; t->pos.Y = y;
    if (phys) { t->phys = new CTCPhysicsBase; t->phys->facing = facing; }
    return t;
}
static CThing* Entrance(float mapz, bool dead) { CThing* t = new CThing; t->pos.Z = mapz; t->dead = dead; return t; }
static bool near(float a, float b) { return std::fabs(a - b) < 1e-5f; }

int main()
{
    std::list<CIntelligentPointer<CThing> >& cards = CQuestManager::Get().cards;
    cards.push_back(CIntelligentPointer<CThing>(Card("5", true, false, false)));     // core: next 35
    cards.push_back(CIntelligentPointer<CThing>(Card("6", false, true, false)));     // optional on minimap: next 36
    cards.push_back(CIntelligentPointer<CThing>(Card("7", false, false, false)));    // optional, not on minimap: none
    cards.push_back(CIntelligentPointer<CThing>(Card("8", true, false, true)));      // dead: none
    cards.push_back(CIntelligentPointer<CThing>(Card("9", true, false, false)));     // no route (next 0): none
    cards.push_back(CIntelligentPointer<CThing>(Card("0", true, false, false)));     // no region: none
    cards.push_back(CIntelligentPointer<CThing>((CThing*)0));                        // null card
    g_exits.push_back(Exit("35", true, false, true, 0.25f, true, 2.0f, 4.0f, ""));             // core, reversed
    g_exits.push_back(Exit("36", true, false, false, 0.0f, false, 6.0f, 8.0f, "Gate"));        // optional, no physics
    g_exits.push_back(Exit("35", true, false, false, 0.5f, true, 10.0f, 12.0f, "NoQuestRoute")); // plain
    g_exits.push_back(Exit("35", true, false, false, 0.0f, true, 1.0f, 60.0f, ""));            // not drawn
    g_exits.push_back(Exit("35", false, false, false, 0.0f, true, 1.0f, 1.0f, ""));            // inactive
    g_exits.push_back(Exit("35", true, true, false, 0.0f, true, 1.0f, 1.0f, ""));              // hidden
    g_exits.push_back(Exit("77", true, false, false, 0.75f, true, 14.0f, 16.0f, ""));          // no route: plain
    g_hooks.push_back(Hook(Entrance(-965.0f, false), false, false, 0.1f, true, 20.0f, 24.0f)); // core (region 35)
    g_hooks.push_back(Hook(Entrance(-965.0f, false), true, false, 0.0f, true, 1.0f, 1.0f));    // hidden
    g_hooks.push_back(Hook(Entrance(-965.0f, true), false, false, 0.0f, true, 1.0f, 1.0f));    // dead entrance
    g_hooks.push_back(Hook(0, false, false, 0.0f, true, 1.0f, 1.0f));                          // no entrance
    g_hooks.push_back(Hook(Entrance(-964.0f, false), false, true, 0.2f, true, 28.0f, 32.0f));  // optional (36), reversed
    g_hooks.push_back(Hook(Entrance(-965.0f, false), false, false, 0.0f, true, 1.0f, 90.0f));  // not drawn

    CTCInventoryMap map; map.clipY = true;
    CRegion region; region.name = CCharString("3");
    NUISystem::CComponent minimap;
    map.ConstructRegionExitMarkers(&minimap, region);

    const char* created[6] = { "UI_EXIT_CORE_MARKER", "UI_EXIT_OPTIONAL_MARKER", "UI_EXIT_MARKER", "UI_EXIT_MARKER", "UI_EXIT_CORE_MARKER", "UI_EXIT_OPTIONAL_MARKER" };
    float angle[6] = { 1.25f, 0.0f, 0.5f, 0.25f, 0.9f, 1.3f };
    int angles[6] = { 2, 0, 1, 1, 1, 2 };
    float px[6] = { 1.0f, 3.0f, 5.0f, 7.0f, 10.0f, 14.0f }, py[6] = { 1.0f, 2.0f, 3.0f, 4.0f, 6.0f, 8.0f };
    check(map.MiniMapMarkers.size() == 6, "marker count");
    check(g_children.size() == 6, "child count");
    for (size_t i = 0; i < 6 && i < map.MiniMapMarkers.size() && i < g_children.size(); ++i) {
        const CTCInventoryMap::CUIMiniMapMarker& m = map.MiniMapMarkers[i];
        NUISystem::CComponent* c = g_children[i];
        check(c->def == created[i], "created name");
        check(m.UIDefName.s == "UI_EXIT_MARKER", "recorded name");
        check(m.DefNameLength == 14, "name length");
        check(m.Region == 3, "region");
        check(near(m.Angle, angle[i]), "marker angle");
        check(c->angles == angles[i], "SetAngle count");
        if (angles[i]) check(near(c->angle, angle[i]), "sprite angle");
        check(near(m.Position.X, px[i]) && near(m.Position.Y, py[i]), "marker position");
        check(near(c->states[0].Position.X, px[i]) && near(c->states[0].Position.Y, py[i]), "state position");
    }
    if (g_fail == 0) std::printf("005fe840_TEST PASS\n");
    return g_fail ? 1 : 0;
}