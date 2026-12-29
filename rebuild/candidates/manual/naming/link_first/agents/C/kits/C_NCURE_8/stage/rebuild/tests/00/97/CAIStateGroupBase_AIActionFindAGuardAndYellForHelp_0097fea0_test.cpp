// Links the row's object: CAIStateGroupBase::AIAction_FindAGuardAndYellForHelp. The nearest free guard is taken; while the creature runs to it the speech is said once,
// an apology of the hero ends the action (crimes gone, a deed posted) and the message goes out again after 0.8 of its life; with the guard (or an enemy village)
// the crimes are reported. The engine is bound here and driven by a script; every case compares the calls in their order with a plain model.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Ptr { void** Table; void* Item; };                            // CBaseIntelligentPointer: the table, the item
struct Vec { char *first, *last, *end; };
static int g_made = 0, g_set = 0, g_gone = 0, g_deleted = 0; static void* g_baseTable[4]; static const void* g_lastGone = 0;
extern "C" void* PointerTable[]; extern "C" void* ThingTable[];
extern "C" Ptr* __fastcall BaseMake(Ptr* self, int) { ++g_made; self->Table = g_baseTable; self->Item = 0; return self; }
extern "C" void* __fastcall GetItem(const Ptr* self, int) { return self->Item; }
extern "C" void __fastcall SetItem(Ptr* self, int, void* item) { CHECK(self->Table == PointerTable || self->Table == ThingTable); ++g_set; self->Item = item; }
extern "C" void __fastcall BaseGone(Ptr* self, int) { ++g_gone; g_lastGone = self; self->Table = 0; }
static void* Thing(int i) { return (void*)(0x1000 + i * 0x10); }
static bool Is(const Ptr& p, void* item) { return p.Table == PointerTable && p.Item == item; }
template <class T> static T& At(void* base, int offset) { return *(T*)((char*)base + offset); }
struct Def { void** Table; long References; long Fill[5]; void* Manager; long Rest[16]; };       // a definition: table, count, +0x1C the definition manager
static long g_deletes = 0; static const void* g_deletedDef = 0;
static int __fastcall WrongSlot(void*, int) { CHECK(!"slot"); return 0; }
static void __fastcall DeleteDef(Def* self, int) { CHECK(self->References == 0); ++g_deletes; g_deletedDef = self; }
static int g_strings = 0, g_stringsGone = 0; static const char* g_text;
extern "C" const char** __fastcall StringMake(const char** self, int, const char* text, long size) { CHECK(size == -1); ++g_strings; g_text = text; *self = text; return self; }
extern "C" void __fastcall StringGone(const char** self, int) { ++g_stringsGone; *self = 0; }
static long g_ifaces[8][2]; static int g_ifaceCount;
static void Interface(unsigned char* thing, long (*map)[2], int n, const long* types, void* const* components)      // the interface map (+0x44) of a thing and its bits (+0x20)
{
    int i; std::memset(thing + 0x20, 0, 0x24); At<void*>(thing, 0x44) = map; At<void*>(thing, 0x48) = map + n;
    for (i = 0; i < n; ++i) { map[i][0] = types[i]; map[i][1] = (long)components[i]; thing[0x20 + types[i] / 8] |= 1 << (types[i] % 8); }
}
struct Link { Link *Next, *Previous; void* Item; };
extern "C" long __fastcall Row(void* self, int, float x, float y, float z, unsigned long crime, bool flag);                        // the row's function
#pragma comment(linker, "/alternatename:@Row@28=?AIAction_FindAGuardAndYellForHelp@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@VC3DVector@@K_N@Z")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@BaseMake@8")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@8")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@BaseGone@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_GameComponent")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PlaceOf@8")
#pragma comment(linker, "/alternatename:?PeekPos@CThingPhysical@@QBEABVC3DVector@@XZ=@PlaceOf@8")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptedControl@@QBE_NABVCThing@@@Z=@Scripted@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_AICreatureHasProperty@@QBE_NABVCThingAICreature@@@Z=@Able@12")
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@DefOf@16")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@ListOf@12")
#pragma comment(linker, "/alternatename:?ReportAllCrimes@CTCCreatureOpinionOfHero@@QAEXPAV1@@Z=@Report@12")
#pragma comment(linker, "/alternatename:?ClearAttackedByCreature@CThingCreatureBase@@QAEXXZ=@Forget@8")
#pragma comment(linker, "/alternatename:?IsHeroCriminal@CTCVillage@@QAE_NXZ=@Criminal@8")
#pragma comment(linker, "/alternatename:?PostDeed@CTCHeroOpinionDeedLog@@QAEJW4EOpinionDeedType@@ABVC3DVector@@PBVCThing@@PAVCThingAICreature@@W4EOpinionPostDeedType@@_N5PBVCFaction@@5J@Z=@PostDeed@48")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@HeroOf@8")
#pragma comment(linker, "/alternatename:?PeekMyPlayer@CWorld@@QBEPBVCPlayer@@XZ=@MyPlayer@8")
#pragma comment(linker, "/alternatename:?NotifyHasApologised@CTCVillage@@QAEXXZ=@Apologised@8")
#pragma comment(linker, "/alternatename:?RemoveCrimeIfApologisable@CTCVillage@@QAEXJ@Z=@RemoveCrime@12")
#pragma comment(linker, "/alternatename:?RemoveApologiseableCrimes@CTCVillage@@QAEXJ@Z=@RemoveCrimes@12")
#pragma comment(linker, "/alternatename:?RemoveEvent@CTCEntityEvents@@QAEXAAVCEventBase@NEntityEvents@@@Z=@RemoveEvent@12")
#pragma comment(linker, "/alternatename:?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@ABVCMessageEventDef@@ABVC3DVector@@PAVCThing@@2J@Z=@AddMessage@28")
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@WorldOf@8")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:??8CDefString@@QBE_NPBD@Z=@NameIs@12")
#pragma comment(linker, "/alternatename:?StopSpeaking@NCreatureAI@@YIXAAVCThingCreatureBase@@@Z=@StopSpeaking@4")
#pragma comment(linker, "/alternatename:?IsStopping@CAIStateGroupBase@@IBE_NXZ=@Stopping@8")
#pragma comment(linker, "/alternatename:?PlayAISpeech@CTCTalk@@QAE?AW4ESpeechPlaybackResult@1@ABVCCharString@@_NW4EDialogueLayer@NSpeechGainManager@@11@Z=@Say@28")
#pragma comment(linker, "/alternatename:?AIAction_MoveToThingProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@V?$CIntelligentPointer@$$CBVCThing@@@@MAA_NW4EMovementType@@_N444M@Z=@MoveTo@52")
#pragma comment(linker, "/alternatename:?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ=@VillageOf@8")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@ToolsOf@8")
#pragma comment(linker, "/alternatename:?PeekDefinitionManager@CAIStateGroupBase@@IBEABVCGameDefinitionManager@@XZ=@ManagerOf@8")
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }     // what the object names beside: tables and copies
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@VCThingAICreature@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z=_Never")
#pragma comment(linker, "/alternatename:_PointerTable=??_7?$CIntelligentPointer@VCThingAICreature@@@@6B@")
#pragma comment(linker, "/alternatename:_ThingTable=??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@")
enum { ROUNDS = 6, GUARDS = 4, EVENTS = 3 }; static unsigned char g_creature[0x100], g_hero[0x100], g_guards[GUARDS][0x100], g_villages[2][0x100]; static char g_member, g_members[GUARDS], g_talk, g_opinion, g_opinions[GUARDS], g_deeds, g_manager, g_tools, g_player, g_messages; static long g_maps0[2 + GUARDS][4][2];
static void *g_self[4], *g_brain[8], *g_game[12], *g_world[32], *g_eventsOf[8]; static long g_events[EVENTS][8]; static Def g_message, g_expressions[EVENTS]; static bool g_known, g_scripted[GUARDS], g_able[GUARDS], g_valid, g_criminal, g_guardVillage; static int g_round, g_guard, g_says, g_stops, g_apology, g_apologist; static void* g_heroNow;
static struct Round { bool Village, Enemy, Moving; long Result, Frame, Later; } g_rounds[ROUNDS]; static long g_speeches[8]; static bool g_stopping[8], g_second; static long g_kinds[EVENTS]; extern "C" { void* GameComponent; }
static char g_log[512], g_want[512]; static int g_logs, g_wants; static void Log(char c) { if (g_logs < 500) g_log[g_logs++] = c; g_log[g_logs] = 0; } static void Want(char c) { if (g_wants < 500) g_want[g_wants++] = c; g_want[g_wants] = 0; }
static Link g_things, g_thingLinks[GUARDS], g_eventList, g_eventLinks[EVENTS]; static void* g_list = &g_things;
extern "C" void* __fastcall ManagerOf(void* self, int) { CHECK(self == g_self); return &g_manager; }
extern "C" Def** __fastcall DefOf(void* self, int, Def** result, const char* const* name) { CHECK(self == &g_manager && std::strcmp(*name, "STANDARD_MESSAGE_EVENT_YELL_FOR_HELP") == 0); *result = g_known ? &g_message : 0; if (g_known) ++g_message.References; return result; }
extern "C" void* __fastcall ToolsOf(void* self, int) { CHECK(self == g_self); return &g_tools; }
extern "C" void* __fastcall ListOf(void* self, int, long level) { CHECK(self == &g_tools && level == 1); return &g_list; }
extern "C" bool __fastcall Scripted(const bool* self, int, void* thing) { CHECK(*self); return g_scripted[((unsigned char*)thing - g_guards[0]) / 0x100]; }
extern "C" bool __fastcall Able(const long* self, int, void* thing) { CHECK(*self == 3); return g_able[((unsigned char*)thing - g_guards[0]) / 0x100]; }
extern "C" const float* __fastcall PlaceOf(void* self, int) { return (float*)((char*)self + 0xA0); }
extern "C" void* __fastcall VillageOf(void* self, int) { if (self == &g_member) { ++g_round; g_second = false; CHECK(g_round < ROUNDS); g_villages[0][0x7C] = g_rounds[g_round].Enemy; return g_rounds[g_round].Village ? g_villages[0] : 0; } CHECK(self == g_members + g_guard); Log('v'); return g_guardVillage ? g_villages[1] : 0; }
extern "C" long __fastcall MoveTo(void* self, int, long repeat, Ptr target, float near_, bool* moving, long kind, bool a, bool b, bool c, bool d, float e)
{ CHECK(self == g_self && repeat == 2 && target.Table == ThingTable && target.Item == g_guards[g_guard] && near_ == 2.0f && !*moving && kind == 5 && a && !b && c && d && e == 0); BaseGone(&target, 0); *moving = g_rounds[g_round].Moving; Log('m'); return g_rounds[g_round].Result; }
extern "C" long __fastcall Say(void* self, int, const char* const* text, bool a, long layer, bool b, bool c) { CHECK(self == &g_talk && std::strcmp(*text, "TEXT_AI_CRIME_RUN_TO_GUARDS") == 0 && !a && layer == 1 && !b && c && g_says < 8); Log('s'); return g_speeches[g_says++]; }
extern "C" bool __fastcall Stopping(void* self, int) { CHECK(self == g_self && g_stops < 8); Log('?'); return g_stopping[g_stops++]; }
extern "C" void __fastcall StopSpeaking(void* creature) { CHECK(creature == g_creature); Log('q'); }
static void __fastcall Suspend(void* self, int) { CHECK(self == g_brain); Log('z'); }
static bool __fastcall Valid(void* self, int) { CHECK(self == g_self); return g_valid; }
static long __fastcall KindOf(void* self, int) { return g_kinds[((char*)self - (char*)g_events) / 32]; }
static long* __fastcall NameOf(Def* self, int, long* result) { *result = self - g_expressions; return result; }
extern "C" bool __fastcall NameIs(const long* self, int, const char* text) { CHECK(std::strcmp(text, "EXPRESSION_APOLOGY") == 0); Log('n'); return g_round >= g_apology && *self == g_apologist; }
extern "C" void __fastcall RemoveEvent(void* self, int, void* event) { CHECK(self == g_eventsOf && event == g_events[g_apologist]); Log('e'); }
extern "C" void __fastcall RemoveCrimes(void* self, int, long most) { CHECK(self == g_villages[0] && most == 10); Log('r'); }
extern "C" void __fastcall RemoveCrime(void* self, int, unsigned long crime) { CHECK(self == g_villages[0] && crime == 0xC41E); Log('c'); }
extern "C" void __fastcall Apologised(void* self, int) { CHECK(self == g_villages[0]); Log('a'); }
extern "C" void* __fastcall MyPlayer(void* self, int) { CHECK(self == g_world); return &g_player; }
extern "C" void* __fastcall HeroOf(void* self, int) { CHECK(self == &g_player); return g_heroNow; }
extern "C" long __fastcall PostDeed(void* self, int, long deed, const void* place, void* a, void* creature, long kind, bool b, bool c, void* d, bool e, long f) { CHECK(self == &g_deeds && deed == (g_valid ? 0x4F : 0x4E) && place == g_hero + 0xA0 && a == 0 && creature == g_creature && kind == 1 && !b && !c && d == 0 && !e && f == 0); Log('p'); return 0; }
extern "C" bool __fastcall Criminal(void* self, int) { CHECK(self == g_villages[0]); Log('h'); return g_criminal; }
extern "C" void __fastcall Forget(void* self, int) { CHECK(self == g_creature); Log('f'); }
extern "C" long __fastcall Frame() { long frame = g_second ? g_rounds[g_round].Later : g_rounds[g_round].Frame; g_second = true; return frame; }
extern "C" void* __fastcall WorldOf(void* self, int) { CHECK(self == g_self); return g_world; }
extern "C" void* __fastcall AddMessage(void* self, int, const void* def, const void* place, void* creature, void* guard, long last) { CHECK(self == &g_messages && def == &g_message && place == g_creature + 0xA0 && creature == g_creature && guard == g_guards[g_guard] && last == 0); Log('y'); return 0; }
extern "C" void __fastcall Report(void* self, int, void* other) { CHECK(self == &g_opinion && other == g_opinions + g_guard); Log('R'); }
static unsigned long g_dice = 31337; static int Dice(int n) { g_dice = g_dice * 1664525 + 1013904223; return (int)((g_dice >> 8) % n); }
int main()
{
    static const long mine[4] = { 0xF, 0x23, 0x42, 0x4F }, theirs[3] = { 0x23, 0x24, 0x4F }, his[2] = { 0x24, 0x51 }; void *table[24], *selfTable[8], *brainTable[4], *eventTable[2], *parts[4]; int c, i, apologies = 0, reports = 0, yells = 0, stops = 0;
    for (i = 0; i < 24; ++i) table[i] = (void*)WrongSlot; for (i = 0; i < 8; ++i) selfTable[i] = (void*)WrongSlot; for (i = 0; i < 4; ++i) brainTable[i] = (void*)WrongSlot; table[1] = (void*)DeleteDef; table[0x28 / 4] = (void*)NameOf; selfTable[5] = (void*)Valid; brainTable[2] = (void*)Suspend; eventTable[0] = (void*)WrongSlot; eventTable[1] = (void*)KindOf;
    g_self[0] = selfTable; g_self[1] = g_brain; g_brain[0] = brainTable; g_brain[6] = g_creature; GameComponent = g_game; g_game[9] = g_world; g_world[0x60 / 4] = &g_messages; g_eventsOf[3] = &g_eventList;
    for (c = 0; c < 40000; ++c) {
        bool talks = Dice(6) != 0, hears = Dice(5) != 0, tells = Dice(4) != 0, listens = Dice(4) != 0, spoken = false, attacker = Dice(2) != 0, held = Dice(2) != 0; long life = 10 + Dice(40), between = (long)(life * 0.8f), result = 3, last = (long)0x80000000, frame; int best = -1, events = Dice(EVENTS + 1), said = 0, asked = 0, round = -1; float nearest = 1e9f; unsigned char was[2][0x100];
        std::memset(g_creature, 0x5A, 0x100); std::memset(g_hero, 0x5A, 0x100); std::memset(g_villages, 0x5A, sizeof(g_villages)); parts[0] = &g_talk; parts[1] = &g_member; parts[2] = g_eventsOf; parts[3] = &g_opinion; Interface(g_creature, g_maps0[0], 4, mine, parts); if (!talks) g_creature[0x21] = 0; if (!hears) g_creature[0x28] = 0; if (!tells) g_creature[0x29] = 0;
        parts[0] = &g_world; parts[1] = &g_deeds; Interface(g_hero, g_maps0[1], 2, his, parts); g_heroNow = Dice(5) ? g_hero : 0; At<void*>(g_creature, 0xF4) = 0; At<void*>(g_creature, 0xF8) = attacker ? g_hero : g_guards[0]; At<float>(g_creature, 0xA0) = 5; At<float>(g_creature, 0xA4) = 6; At<float>(g_creature, 0xA8) = 7;
        g_things.Next = g_things.Previous = &g_things; for (i = 0; i < GUARDS; ++i) {
            int bits = Dice(3) ? 0x5E & ~0x10 : Dice(256); float x = (float)(Dice(40) - 20), y = (float)Dice(9), z = 0.25f * i, d = x * x + y * y + z * z; std::memset(g_guards[i], 0x5A, 0x100); parts[0] = g_members + i; parts[1] = &g_world; parts[2] = g_opinions + i; Interface(g_guards[i], g_maps0[2 + i], 3, theirs, parts); if (!listens) g_guards[i][0x29] = 0;
            g_guards[i][0x91] = (unsigned char)bits; g_scripted[i] = Dice(4) == 0; g_able[i] = Dice(4) != 0; At<float>(g_guards[i], 0xA0) = 5 + x; At<float>(g_guards[i], 0xA4) = 6 + y; At<float>(g_guards[i], 0xA8) = 7 + z;
            if (Dice(2)) { Link* l = g_thingLinks + i; l->Item = g_guards[i]; l->Next = &g_things; l->Previous = g_things.Previous; g_things.Previous->Next = l; g_things.Previous = l; if ((bits & 0x2D) == 0x0C && !g_scripted[i] && g_able[i] && d < nearest) { nearest = d; best = i; } }
        }
        g_eventList.Next = g_eventList.Previous = &g_eventList; for (i = 0; i < EVENTS; ++i) { std::memset(g_events[i], 0, 32); g_events[i][0] = (long)eventTable; g_events[i][4] = (long)(g_expressions + i); g_kinds[i] = Dice(3) ? 3 : 4 + Dice(2); std::memset(g_expressions + i, 0, sizeof(Def)); g_expressions[i].Table = table; g_expressions[i].References = 1; if (i < events) { Link* l = g_eventLinks + i; l->Item = g_events[i]; l->Next = &g_eventList; l->Previous = g_eventList.Previous; g_eventList.Previous->Next = l; g_eventList.Previous = l; } }
        frame = Dice(3) ? -3000 - Dice(1000) : Dice(1000); for (i = 0; i < ROUNDS; ++i) { Round& r = g_rounds[i]; r.Village = i == ROUNDS - 1 || Dice(6) != 0; r.Enemy = Dice(14) == 0; r.Moving = Dice(3) != 0; r.Result = i == ROUNDS - 1 ? 2 + Dice(2) : Dice(3) ? 4 : 1 + Dice(3); r.Frame = frame += Dice(30); r.Later = frame += Dice(3); }
        for (i = 0; i < 8; ++i) { g_speeches[i] = i < 6 && Dice(2) ? 2 : Dice(2); g_stopping[i] = Dice(3) == 0; }
        g_known = Dice(20) != 0; g_valid = Dice(2) != 0; g_criminal = Dice(2) != 0; g_guardVillage = Dice(3) != 0; g_apology = Dice(4) ? 99 : Dice(3); g_apologist = Dice(EVENTS); g_guard = best; std::memset(&g_message, 0, sizeof(Def)); g_message.Table = table; g_message.References = held; At<long>(&g_message, 0x44) = life;
        g_round = -1; g_says = g_stops = g_logs = g_wants = 0; g_log[0] = g_want[0] = 0; g_made = g_set = g_gone = g_deletes = 0; g_strings = g_stringsGone = 0; std::memcpy(was, g_villages, sizeof(was));
        // the model
        if (g_known && best >= 0) {
            bool out = false;
            do {
                const Round& r = g_rounds[++round];
                if (r.Village) {
                    was[0][0x7C] = r.Enemy; if (r.Enemy) { result = 2; break; }
                    Want('m'); result = r.Result;
                    if (!spoken && r.Moving && (result == 4 || result == 2)) {
                        spoken = true; if (talks) { bool retry; do { Want('s'); retry = g_speeches[said++] == 2; if (!retry) break; Want('z'); Want('?'); } while (!g_stopping[asked++]); if (retry) { Want('q'); result = 1; out = true; ++stops; break; } }
                    }
                    if (hears) for (i = 0; i < events && !out; ++i) if (g_kinds[i] == 3) {
                        Want('n'); if (round >= g_apology && i == g_apologist) { Want('e'); Want('r'); Want('c'); Want('a'); if (g_heroNow) { Want('p'); Want('h'); if (!g_criminal && attacker) Want('f'); } result = 3; out = true; ++apologies; }
                    }
                    if (out) break;
                } else was[0][0x7C] = r.Enemy;
                if ((long)((unsigned long)r.Frame - (unsigned long)last) > between) { Want('y'); last = r.Later; ++yells; }
            } while (result == 4);
            if (!out && result == 2) { Want('v'); if (g_guardVillage) At<long>(was[1], 0xA8) = 0; if (listens && tells) { Want('R'); ++reports; } }
        }
        CHECK(Row(g_self, 0, 1, 2, 3, 0xC41E, false) == result); CHECK(std::strcmp(g_log, g_want) == 0); CHECK(g_round == round && std::memcmp(was, g_villages, sizeof(was)) == 0);
        CHECK(g_message.References == held && g_deletes == (g_known && !held) && g_made == g_gone && g_strings == g_stringsGone); for (i = 0; i < EVENTS; ++i) CHECK(g_expressions[i].References == 1);
        if (g_bad > 20) break;
    }
    CHECK(apologies > 200 && reports > 200 && yells > 200 && stops > 200);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0097fea0_TEST PASS\n");
    return 0;
}
