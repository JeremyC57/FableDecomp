// Behaviour test for 0x0051FD80: CThingManager::LoadSingleThing(context, inclusions) -- reads one thing of a level or a saved game and makes it
// Drawn cases: binary or text; no definition, a known or an unknown one; which definitions are wanted; a thing with that number that is not there, stays, waits or is to go; the saved hero; the dead; a class or creation that fails. The copy of the lookup is called alone, too.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[8192]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { if (++g_fails < 20) printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
#pragma warning(disable: 4101 4035)
static void LogF(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); if (strlen(g_log) + strlen(line) + 2 < sizeof g_log) Log(line); }
struct Text { char Chars[120]; }; static int g_strings;                   // the text object behind a CCharString; how many CCharStrings live
static void NewText(Text** self, const char* text) { Text* t = (Text*)malloc(sizeof(Text)); strcpy(t->Chars, text); *self = t; ++g_strings; }
extern "C" void* __fastcall MakeString(Text** self, void*, const char* text, long length) { CHECK(length == -1); NewText(self, text); return self; }
extern "C" void __fastcall FreeString(Text** self) { CHECK(*self != 0); free(*self); *self = 0; --g_strings; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeString@4")
static void* g_defTable[16]; static char g_defs[3][0xC0]; static long g_others;   // definitions by number; what others hold of each
static void __fastcall Wrong(void*) { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static void __fastcall DeleteDefinition(void* d) { LogF("gone%d", ((char*)d - g_defs[0]) / 0xC0); }
static void SetDefinitions(long others)
{
    int i; g_others = others; for (i = 0; i < 16; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)DeleteDefinition; memset(g_defs, 0, sizeof g_defs);
    for (i = 0; i < 3; ++i) { At<void*>(g_defs[i], 0) = g_defTable; At<long>(g_defs[i], 4) = others; }
}
static bool DefinitionsFree() { for (int i = 0; i < 3; ++i) if (At<long>(g_defs[i], 4) != g_others) return false; return true; }

static char g_want[8192]; static void Want(const char* format, ...) { char line[400]; va_list v; va_start(v, format); vsprintf(line, format, v); va_end(v); strcat(g_want, line); strcat(g_want, " "); }

extern "C" void* __fastcall Function(void* self, void*, void* context, long inclusions);
#pragma comment(linker, "/alternatename:@Function@16=?LoadSingleThing@CThingManager@@AAEPAVCThing@@AAVCPersistContext@@J@Z")
extern "C" { void* g_game; void* g_questManager; }
struct Info { unsigned __int64 UID; Text* Type; };                         // CThing::CSerialiseInfo
static char g_self[0x100], g_world[0x110], g_context[0x28], g_parser[8], g_definitions[8], g_quests[8], g_gameObject[0x40], g_players[8], g_player[8], g_things[3][0x100]; // things: found, new, hero
static void* g_stream[1]; static void* g_streamTable[8]; static void* g_thingTable[20]; static const char* g_name; static const char* g_type; static bool g_binary, g_noClass, g_noCreate, g_levelLess;
static const unsigned __int64 UID = 0x1122334455667788, NEWUID = 0x8877665544332211;
static int Thing(const void* thing) { int k = ((char*)thing - g_things[0]) / 0x100; CHECK(k >= 0 && k < 3 && thing == g_things[k]); return k; }
extern "C" void* __fastcall EmptyString(Text** self) { NewText(self, ""); return self; }
extern "C" void* __fastcall AssignString(Text** self, void*, Text** from) { strcpy((*self)->Chars, (*from)->Chars); return self; }
extern "C" const char* __fastcall GetChars(Text** self) { return (*self)->Chars; }
extern "C" bool __fastcall DiffersFrom(Text** self, void*, const char* text) { return strcmp((*self)->Chars, text) != 0; }
extern "C" bool __fastcall DataEquals(const Text* self, void*, const char* text) { return !strcmp(self->Chars, text); }
extern "C" void __fastcall Progress(Text** text, float part, bool a, bool b) { CHECK(part == -1.0f && !a && !b); CHECK(!memcmp((*text)->Chars, "Load Single Thing", 17)); LogF("(%s)", (*text)->Chars + 17); }
static void* __fastcall ReadName(void* stream, void*, Text** result) { CHECK(stream == g_stream); Log("name"); NewText(result, g_name); return result; }
extern "C" void __fastcall ReadInfo(void* context, Info* info) { CHECK(context == g_context && g_binary); Log("info"); info->UID = UID; strcpy(info->Type->Chars, g_type); }
extern "C" bool __fastcall ParseInfo(bool flag, Text** script, Info* info) { CHECK(!flag && !g_binary); LogF("info<%s>", (*script)->Chars); info->UID = UID; strcpy(info->Type->Chars, g_type); return true; }
extern "C" long __fastcall SkipSpace(void* parser) { CHECK(parser == g_parser); Log("space"); return 0; }
extern "C" void* __fastcall ReadUntil(void* parser, void*, Text** result, Text** end) { CHECK(parser == g_parser); LogF("until%s", (*end)->Chars); NewText(result, strcmp((*end)->Chars, ";") ? "script" : g_name); return result; }
extern "C" bool __fastcall SkipPast(void* parser, void*, Text** end) { CHECK(parser == g_parser); LogF("past%s", (*end)->Chars); return true; }
extern "C" void** __fastcall FindDefinition(void* manager, void*, void** result, Text** name)
{
    CHECK(manager == g_definitions); LogF("find-%s", (*name)->Chars); *result = 0; if (!strcmp((*name)->Chars, "KNOWN")) { *result = g_defs[0]; ++At<long>(g_defs[0], 4); } return result;
}
extern "C" unsigned __int64 __fastcall Remap(void* self, void*, bool save, bool levelLess, void* level, unsigned __int64 uid) { CHECK(self == g_self && !save && level == g_world + 1 && uid == UID); g_levelLess = levelLess; Log("remap"); return NEWUID; }
extern "C" void __fastcall FixUID(void* self, void*, unsigned __int64* uid) { CHECK(self == g_self && *uid == NEWUID); *uid += 1; Log("fix"); }
extern "C" bool __fastcall IsPersistent(void* thing) { return At<char>(thing, 0xF0) != 0; }
extern "C" void __fastcall SetInLimbo(void* thing, void*, bool on) { LogF("limbo%d-%d", Thing(thing), on); }
extern "C" void __fastcall ActivateEntity(void* quests, void*, void* thing) { CHECK(quests == g_quests); LogF("quest%d", Thing(thing)); }
extern "C" void* __fastcall MainPlayer(void* players) { CHECK(players == g_players); return g_player; }
extern "C" void* __fastcall Controlled(void* player) { CHECK(player == g_player); return g_things[2]; }
extern "C" void* __fastcall Allocate(void* self, void*, Text** name) { CHECK(self == g_self && !strcmp((*name)->Chars, g_name)); Log("class"); return g_noClass ? 0 : g_things[1]; }
extern "C" void __fastcall Kill(void* thing, void*, bool now) { LogF("kill%d-%d", Thing(thing), now); }
static void __fastcall FromScript(void* thing, void*, const char* text) { LogF("make%d-%s", Thing(thing), text); }
static void __fastcall FromStream(void* thing, void*, void* stream, Info* info) { CHECK(stream == g_stream && info->UID == UID && !strcmp(info->Type->Chars, g_type)); LogF("make%d", Thing(thing)); }
static bool __fastcall Create(void* thing) { LogF("create%d", Thing(thing)); return !g_noCreate; }
static void __fastcall Activate(void* thing) { LogF("activate%d", Thing(thing)); }
static void __fastcall Activated(void* thing) { LogF("activated%d", Thing(thing)); }
#pragma comment(linker, "/alternatename:??8?$CBasicString@D@@QBE_NPBD@Z=@DataEquals@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_game")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyString@4")
#pragma comment(linker, "/alternatename:?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A=_g_questManager")
#pragma comment(linker, "/alternatename:?GetPDefFromInstantiationName@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@ABVCCharString@@@Z=@FindDefinition@16")
#pragma comment(linker, "/alternatename:?Kill@CThing@@QAEX_N@Z=@Kill@12")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@GetChars@4")
#pragma comment(linker, "/alternatename:?AllocateClass@CClassFactory@@QAEPAVCClass@@ABVCCharString@@@Z=@Allocate@12")
#pragma comment(linker, "/alternatename:?CheckAndFixUID@CThingManager@@QAEXAA_K@Z=@FixUID@12")
#pragma comment(linker, "/alternatename:?IsLevelPersistent@CThing@@QBE_NXZ=@IsPersistent@4")
#pragma comment(linker, "/alternatename:?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ=@Controlled@4")
#pragma comment(linker, "/alternatename:?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ=@MainPlayer@4")
#pragma comment(linker, "/alternatename:?OnActivateEntity@CQuestManager@@QAEXAAVCThing@@@Z=@ActivateEntity@12")
#pragma comment(linker, "/alternatename:?SetInLimbo@CThing@@QAEX_N@Z=@SetInLimbo@12")
#pragma comment(linker, "/alternatename:?RemapUIDForSerialisation@CThingManager@@QBE_K_N0K_K@Z=@Remap@28")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NPBD@Z=@DiffersFrom@12")
#pragma comment(linker, "/alternatename:?SerialiseThingInfo@CThing@@SIX_NAAVCCharString@@AAVCSerialiseInfo@1@@Z=@ParseInfo@12")
#pragma comment(linker, "/alternatename:?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z=@SkipPast@12")
#pragma comment(linker, "/alternatename:?ReadAsStringUntilString@CStringParser@@QAE?AVCCharString@@ABV2@@Z=@ReadUntil@16")
#pragma comment(linker, "/alternatename:?SkipWhitespace@CStringParser@@QAEJXZ=@SkipSpace@4")
#pragma comment(linker, "/alternatename:?SerialiseThingInfo@CThing@@SIXAAVCPersistContext@@AAVCSerialiseInfo@1@@Z=@ReadInfo@8")
#pragma comment(linker, "/alternatename:?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z=@Progress@16")
struct Node { long Colour; Node *Parent, *Left, *Right; unsigned __int64 Key; void* Value; void* Pad; };
static Node g_tree[2][4];                                                  // the things by number, the dead by number: head, two others, the wanted one
static void SetTree(int t, int offset, bool has, unsigned __int64 key, void* value)
{
    Node* n = g_tree[t]; memset(n, 0, sizeof g_tree[t]); n[1].Key = 5; n[2].Key = ~(unsigned __int64)0; n[3].Key = key; n[3].Value = value; n[1].Value = n[2].Value = (void*)0xBAD;
    n[0].Parent = n + 1; n[1].Parent = n; n[1].Right = n + 2; n[2].Parent = n + 1; n[0].Left = n + 1; n[0].Right = n + 2; if (has) { n[2].Left = n + 3; n[3].Parent = n + 2; } At<Node*>(g_self, offset) = n; At<long>(g_self, offset + 4) = has ? 3 : 2;
}
static unsigned g_seed = 12345; static int Draw(int count) { g_seed = g_seed * 1103515245 + 12345; return (int)((g_seed >> 16 & 0x7FFF) % count); }
class CCharString; template<class T> class CDefPointer; class CDefinitionManager { public: template<class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const; };
class CThingBaseDef; static void Lookup()                                            // the row's own copy of GetDef<CThingBaseDef>(name, out), with an empty handle, one of another definition, one of the same
{
    for (int i = 0; i < 12; ++i) {
        SetDefinitions(i & 1); bool known = (i & 2) != 0; int kind = (i >> 2) % 3; char* before = kind == 0 ? 0 : kind == 1 ? g_defs[2] : g_defs[0]; if (before) ++At<long>(before, 4); void* out = before; Text* name; NewText(&name, known ? "KNOWN" : "?");
        CHECK(((CDefinitionManager*)g_definitions)->GetDef(*(const CCharString*)&name, (CDefPointer<const CThingBaseDef>*)&out) == known); CHECK(out == (known ? g_defs[0] : before)); EXPECT(known ? kind == 1 && !g_others ? "find-KNOWN gone2 " : "find-KNOWN " : "find-? ");
        if (out) --At<long>(out, 4); CHECK(DefinitionsFree()); FreeString(&name);
    }
}
int main()
{
    Lookup();
    int i, k; for (i = 0; i < 20; ++i) g_thingTable[i] = (void*)Wrong; g_thingTable[4] = (void*)FromScript; g_thingTable[8] = (void*)Create; g_thingTable[9] = (void*)Activate; g_thingTable[10] = (void*)Activated; g_thingTable[16] = (void*)FromStream;
    for (i = 0; i < 8; ++i) g_streamTable[i] = (void*)Wrong; g_streamTable[6] = (void*)ReadName; g_stream[0] = g_streamTable; g_game = g_gameObject; At<void*>(g_gameObject, 0x1C) = g_players; g_questManager = g_quests;
    for (k = 0; k < 6000; ++k) {
        SetDefinitions(Draw(2)); memset(g_self, 0, sizeof g_self); memset(g_things, 0, sizeof g_things); memset(g_context, 0, sizeof g_context);
        long inclusions = Draw(4), mode = Draw(5); bool global = Draw(2) != 0, levelLess = Draw(2) != 0, hero = Draw(3) == 0, dead = Draw(4) == 0; int found = Draw(5);   // found: 0 none, 1 stays, 2 in limbo, 3 to go, 4 to go but level persistent
        g_binary = mode == 2 || mode == 3; g_name = Draw(2) ? "PlayerCreature" : "Barrel"; g_type = Draw(4) == 0 ? "NULL" : Draw(4) ? "KNOWN" : "UNKNOWN"; g_noClass = Draw(6) == 0; g_noCreate = Draw(4) == 0;
        At<long>(g_context, 0x18) = mode; At<void*>(g_context, 0x24) = g_stream; At<void*>(g_context, 8) = g_parser; At<void*>(g_self, 0x20) = g_definitions; At<void*>(g_self, 0x24) = g_world; At<char>(g_world, 0x102) = hero; At<void*>(g_self, 0xDC) = g_world + 1;
        At<char>(g_defs[0], 0x42) = (char)(global ? 0xFF : 0xFE); At<char>(g_defs[0], 0x41) = (char)(levelLess ? 0xFF : 0xF7);
        At<unsigned char>(g_things[0], 0x91) = (unsigned char)(found == 2 ? 0x20 : 0xDF); At<unsigned char>(g_things[0], 0x93) = (unsigned char)(found >= 3 ? 4 : 0xFB); At<char>(g_things[0], 0xF0) = found == 4;
        SetTree(0, 0x58, found != 0, NEWUID, g_things[0]); SetTree(1, 0xB8, dead, NEWUID + (found == 3 && !(hero && !strcmp(g_name, "PlayerCreature"))), 0);
        Text* section; NewText(&section, "Section"); At<Text*>(g_self, 0xE0) = section; for (i = 0; i < 3; ++i) { Text* s; NewText(&s, "-"); At<Text*>(g_things[i], 0x58) = s; At<void*>(g_things[i], 0) = g_thingTable; }
        // what has to happen
        g_want[0] = 0; Want("( 1)"); if (g_binary) Want("name info"); else Want("space until; past; untilEndThing info<script> pastEndThing;"); Want("( 2)");
        bool noType = !strcmp(g_type, "NULL"), known = !strcmp(g_type, "KNOWN"), load = noType ? inclusions == 0 || inclusions == 2 : known && (inclusions == 0 || inclusions == (global ? 2 : 1)), held = known; int out = -1;
        if (!noType) Want("find-%s", g_type);
        if (load) {
            Want("remap"); bool isHero = hero && !strcmp(g_name, "PlayerCreature"), make = found == 0 || found == 3; int thing = found ? 0 : -1;
            if (isHero) { thing = 2; make = true; } else { if (found == 2) Want("limbo0-0 quest0"); if (found == 3) Want("fix"); if (dead) make = false; }
            if (make) {
                if (!isHero) { Want("(: Allocate Class) class"); if (!g_noClass) thing = 1; }
                if (thing >= 0) {
                    Want("(: Construct Thing)"); Want(g_binary ? "make%d" : "make%d-script", thing); Want("(: Initial Activate)");
                    if (isHero) { Want("activate2 activated2"); out = 2; } else { Want("create%d", thing); if (g_noCreate) Want("kill%d-1", thing); else out = thing; }
                }
            } else if (held) { if (!g_others) Want("gone0"); held = false; }
        }
        Want("( 3)"); if (held && !g_others) Want("gone0");
        void* thing = Function(g_self, 0, g_context, inclusions); EXPECT(g_want); CHECK(thing == (out < 0 ? 0 : g_things[out])); CHECK(!load || g_levelLess == (known && levelLess)); CHECK(At<char>(g_self, 0xC8) == (!noType && !known)); CHECK(DefinitionsFree());
        for (i = 0; i < 3; ++i) { CHECK(!strcmp(At<Text*>(g_things[i], 0x58)->Chars, i == out && i != 2 ? "Section" : "-")); FreeString(&At<Text*>(g_things[i], 0x58)); }
        FreeString(&section); CHECK(g_strings == 0); if (g_fails > 20) break;
    }
    printf(g_fails ? "0051fd80_TEST FAIL\n" : "0051fd80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
