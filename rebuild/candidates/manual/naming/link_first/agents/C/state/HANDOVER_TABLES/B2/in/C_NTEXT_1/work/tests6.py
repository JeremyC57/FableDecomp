T['00518850']=(('CThingSearchTools::GetAllThings(filter, result) const -- the things that are in the scans and pass all three filters go behind the result','Every state byte, every answer of the filters, results with and without room.'),16,'''
extern "C" void __fastcall Function(const void* self, void*, void* const* filter, long** result);
struct Node { Node *next, *prev; unsigned char* thing; }; static unsigned char g_thing[3][0xA0]; static long g_tools, g_filter[3]; static Node* g_list; static int g_pass[3];
extern "C" void* __fastcall Classes(const void* self) { CHECK(self == &g_tools); return &g_list; }
static bool Ask(int which, const void* self, const void* thing) { int i = ((const unsigned char*)thing - g_thing[0]) / 0xA0; char text[8]; CHECK(self == &g_filter[which]); sprintf(text, "%d%c", i, 'a' + which); Log(text); return (g_pass[i] >> which & 1) != 0; }
extern "C" bool __fastcall Quest(const void* self, void*, const void* thing) { return Ask(0, self, thing); }
extern "C" bool __fastcall HasTC(const void* self, void*, const void* thing) { return Ask(1, self, thing); }
extern "C" bool __fastcall InArea(const void* self, void*, const void* thing) { return Ask(2, self, thing); }
ALT ?PeekClassList@CThingSearchTools@@ = Classes/4
ALT ??RCThingFilter_IsInQuestOrNullQuest@@QBE_NABVCThing@@@Z = Quest/12
ALT ??RCThingFilter_HasTC@@QBE_NABVCThing@@@Z = HasTC/12
ALT ??RCThingFilter_InArea@@QBE_NABVCThing@@@Z = InArea/12
int main()
{
    void* filter[3] = { &g_filter[0], &g_filter[1], &g_filter[2] }; Node head, node[3]; int i, round; g_list = &head;
    for (round = 0; round < 256 + 512; ++round) for (int room = 0; room < 3; ++room) {
        const int count = round < 256 ? 3 : (round >> 6) % 4; Node* last = &head; for (i = 0; i < count; ++i) { node[i].thing = g_thing[i]; last->next = &node[i]; node[i].prev = last; last = &node[i]; } last->next = &head; head.prev = last;
        char want[80]; long expected[4]; int n = 1; want[0] = 0; expected[0] = 7;
        for (i = 0; i < 3; ++i) { const int state = round < 256 ? (round + i * 85) & 255 : 0x8C | (i & 1) << 4; memset(g_thing[i], round & 1 ? 0xFF : 0, 0xA0); g_thing[i][0x91] = (unsigned char)state; g_pass[i] = round < 256 ? 7 : (round >> i) & 7; if (i >= count || (state & 0x2D) != 0x0C) continue;
            for (int f = 0; f < 3; ++f) { sprintf(want + strlen(want), "%d%c ", i, 'a' + f); if (!(g_pass[i] >> f & 1)) break; } if (g_pass[i] == 7) expected[n++] = (long)g_thing[i]; }
        long* result[4]; result[0] = (long*)malloc(4 * (1 + room)); result[0][0] = 7; result[1] = result[0] + 1; result[2] = result[0] + 1 + room; result[3] = (long*)0x5A5A5A5A; Dirty(); Function(&g_tools, 0, filter, result);
        EXPECT(want); CHECK(result[1] - result[0] == n && result[2] >= result[1] && result[3] == (long*)0x5A5A5A5A); for (i = 0; i < n; ++i) CHECK(result[0][i] == expected[i]); free(result[0]);
    }
}
''')
T['00523540']=(('CThingManager::CThingManager(..) -- the class factory for 16 types, the parts of the world, empty lists, unique ids from 1, a draw distance of 60','Every byte of the object that the constructor writes; three empty maps with heads of 0x20, 0x28 and 0x20 bytes; the order of the calls.'),44,'''
#include <malloc.h>
extern "C" void* __fastcall Function(void* self, void*, const void* component, const void* definitions, void* world, void* players, void* navigators, unsigned long* seed, unsigned long, unsigned long, unsigned long);
static unsigned char g_manager[0x100], g_model[0x100]; static void* g_table[16]; static struct { void** table; long word[5]; void* environment; } g_world; static long g_map, g_environment;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void* __fastcall WorldMap(const void* self) { CHECK(self == &g_world); Log("map"); return &g_map; }
extern "C" void* __fastcall Factory(void* self, void*, unsigned char types) { CHECK(self == g_manager && types == 16); At<long>(g_manager, 0) = 1; Log("factory"); return self; }
extern "C" void* __fastcall Name(void* self) { CHECK(self == g_manager + 0xE0); At<long>(self, 0) = 0x1234; Log("name"); return self; }
extern "C" void __fastcall Current(void* manager) { CHECK(manager == g_manager); Log("current"); }
extern "C" void __fastcall Types(void* self) { CHECK(self == g_manager && At<long>(g_manager, 0x7C) == 60); Log("types"); }
ALT ??0CClassFactory@@IAE@E@Z = Factory/12
ALT ??0CCharString@@QAE@XZ = Name/4
ALT ?SetCurrentThingManager@CThing@@SIXAAVCThingManager@@@Z = Current/4
ALT ?InitThingTypes@CThingManager@@QAEXXZ = Types/4
int main()
{
    long component, definitions, players, navigators; unsigned long seed; int i; for (i = 0; i < 16; ++i) g_table[i] = (void*)Wrong; g_table[12] = (void*)WorldMap; g_world.table = g_table; g_world.environment = &g_environment;
    memset(g_manager, 0x5A, sizeof g_manager); Litter(0x20); Litter(0x28); Dirty(); CHECK(Function(g_manager, 0, &component, &definitions, &g_world, &players, &navigators, &seed, 1, 2, 3) == g_manager); EXPECT("factory map name current types ");
    memset(g_model, 0x5A, sizeof g_model); static const unsigned char zero[] = { 0x3C, 24, 0x54, 2, 0x5C, 4, 0x6C, 4, 0x70, 10, 0x84, 20, 0x98, 2, 0x9B, 2, 0xA0, 24, 0xBC, 4, 0xC8, 1, 0xD0, 4 }; for (i = 0; i < (int)sizeof zero; i += 2) memset(g_model + zero[i], 0, zero[i + 1]);
    void* parts[] = { &component, &definitions, &g_world, &g_map, &seed, &players, &navigators, &g_environment }; memcpy(g_model + 0x1C, parts, sizeof parts); At<long>(g_model, 0x68) = 1; At<long>(g_model, 0x7C) = 60; At<long>(g_model, 0x80) = 1; At<long>(g_model, 0xC4) = 2; At<long>(g_model, 0xE0) = 0x1234;
    CHECK(At<long>(g_manager, 0) != 1); At<long>(g_model, 0) = At<long>(g_manager, 0); static const int maps[] = { 0x58, 0x20, 0xB8, 0x28, 0xCC, 0x20 };
    for (i = 0; i < 6; i += 2) { long* head = At<long*>(g_manager, maps[i]); At<long*>(g_model, maps[i]) = head; CHECK(head && _msize(head) == (unsigned int)maps[i + 1] && !(head[0] & 0xFF) && !head[1] && head[2] == (long)head && head[3] == (long)head); }
    for (i = 0; i < 0x100; ++i) if (g_manager[i] != g_model[i]) { printf("byte +%x\\n", i); ++g_fails; }
}
''')
T['004c0240']=(('NGraphicAppearance::CTCGraphicAppearance::SetPMeshEffect(effect, for carried items, for weapons, inherited, priority, owner) -- the entry of the owner in the map, the same for what the thing carries, a new drawing','Every combination of the three flags, weapon or not, with and without an effect and an old entry; the counts of the effects; the answer of each carried thing.'),32,'''
extern "C" void __fastcall Function(void* self, void*, void* effect, bool items, bool weapons, bool inherited, long priority, void* owner);
'''+SELF_MAP+'''struct Effect { void** table; long count; }; static Effect g_effect, g_old; static void* g_table[2]; static unsigned char g_thing[4][0xA0], g_appearance[4][0x60]; static long g_owner, g_carrying[3]; static struct Mesh { Effect* effect; long priority; bool items, weapons, inherited; unsigned char rest; } g_entry[4]; static int g_carried, g_large;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Delete(Effect* self) { CHECK(self->table == g_table && self->count == 0); Log(self == &g_old ? "delete-old" : "delete"); }
static void Say(char what, int which) { char text[8]; sprintf(text, "%c%d", what, which); Log(text); }
extern "C" void __fastcall ClearEffect(unsigned char* self, void*, void* owner) { CHECK(owner == &g_owner); Say('c', (self - g_appearance[0]) / 0x60); }
extern "C" void* __fastcall Entry_(unsigned char* self, void*, void* const* owner) { int i = (self - g_appearance[0]) / 0x60; CHECK(self == g_appearance[i] + 0x0C && *owner == &g_owner); Say('e', i); return &g_entry[i]; }
extern "C" void __fastcall Carried(const void* self, void*, long** things) { CHECK(self == &g_carrying[1] && !things[0] && !things[1] && !things[2]); Log("all"); if (!g_carried) return; things[0] = (long*)malloc((g_carried + g_large) * 4); if (!things[0]) { CHECK(!"no memory"); return; } for (int i = 0; i < g_carried; ++i) things[0][i] = (long)g_thing[i + 1]; things[1] = things[2] = things[0] + g_carried; }
extern "C" void __fastcall Render(unsigned char* self) { Say('r', (self - g_thing[0]) / 0xA0); }
ALT ?ClearMeshEffect@CTCGraphicAppearance@NGraphicAppearance@@QAEXPAX@Z = ClearEffect/12
ALT ??A?$map@PAXUCMeshEffectPriorityEntry@ = Entry_/12
ALT ?GetAllCarriedThings@CTCCarrying@@ = Carried/12
ALT ?AddToRenderList@CThing@@QAEXXZ = Render/4
int main()
{
    g_table[0] = (void*)Wrong; g_table[1] = (void*)Delete; Entry part[4][5];
    for (int flags = 0; flags < 64; ++flags) for (g_carried = 0; g_carried < 4; ++g_carried) for (int old = 0; old < 3; ++old) for (int carrier = 0; carrier < 2; ++carrier) {
        const bool items = flags & 1, weapons = (flags & 2) != 0, inherited = (flags & 4) != 0, weapon = (flags & 8) != 0, with = (flags & 16) != 0, plain = (flags & 32) != 0; int i; char want[200]; want[0] = 0; g_effect.table = g_old.table = g_table; const int base = old || g_carried == 1 ? 10 : 0; g_effect.count = base; g_old.count = old == 1 ? 1 : 50;
        for (i = 0; i < 4; ++i) { memset(g_thing[i], (flags * 5 + g_carried + old + (flags >> 3)) & 1 ? 0xFF : 0, 0xA0); memset(g_appearance[i], 0x5A, 0x60); At<void*>(g_appearance[i], 4) = g_thing[i]; g_appearance[i][0x58] = 1; SetBit(g_thing[i], 0x48, i ? (i == 2) != plain : weapon); SetBit(g_thing[i], 0x5B, i != 3 || plain); SetBit(g_thing[i], 0x46, !i && carrier);
            static const long types[] = { 0x45, 0x46, 0x47, 0x5A, 0x5B }; for (int p = 0; p < 5; ++p) { part[i][p].type = types[p]; part[i][p].component = p < 3 ? (void*)&g_carrying[p] : p == 4 ? (void*)g_appearance[i] : (void*)0; } SetMap(g_thing[i], part[i], 5); memset(&g_entry[i], 0x5A, sizeof(Mesh)); g_entry[i].effect = old == 1 && i ? 0 : old ? &g_old : 0; if (old == 2 && !i) g_entry[i].effect = &g_effect; }
        int kept = 0; bool first = true; for (i = 0; i < 4; ++i) { const bool is_weapon = i ? (i == 2) != plain : weapon; if (i && (!items || !carrier || i > g_carried || (!weapons && is_weapon) || (i == 3 && !plain))) continue;
            if (i && first) { strcat(want, "all "); first = false; } if (weapons || !is_weapon) { if (!with) sprintf(want + strlen(want), "c%d ", i); sprintf(want + strlen(want), "e%d ", i); if (!i && old == 1) strcat(want, "delete-old "); ++kept; } if (i) sprintf(want + strlen(want), "r%d ", i); }
        if (first && items && carrier) strcat(want, "all "); strcat(want, "r0 "); if (with) ++g_effect.count;
        Dirty(); Function(g_appearance[0], 0, with ? &g_effect : 0, items, weapons, inherited, 3, &g_owner); if (with && base + kept == 0) strcat(want, "delete "); EXPECT(want); int held = base; for (i = 0; i < 4; ++i) { const bool is_weapon = i ? (i == 2) != plain : weapon, reached = !i || (items && carrier && i <= g_carried && (weapons || !is_weapon) && (i != 3 || plain)), set = reached && (weapons || !is_weapon);
            if (set) CHECK(g_entry[i].effect == (with ? &g_effect : 0) && g_entry[i].priority == 3 && g_entry[i].items == items && g_entry[i].weapons == weapons && g_entry[i].inherited == (i ? true : inherited)); else CHECK(g_entry[i].priority == 0x5A5A5A5A); if (set && with && !(old == 2 && !i)) ++held; if (set && !with && old == 2 && !i) --held; CHECK(g_appearance[i][0x58] == (reached ? 5 : 1)); }
        CHECK(g_effect.count == held);
    }
    g_carried = 1; g_large = 0x200000; At<void*>(g_appearance[0], 4) = g_thing[0]; for (int round = 0; round < 600 && !g_fails; ++round) { g_effect.count = 100000; SetBit(g_thing[0], 0x46, true); Function(g_appearance[0], 0, &g_effect, true, true, false, 1, &g_owner); g_log[0] = 0; }      // the list of 8 MB is given back each time
}
''')
T['00703590']=(('CThingObject::DrawPreparePrimitivesForRendering(info) -- weapon trail, stock item, tavern game, then the graphic appearance at the place of the carrier or at its own','Every combination of the components, with numbers just below and above in the map; carried or not; the two interpolators go from call to call and are destroyed.'),12,'''
extern "C" bool __fastcall Function(void* self, void*, const void* info);
extern "C" { bool g_trails[2]; }
'''+SELF_MAP+'''static unsigned char g_thing[0xA0]; static struct { long word; float time; } g_info = { 0, 0.625f }; static void *g_table[0x30], *g_physicsTable[0x30]; static struct Part { void** table; long rest[3]; void* carrier; } g_part[16]; static void** g_physics = g_physicsTable; static long g_appearance; static bool g_base; static unsigned char *g_position, *g_orientation; static int g_made;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall PartDraw(Part* self, void*, const void* info) { CHECK(info == &g_info); Log(self == &g_part[4] ? "stock" : self == &g_part[13] ? "game" : "?"); }
static void __fastcall SetPosition(void* self, void*, const void* position) { CHECK(self == &g_physics && position == g_position + 0x10); Log("setpos"); }
static void __fastcall SetSet(void* self, void*, const void* set) { CHECK(self == &g_physics && set == g_orientation + 0x1C); Log("setrhs"); }
extern "C" bool __fastcall Base(void* self, void*, const void* info) { CHECK(self == g_thing && info == &g_info); Log("base"); return g_base; }
extern "C" void __fastcall Trail(const Part* self, void*, const void* info) { CHECK(self == &g_part[1] && info == &g_info); Log("trail"); }
extern "C" void* __fastcall Construct(unsigned char* self) { if (g_made++) g_orientation = self; else g_position = self; At<long>(self, 0) = 1; return self; }
extern "C" void __fastcall Destroy(unsigned char* self) { CHECK(self == (--g_made ? g_orientation : g_position)); }
extern "C" bool __fastcall CarriedInfo(const Part* self, void*, void* position, void* orientation, float time) { CHECK(self == &g_part[7] && position == g_position && orientation == g_orientation && time == 0.625f && At<long>(g_position, 0) != 1 && At<long>(g_orientation, 0) != 1); Log("carried"); return true; }
extern "C" void __fastcall Particles(Part* self, void*, float time) { CHECK(self == &g_part[10] && time == 0.625f); Log("particles"); }
extern "C" void __fastcall OwnPosition(const void* self, void*, void* position) { CHECK(self == &g_physics && position == g_position); Log("ownpos"); }
extern "C" void __fastcall OwnOrientation(const void* self, void*, void* orientation) { CHECK(self == &g_physics && orientation == g_orientation); Log("ownrhs"); }
extern "C" void __fastcall Draw(void* self, void*, const void* info, const void* position, const void* orientation) { CHECK(self == &g_appearance && info == &g_info && position == g_position && orientation == g_orientation && g_made == 2); Log("draw"); }
ALTD ?GDrawWeaponTrails@@3_NA = g_trails
ALT ?DrawPreparePrimitivesForRendering@CThingPhysical@@ = Base/12
ALT ?DrawAddWeaponTrails@CTCWeaponTrail@@ = Trail/12
ALT ??0CBaseClass@@QAE@XZ = Construct/4
ALT ??1CBaseClass@@UAE@XZ = Destroy/4
ALT ?GetCarriedPositionInfo@CTCCarryable@@QBE_NAAVC3DPositionInterpolator@@ = CarriedInfo/20
ALT ?UpdateAttachedParticles@CTCParticleAttachmentTracker@@ = Particles/12
ALT ?GetPositionInterpolator@CTCPhysicsBase@@ = OwnPosition/12
ALT ?GetOrientationInterpolator@CTCPhysicsBase@@ = OwnOrientation/12
ALT ?Draw@CTCGraphicAppearance@NGraphicAppearance@@ = Draw/20
int main()
{
    static const long types[] = { 0x46, 0x47, 0x48, 0x4B, 0x4C, 0x4D, 0x53, 0x54, 0x55, 0xCE, 0xCF, 0xD0, 0xD7, 0xD8, 0xD9 }; static const int parts[] = { 6, 7, 8, 0, 1, 2, 3, 4, 5, 12, 13, 14, 9, 10, 11 }; Entry entry[15]; int i;
    for (i = 0; i < 0x30; ++i) g_table[i] = g_physicsTable[i] = (void*)Wrong; g_table[0x2C / 4] = (void*)PartDraw; g_physicsTable[31] = (void*)SetPosition; g_physicsTable[32] = (void*)SetSet; for (i = 0; i < 15; ++i) { entry[i].type = types[i]; entry[i].component = &g_part[parts[i]]; g_part[i].table = g_table; }
    for (int k = 0; k < 512; ++k) { const bool trails = k & 1, trail = (k & 2) != 0, stock = (k & 4) != 0, game = (k & 8) != 0, carryable = (k & 16) != 0, carried = (k & 32) != 0, particles = (k & 64) != 0, look = (k & 128) != 0; g_base = (k & 256) == 0; memset(g_thing, k & 1 ? 0xFF : 0, sizeof g_thing); g_trails[0] = trails; g_trails[1] = !trails; g_made = 0;
        SetBit(g_thing, 0x4C, trail); SetBit(g_thing, 0x54, stock); SetBit(g_thing, 0xCF, game); SetBit(g_thing, 0x47, carryable); SetBit(g_thing, 0xD8, particles); SetMap(g_thing, entry, 15); g_part[7].carrier = carried ? &g_part[0] : 0; At<void*>(g_thing, 0x60) = &g_physics; At<void*>(g_thing, 0x64) = look ? &g_appearance : 0;
        char want[200]; strcpy(want, "base "); if (g_base) { if (trails && trail) strcat(want, "trail "); if (stock) strcat(want, "stock "); if (game) strcat(want, "game "); if (carryable && carried) { strcat(want, "carried setpos setrhs "); if (particles) strcat(want, "particles "); } else strcat(want, "ownpos ownrhs "); if (look) strcat(want, "draw "); }
        Dirty(); CHECK(Function(g_thing, 0, &g_info) == g_base && g_made == 0); EXPECT(want); }
}
''')
T['00690480']=(('CInputProcessInGameMenu::ProcessInput(event, processed) -- sticks and keys while the in-game menu is open','Both sticks at nine places in both directions; pressed and held keys with every state of the menu; the event that opens the inventory; a menu with a save game index takes nothing.'),16,'''
extern "C" void __fastcall Function(void* self, void*, const void* event, void* processed);
extern "C" { unsigned long g_cookie = 0x1234; void* g_component[2]; }
static unsigned char g_self[0x30], g_menu[0xD0], g_hero[0xA0], g_game[0x20]; static void* g_uiTable[2]; static void** g_ui = g_uiTable; static long g_event, g_processed, g_players, g_player, g_type, g_action; static float g_x, g_y; static bool g_pressed, g_held, g_slider, g_quit, g_save, g_load; static void* g_controlled; static unsigned char g_sent[0x28];
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall SetEvent(void* self, void*, long event) { char text[16]; CHECK(self == &g_ui); sprintf(text, "ui%ld", event); Log(text); }
extern "C" long __fastcall GetType(const void* self) { CHECK(self == &g_event); return g_type; }
extern "C" void* __fastcall Stick(const void* self, void*, float* result) { CHECK(self == &g_event); result[0] = g_x; result[1] = g_y; return result; }
extern "C" void* __fastcall Instance() { return &g_ui; }
extern "C" void __fastcall Done(void* self) { CHECK(self == &g_processed); Log("done"); }
extern "C" bool __fastcall Pressed(const void* self, void*, const void* event) { CHECK(self == g_self && event == &g_event); return g_pressed; }
extern "C" bool __fastcall Held(const void* self, void*, const void* event) { CHECK(self == g_self && event == &g_event); return g_held; }
extern "C" bool __fastcall IsAction(const void* self, void*, long action, const void* event) { CHECK(self == g_self && event == &g_event); return action == g_action; }
#define MENU(name, flag) extern "C" bool __fastcall name(const void* self) { CHECK(self == g_menu); return flag; }
MENU(Slider, g_slider) MENU(Quit, g_quit) MENU(Save, g_save) MENU(Load, g_load)
extern "C" void __fastcall CloseMenu(void* self) { CHECK(self == g_menu); Log("close"); }
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_players); return &g_player; }
extern "C" void* __fastcall Controlled(const void* self) { CHECK(self == &g_player); return g_controlled; }
extern "C" void __fastcall AddData(unsigned char* self, void*, long size, const void* data) { CHECK(size == 4 && self[0x25] == 0); memcpy(self + 5, data, 4); self[0x25] = 4; Log("data"); }
extern "C" void __fastcall AddEvent(void* self, void*, const void* event) { CHECK(self == g_game); memcpy(g_sent, event, 0x28); Log("event"); }
extern "C" void __fastcall CheckCookie(unsigned long cookie) { CHECK(cookie == g_cookie); }
ALTD ___security_cookie = g_cookie
ALT @__security_check_cookie@4 = CheckCookie/4
ALT ?GetType@CInputEvent@@ = GetType/4
ALT ?GetJoystickPosition@CInputEvent@@ = Stick/12
ALT ?GetInstance@CManager@NUISystem@@ = Instance/0
ALT ?SetAsPerformedEvent@CProcessedInput@@ = Done/4
ALT ?IsEventButtonPressed@CInputProcessGameBase@@ = Pressed/12
ALT ?IsEventButtonHeld@CInputProcessGameBase@@ = Held/12
ALT ?IsEventGameAction@CInputProcessGameBase@@ = IsAction/16
ALT ?IsAnySliderReceivingInput@ = Slider/4
ALT ?IsQuitMenuReceivingInput@ = Quit/4
ALT ?IsSaveMenuReceivingInput@ = Save/4
ALT ?IsLoadMenuReceivingInput@ = Load/4
ALT ?CloseInGameMenuViaGameEvent@ = CloseMenu/4
ALTD ?PMainGameComponent@CMainGameComponent@@1PAV1@A = g_component
ALT ?GetMainPlayer@CPlayerManager@@ = MainPlayer/4
ALT ?GetPControlledCreature@CPlayer@@ = Controlled/4
ALT ?AddData@CGameEvent@@QAEXJPBX@Z = AddData/16
ALT ?AddGameEvent@CMainGameComponent@@ = AddEvent/12
int main()
{
    static const float places[] = { -1.0f, -0.61f, -0.6f, -0.59f, 0.0f, 0.59f, 0.6f, 0.61f, 1.0f }; int i, x, y; g_uiTable[0] = (void*)SetEvent; g_uiTable[1] = (void*)Wrong; At<void*>(g_self, 0x28) = g_menu; g_component[0] = g_game; At<void*>(g_game, 0x1C) = &g_players;
    for (int index = -1; index < 2; ++index) { At<long>(g_menu, 0xC8) = index; const bool open = index == -1;
        for (g_type = 17; g_type < 19; ++g_type) for (x = 0; x < 9; ++x) for (y = 0; y < 9; ++y) { char want[80]; want[0] = 0; g_x = places[x]; g_y = places[y]; const bool left = g_type == 17; if (open) { if (y > 6) strcat(want, left ? "ui1 done " : "ui7 done "); else if (y < 2) strcat(want, left ? "ui0 done " : "ui6 done "); if (left && x > 6) strcat(want, "ui21 done "); else if (left && x < 2) strcat(want, "ui20 done "); }
            Dirty(); Function(g_self, 0, &g_event, &g_processed); EXPECT(want); }
        for (g_type = 0; g_type < 20; ++g_type) if (g_type != 17 && g_type != 18) for (g_action = 0; g_action < 45; ++g_action) for (int state = 0; state < 64; ++state) { char want[80]; want[0] = 0; g_pressed = state & 1; g_held = (state & 2) != 0; g_slider = (state & 4) != 0; g_quit = (state & 8) != 0; g_save = (state & 16) != 0; g_load = (state & 32) != 0;
            const int hero = (state + g_type) % 3; g_controlled = hero ? g_hero : 0; memset(g_hero, 0x7A, sizeof g_hero); g_hero[0x91] = (unsigned char)(hero == 2 ? 0x7A : 0x7B); g_hero[0x90] = 3; const char* menu = g_slider ? "s" : g_quit || g_save || g_load ? "n" : "m"; memset(g_sent, 0, sizeof g_sent);
            if (open && (g_pressed || g_held)) { if (g_action == 37) strcpy(want, "ui0 done "); else if (g_action == 38) strcpy(want, "ui1 done "); else if (g_pressed) { if (g_action == 39) strcpy(want, *menu == 's' ? "ui20 done " : *menu == 'm' ? "ui5 done " : "done "); else if (g_action == 40) strcpy(want, *menu == 's' ? "ui21 done " : *menu == 'm' ? "ui4 done " : "done "); else if (g_action == 33) strcpy(want, "ui4 done "); else if (g_action == 34) strcpy(want, "ui5 done "); else if (g_action == 3) strcpy(want, "close done "); else if (g_action == 2) strcpy(want, hero == 2 ? "close data event done " : "close done "); } }
            Dirty(); Function(g_self, 0, &g_event, &g_processed); EXPECT(want); if (strstr(want, "event")) CHECK(At<long>(g_sent, 0) == 26 && g_sent[4] == 3 && At<long>(g_sent, 5) == 4 && g_sent[0x25] == 4 && g_sent[0x26] == 1 && g_sent[0x27] == 0); }
    }
}
''')
