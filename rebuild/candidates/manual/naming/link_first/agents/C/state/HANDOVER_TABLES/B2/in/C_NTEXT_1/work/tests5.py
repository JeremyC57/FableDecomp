SELF_MAP='''struct Entry { long type; void* component; };
static void SetMap(unsigned char* thing, Entry* entry, int count) { At<Entry*>(thing, 0x44) = entry; At<Entry*>(thing, 0x48) = entry + count; At<Entry*>(thing, 0x4C) = entry + count; memset(thing + 0x50, 0, 4); }
static void SetBit(unsigned char* thing, int type, bool on) { unsigned char mask = (unsigned char)(1 << (type & 7)); if (on) thing[0x20 + type / 8] |= mask; else thing[0x20 + type / 8] &= ~mask; }
'''
T['00771230']=(('CTCDriverBase::DrawPreparePrimitivesForRendering(info) -- draws the graphic appearance (+0x64) of its thing (+4), if there is one','The information goes on as it is.'),12,'''
extern "C" void __fastcall Function(void* self, void*, const void* info);
static unsigned char g_thing[0x80]; static long g_driver[4], g_info, g_appearance;
extern "C" void __fastcall Draw(void* self, void*, const void* info) { CHECK(self == &g_appearance && info == &g_info); Log("draw"); }
ALT ?Draw@CTCGraphicAppearance@NGraphicAppearance@@ = Draw/12
int main()
{
    g_driver[1] = (long)g_thing; for (int i = 0; i < 100000; ++i) { At<void*>(g_thing, 0x64) = i & 1 ? &g_appearance : 0; Function(g_driver, 0, &g_info); if (strcmp(g_log, i & 1 ? "draw " : "")) { CHECK(!"wrong calls"); break; } g_log[0] = 0; }
}
''')
T['0083ba70']=(('CThingHolySite::DrawPreparePrimitivesForRendering(info) -- the base class first; when it says yes, the graphic appearance (+0x64)','The answer of the base class is the answer.'),12,'''
extern "C" bool __fastcall Function(void* self, void*, const void* info);
static unsigned char g_thing[0x80]; static long g_info, g_appearance; static bool g_yes;
extern "C" bool __fastcall Base(void* self, void*, const void* info) { CHECK(self == g_thing && info == &g_info); Log("base"); return g_yes; }
extern "C" void __fastcall Draw(void* self, void*, const void* info) { CHECK(self == &g_appearance && info == &g_info); Log("draw"); }
ALT ?DrawPreparePrimitivesForRendering@CThingPhysical@@ = Base/12
ALT ?Draw@CTCGraphicAppearance@NGraphicAppearance@@ = Draw/12
int main()
{
    At<void*>(g_thing, 0x64) = &g_appearance; for (int k = 0; k < 4; ++k) { g_yes = (k & 1) != 0; CHECK(Function(g_thing, 0, &g_info) == g_yes); EXPECT(g_yes ? "base draw " : "base "); }
}
''')
T['00891870']=(('CGameScriptInterface::IsHeroOnQuest() const -- asks the one quest manager','Its answer is the answer.'),4,'''
extern "C" bool __fastcall Function(const void* self);
static long g_manager, g_self; extern "C" { void* g_pointer[2] = { &g_manager, 0 }; } static bool g_yes;
extern "C" bool __fastcall Ask(const void* self) { CHECK(self == &g_manager); Log("ask"); return g_yes; }
ALTD ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@0V?$CCountedPointer@VCQuestManager@@@@A = g_pointer
ALT ?IsBetweenQuestStartAndFinishScreensIgnoringVignettes@CQuestManager@@QBE_NXZ = Ask/4
int main()
{
    for (int k = 0; k < 4; ++k) { g_yes = (k & 1) != 0; CHECK(Function(&g_self) == g_yes); EXPECT("ask "); }
}
''')
for r,nm,callee,what in (('00896fd0','ResetDeathRecoveryMarkerNameToDefault','?ResetDeathRecoverMarkerNameToDefault@CTCHeroStats@@QAEXXZ','the marker name'),('008970f0','ResetWhetherToFailQuestOnDeathToDefault','?ResetWhetherToFailQuestOnDeathToDefault@CTCHeroStats@@QAEXXZ','the rule for the quest')):
    T[r]=(('CGameScriptInterface::%s() const -- resets %s in the hero statistics (component 4) of the live hero'%(nm,what),'Without a hero, with a dead one or without the component nothing happens; components with numbers just below and above stand in the map.'),4,'''
extern "C" void __fastcall Function(const void* self);
'''+SELF_MAP+'''static unsigned char g_script[0x20], g_hero[0xA0]; static long g_manager, g_player, g_stats[4]; static void* g_controlled;
extern "C" void* __fastcall MainPlayer(void* self) { CHECK(self == &g_manager); Log("main"); return &g_player; }
extern "C" void* __fastcall Controlled(const void* self) { CHECK(self == &g_player); Log("hero"); return g_controlled; }
extern "C" void __fastcall Reset(void* self) { CHECK(self == &g_stats[1]); Log("reset"); }
ALT ?GetMainPlayer@CPlayerManager@@QAEAAVCPlayer@@XZ = MainPlayer/4
ALT ?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ = Controlled/4
ALT %s = Reset/4
int main()
{
    Entry entry[3] = { { 3, &g_stats[0] }, { 4, &g_stats[1] }, { 5, &g_stats[2] } }; At<void*>(g_script, 0x14) = &g_manager;
    for (int who = 0; who < 2; ++who) for (int dead = 0; dead < 2; ++dead) for (int has = 0; has < 2; ++has) for (int other = 0; other < 256; other += 255) {
        memset(g_hero, other, sizeof g_hero); g_hero[0x91] = (unsigned char)((other & 0xFE) | dead); SetBit(g_hero, 4, has != 0); SetMap(g_hero, entry, 3); g_controlled = who ? g_hero : 0;
        Dirty(); Function(g_script); EXPECT(who && !dead && has ? "main hero reset " : "main hero "); }
}
'''%callee)
T['004b1110']=(('CQuestManager::IsBetweenQuestStartAndFinishScreensIgnoringVignettes() const -- whether one of the quests between the two screens has a card that is no vignette','Every state of up to three quests: no card, a dead one, one without the component 0x6C, a vignette, a quest.'),4,'''
extern "C" bool __fastcall Function(const void* self);
'''+SELF_MAP+'''static unsigned char g_manager[0x60], g_card[3][0xA0]; static long g_name[3], g_component[3][3]; static int g_state[3], g_asked;
extern "C" void* __fastcall Card(const void* self, void*, const void* name) { int i = (const long*)name - g_name; CHECK(self == g_manager && i == g_asked && i < 3); ++g_asked; return g_state[i] ? g_card[i] : 0; }
extern "C" bool __fastcall Vignette(const void* self) { int i = g_asked - 1; CHECK(self == &g_component[i][1] && g_state[i] >= 3); return g_state[i] == 3; }
ALT ?GetActiveQuestCardFromScriptName@CQuestManager@@ = Card/12
ALT ?IsVignette@CTCQuestCard@@QBE_NXZ = Vignette/4
int main()
{
    Entry entry[3][3]; for (int count = 0; count <= 3; ++count) for (int all = 0; all < 125; ++all) {
        int i, want = -1, k = all; for (i = 0; i < 3; ++i, k /= 5) { g_state[i] = k % 5; memset(g_card[i], g_state[i] == 2 ? 0xFE : 0, 0xA0); g_card[i][0x91] = (unsigned char)(g_state[i] == 1 ? 1 : 0xFE); SetBit(g_card[i], 0x6C, g_state[i] != 2); for (int e = 0; e < 3; ++e) { entry[i][e].type = 0x6B + e; entry[i][e].component = &g_component[i][e]; } SetMap(g_card[i], entry[i], 3); if (i < count && want < 0 && g_state[i] == 4) want = i; }
        At<long*>(g_manager, 0x4C) = g_name; At<long*>(g_manager, 0x50) = g_name + count; g_asked = 0; Dirty(); CHECK(Function(g_manager) == (want >= 0) && g_asked == (want >= 0 ? want + 1 : count));
    }
}
''')
T['004bc620']=(('NGraphicAppearance::CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const -- keeps the frame (+0x54) and whether one of the primitives was rendered (bit 6 of +0x59)','Lists of 0 to 3 primitives, empty handles among them; without drawn primitives (bit 7) none is asked; the other bits stay.'),4,'''
extern "C" void __fastcall Function(const void* self);
struct Node { Node *next, *prev; long word[2]; void* primitive; }; struct Primitive { void** table; int answer; }; static void* g_table[6]; static unsigned char g_appearance[0x60]; static int g_asked;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static bool __fastcall WasRendered(Primitive* self) { CHECK(self->table == g_table); ++g_asked; return self->answer == 2; }
extern "C" long __fastcall GetFrame() { Log("frame"); return 4711; }
ALT ?GetFrame@CWorld@@SIJXZ = GetFrame/0
int main()
{
    for (int i = 0; i < 6; ++i) g_table[i] = (void*)Wrong; g_table[4] = (void*)WasRendered;
    for (int count = 0; count < 4; ++count) for (int all = 0; all < 27; ++all) for (int bits = 0; bits < 256; ++bits) {
        Node head, node[3]; Primitive primitive[3]; int k = all, asked = 0; bool yes = false; Node* last = &head; for (int n = 0; n < count; ++n, k /= 3) { primitive[n].table = g_table; primitive[n].answer = k % 3; node[n].primitive = k % 3 ? &primitive[n] : 0; node[n].word[0] = node[n].word[1] = 0; if (bits & 0x80 && !yes && k % 3) { ++asked; yes = k % 3 == 2; } last->next = &node[n]; node[n].prev = last; last = &node[n]; } last->next = &head; head.prev = last;
        memset(g_appearance, 0x5A, sizeof g_appearance); At<Node*>(g_appearance, 0x38) = &head; g_appearance[0x59] = (unsigned char)bits; g_asked = 0; Function(g_appearance); EXPECT("frame ");
        CHECK(g_asked == asked && At<long>(g_appearance, 0x54) == 4711 && g_appearance[0x59] == ((bits & ~0x40) | (yes ? 0x40 : 0)) && g_appearance[0x58] == 0x5A && g_appearance[0x5A] == 0x5A);
    }
}
''')
T['004bd200']=(('NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame() const -- yes when the definition forces it or a movie runs, else the flag, brought up to date when it is old','The definition is held by a count that goes up and down again; frames before, at and after the last rendering.'),4,'''
extern "C" bool __fastcall Function(const void* self);
static unsigned char g_appearance[0x60], g_thing[0x80], g_world[0xA0], g_def[0x50]; static void *g_defTable[4], *g_scriptTable[0x190]; static void** g_script = g_scriptTable; static bool g_movie, g_seen; static long g_frame; static int g_deleted;
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Delete(void* self) { CHECK(self == g_def); ++g_deleted; }
static bool __fastcall Movie(const void* self) { CHECK(self == &g_script); Log("movie"); return g_movie; }
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_appearance); return g_world; }
extern "C" long __fastcall GetFrame() { return g_frame; }
extern "C" void __fastcall Update(const void* self) { CHECK(self == g_appearance); Log("update"); g_appearance[0x59] = (unsigned char)((g_appearance[0x59] & ~0x40) | (g_seen ? 0x40 : 0)); }
ALT ?GetWorld@CTCBase@@IBEAAVCWorld@@XZ = World/4
ALT ?GetFrame@CWorld@@SIJXZ = GetFrame/0
ALT ?UpdateRenderedLastFrameFlag@CTCGraphicAppearance@NGraphicAppearance@@IBEXXZ = Update/4
int main()
{
    int i; for (i = 0; i < 4; ++i) g_defTable[i] = (void*)Wrong; g_defTable[1] = (void*)Delete; for (i = 0; i < 0x190; ++i) g_scriptTable[i] = (void*)Wrong; g_scriptTable[0x62C / 4] = (void*)Movie; At<void*>(g_appearance, 4) = g_thing; At<void*>(g_world, 0x38) = &g_script; g_frame = 10;
    for (int def = 0; def < 5; ++def) for (int movie = 0; movie < 2; ++movie) for (int updated = 8; updated < 12; ++updated) for (int started = 7; started < 12; ++started) for (int flag = 0; flag < 2; ++flag) for (int seen = 0; seen < 2; ++seen) {
        memset(g_def, def == 2 ? 0xFB : 0, sizeof g_def); At<void**>(g_def, 0) = g_defTable; At<long>(g_def, 4) = def == 3 ? 0 : def == 4 ? -1 : 5; g_def[0x43] = (unsigned char)(def == 2 ? 0xFB : def ? 4 : 0); At<void*>(g_thing, 0x70) = def ? g_def : 0; if (def > 2) g_def[0x43] = 0; g_deleted = 0;
        g_movie = movie != 0; g_seen = seen != 0; At<long>(g_appearance, 0x54) = updated; At<long>(g_world, 0x8C) = started; g_appearance[0x59] = (unsigned char)(flag ? 0xFF : 0xBF);
        const bool forced = def == 1, update = !forced && !movie && updated < 10 && started + 1 < 10; Dirty(); const bool result = Function(g_appearance); CHECK(result == (forced || movie || (update ? seen : flag))); EXPECT(forced ? "" : update ? "movie update " : "movie ");
        if (def) CHECK(At<long>(g_def, 4) == (def == 3 ? 0 : def == 4 ? -1 : 5) && g_deleted == (def > 2)); }
}
''')
FILE_='''extern "C" void* __fastcall OpenFile(void* self, void*, const void* path, long access, unsigned long flags) { %s; g_file = (unsigned char*)self; At<long>(self, 0) = 1; Log("open"); return self; }
extern "C" void __fastcall CloseFile(void* self) { CHECK(self == g_file); Log("close"); }
extern "C" void __fastcall DestroyBase(void* self) { CHECK(self == g_file); Log("base"); }
extern "C" void __fastcall DestroyWide(void* self) { if (g_file && self == g_file + 0x18) Log("~name"); else { CHECK(self == g_path); Log("~path"); } }
ALT ??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z = OpenFile/20
ALT ?Close@CDiskFileWin32@@UAEXXZ = CloseFile/4
ALT ??1CBaseClassNonCopyable@@MAE@XZ = DestroyBase/4
ALT ??1CWideString@@QAE@XZ = DestroyWide/4
'''
T['0040d350']=(('CUserProfileManager::Load() -- the state of the profile (+8) comes from its file, when there is a path, a file with a right signature and it can be opened','Every step that can fail; what was made is destroyed.'),4,'''
extern "C" void __fastcall Function(void* self);
static unsigned char g_manager[0x20]; static void* g_path; static unsigned char* g_file; static int g_works;
extern "C" void* __fastcall Profile(void* self, void*, void* result, const void* name, bool flag) { CHECK(self == g_manager && name == g_manager + 8 && !flag); g_path = result; *(long*)result = 0x1234; Log("profile"); return result; }
extern "C" bool __fastcall Differs(const void* self, void*, const wchar_t* text) { CHECK(self == g_path && !*text); Log("path"); return g_works > 0; }
extern "C" bool __fastcall Exists(const void* path) { CHECK(path == g_path); Log("exists"); return g_works > 1; }
extern "C" bool __fastcall Verify(const void* path) { CHECK(path == g_path); Log("verify"); return g_works > 2; }
extern "C" void __fastcall LoadState(void* self, void*, void* file) { CHECK(self == g_manager && file == g_file); Log("load"); }
ALT ?GetProfileDir@CUserProfileManager@@QAE?AVCWideString@@ABV2@_N@Z = Profile/20
ALT ??9CWideString@@QBE_NPBG@Z = Differs/12
ALT ?PathExists@CAFile@@SI_NABVCWideString@@@Z = Exists/4
ALT ?VerifySignature@CUserProfileManager@@SI_NABVCWideString@@@Z = Verify/4
ALT ?LoadGameState@CUserProfileManager@@IAEXAAVCAFile@@@Z = LoadState/12
'''+FILE_%'CHECK(path == g_path && access == 1 && flags == 2); memset(self, 0, 0x1C); ((unsigned char*)self)[0x14] = (unsigned char)(g_works > 3)'+'''int main()
{
    static const char* want[] = { "profile path ~path ", "profile path exists ~path ", "profile path exists verify ~path ", "profile path exists verify open close ~name base ~path ", "profile path exists verify open load close close ~name base ~path " };
    for (g_works = 0; g_works < 5; ++g_works) { g_file = 0; Dirty(); Function(g_manager); EXPECT(want[g_works]); }
}
''')
T['0042dc94']=(('CNewFrontendGameComponent::Update() -- the message about the controller comes and goes, then the front end gets the time since the last update, at most a tenth of a second','Every combination of the three answers, times under, at and over the limit.'),4,'''
extern "C" void __fastcall Function(void* self);
static unsigned char g_component[0xD0], g_ui[0xB0]; static long g_front; static double g_now; static float g_dt; static bool g_gone, g_attract; static int g_clock;
extern "C" double __fastcall GetTime() { Log("time"); return g_clock++ ? 500.0 : g_now; }
extern "C" bool __fastcall Gone(void* self) { CHECK(self == g_component); Log("gone"); return g_gone; }
extern "C" bool __fastcall Attract(void* self) { CHECK(self == &g_front); Log("attract"); return g_attract; }
extern "C" void* __fastcall Instance() { return g_ui; }
extern "C" void __fastcall ShowError(long type) { CHECK(type == 0); Log("show"); }
extern "C" void __fastcall ClearError(void* self) { CHECK(self == g_ui); Log("clear"); }
extern "C" void __fastcall UpdateFront(void* self, void*, float dt) { CHECK(self == &g_front); g_dt = dt; Log("update"); }
ALT ?GFGetTime@@YINXZ = GetTime/0
ALT ?IsControllerDisconnected@CNewFrontendGameComponent@@AAE_NXZ = Gone/4
ALT ?CanStartAttractMode@CFrontEndManager@NUISystem@@QAE_NXZ = Attract/4
ALT ?GetInstance@CManager@NUISystem@@SIPAV12@XZ = Instance/0
ALT ?ShowErrorMessage@@YIXW4ERRORMESSAGE_TYPE@@@Z = ShowError/4
ALT ?ClearErrorMessage@CManager@NUISystem@@QAEXXZ = ClearError/4
ALT ?Update@CFrontEndManager@NUISystem@@QAEXM@Z = UpdateFront/12
int main()
{
    static const double steps[] = { 0, 0.0625, 0.099, 0.101, 0.125, 7, -1 }; At<void*>(g_component, 0xB4) = &g_front;
    for (int k = 0; k < 8; ++k) for (int s = 0; s < 7; ++s) { g_gone = k & 1; g_attract = (k & 2) != 0; const bool message = (k & 4) != 0; memset(g_ui, message ? 0 : 0xFF, sizeof g_ui); g_ui[0x9C] = message; At<double>(g_component, 0xC0) = 100; g_now = 100 + steps[s]; g_clock = 0; char want[100];
        strcpy(want, "time gone "); if (g_gone) strcat(want, "attract "); if (g_gone && !g_attract) strcat(want, message ? "" : "show "); else if (message) strcat(want, "clear "); strcat(want, "update time ");
        Dirty(); Function(g_component); EXPECT(want); CHECK(g_dt == (steps[s] > 0.1 ? 0.1f : (float)(g_now - 100)) && At<double>(g_component, 0xC0) == 500.0); }
}
''')
TEXT_='''static char* g_live[32]; static int g_alive, g_most;
static void* Make(void* self, const char* text) { char* copy = (char*)malloc(strlen(text) + 1); strcpy(copy, text); *(char**)self = copy; ++g_alive; return self; }
extern "C" void* __fastcall CopyText(void* self, void*, char* const* other) { return Make(self, *other); }
extern "C" void __fastcall DestroyText(char** self) { free(*self); *self = (char*)"destroyed"; --g_alive; }
ALT ??0CCharString@@QAE@ABV0@@Z = CopyText/12
ALT ??1CCharString@@QAE@XZ = DestroyText/4
'''.replace('static char* g_live[32]; static int g_alive, g_most;','static int g_alive;')
T['006edc50']=(('CCombatManager::RegisterCombatant(attacker, attacked, flag) -- the text for the trace is built and thrown away, then the three registrations','The names, the pieces of the text and the order of the calls; every string that was made is destroyed.'),20,'''
extern "C" void __fastcall Function(void* self, void*, void* attacker, void* attacked, bool flag);
static unsigned char g_manager[0x40], g_attacker[0x40], g_attacked[0x40], g_node[4][0x40]; static bool g_flag; extern "C" { long g_table[4]; }
'''+TEXT_+'''extern "C" void* __fastcall DefName(const void* self, void*, long* result) { *result = self == g_attacker ? 111 : 222; Log(self == g_attacker ? "name1" : "name2"); return result; }
extern "C" void* __fastcall String(const void* self, void*, void* result, long id) { CHECK(self == g_table); return Make(result, id == 111 ? "BANDIT" : id == 222 ? "HERO" : "?"); }
extern "C" void* __fastcall Frame(void* result) { Log("frame"); return Make(result, "42"); }
extern "C" void* __fastcall AddText(void* result, char* const* left, const char* right) { char text[200]; strcpy(text, *left); strcat(text, right); Log(text); return Make(result, text); }
extern "C" void* __fastcall AddString(void* result, char* const* left, char* const* right) { return AddText(result, left, *right); }
extern "C" void __fastcall Attacked(void* self, void*, void* attacker, void* attacked) { CHECK(self == g_manager && attacker == g_attacker && attacked == g_attacked); Log("attacked"); }
extern "C" void __fastcall Attacking(void* self, void*, void* attacker, void* attacked, bool flag) { CHECK(self == g_manager && attacker == g_attacker && attacked == g_attacked && flag == g_flag); Log("attacking"); }
extern "C" void __fastcall Update(void* self, void*, void* info, bool force) { CHECK(self == g_manager && info == g_node[2] + 0x18 && force); Log("update"); }
ALT ?GetDefName@CThing@@QBE?AVCDefString@@XZ = DefName/12
ALT ?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z = String/16
ALTD ?GDefStringTable@@3VCDefStringTable@@A = g_table
ALT ?GetFrameAsString@CWorld@@SI?AVCCharString@@XZ = Frame/4
ALT ??H@YI?AVCCharString@@ABV0@PBD@Z = AddText/12
ALT ??H@YI?AVCCharString@@ABV0@0@Z = AddString/12
ALT ?RegisterAttackedCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0@Z = Attacked/16
ALT ?RegisterAttackingCombatant@CCombatManager@@AAEXAAVCThingCreatureBase@@0_N@Z = Attacking/20
ALT ?UpdateAttackingCombatantsList@CCombatManager@@ = Update/16
int main()
{
    At<void*>(g_manager, 0x10) = g_node[0]; At<void*>(g_node[0], 4) = g_node[1]; At<void*>(g_node[1], 8) = g_node[2]; At<void*>(g_node[2], 12) = g_node[3];                 // the tree of the combatants: head, root, the attacked one, a neighbour
    At<unsigned __int64>(g_node[1], 0x10) = 0x5566778911223344; At<unsigned __int64>(g_node[2], 0x10) = 0x5566778811223344; At<unsigned __int64>(g_node[3], 0x10) = 0x5566778811223345;
    At<long>(g_attacked, 0x18) = 0x11223344; At<long>(g_attacked, 0x1C) = 0x55667788; for (int k = 0; k < 2; ++k) { g_flag = k != 0; Dirty(); Function(g_manager, 0, g_attacker, g_attacked, g_flag); CHECK(!g_alive);
        EXPECT("name1 name2 frame BANDIT attacking  BANDIT attacking HERO BANDIT attacking HERO on frame  BANDIT attacking HERO on frame 42 attacked attacking update "); }
}
''')
T['00a5b260']=(('CCachedFile::Open(filename, access, flags) -- opens the file and keeps a copy of it; without the file an exception with its path','The start values of the cached file: no buffer (+0x25), the name (+0x18), place 0 (+4), open (+0x24), the copy (+0x1C). The exception holds the type 10; its text is made and read, but not kept.'),20,'''
extern "C" void __fastcall Function(void* self, void*, const void* filename, long access, unsigned long flags);
static unsigned char g_cached[0x30]; static long g_name, g_copy; static void* g_path; static unsigned char* g_file; static bool g_there;
'''+TEXT_+FILE_%'CHECK(path == &g_name && access == 3 && flags == 7)'+'''extern "C" void* __fastcall FullPath(void* result, const void* filename) { CHECK(filename == &g_name); g_path = result; Log("full"); return result; }
extern "C" bool __fastcall Exists(const void* path) { CHECK(path == g_path); Log("exists"); return g_there; }
extern "C" void* __fastcall AssignName(void* self, void*, const void* other) { CHECK(self == g_cached + 0x18 && other == &g_name && g_cached[0x25] == 0); Log("name"); return self; }
extern "C" void* __fastcall Clone(const void* self) { CHECK(self == g_file); Log("clone"); return &g_copy; }
extern "C" void __fastcall ResetFile(void* self, void*, void* file) { CHECK(self == g_cached + 0x1C && file == &g_copy); Log("keep"); }
extern "C" void* __fastcall Narrow(const void* self, void*, void* result) { CHECK(self == g_path); return Make(result, "C:/X.BIG"); }
extern "C" void* __fastcall FromText(void* self, void*, const char* text, long length) { CHECK(length == -1); return Make(self, text); }
extern "C" void* __fastcall AddString(void* result, char* const* left, char* const* right) { char text[200]; strcpy(text, *left); strcat(text, *right); return Make(result, text); }
extern "C" const char* __fastcall AsText(char* const* self) { Log(*self); return "kept text"; }
ALT ?ConvertPathToFullPath@CAFile@@SI?AVCWideString@@ABV2@@Z = FullPath/8
ALT ?PathExists@CAFile@@SI_NABVCWideString@@@Z = Exists/4
ALT ??4CWideString@@QAEABV0@ABV0@@Z = AssignName/12
ALT ?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ = Clone/4
ALT ?Reset@?$CCountedPointer@VCAFile@@@@QAEXPAVCAFile@@@Z = ResetFile/12
ALT ?ToCharString@CWideString@@QBE?AVCCharString@@XZ = Narrow/12
ALT ??0CCharString@@QAE@PBDJ@Z = FromText/16
ALT ??H@YI?AVCCharString@@ABV0@0@Z = AddString/12
ALT ??BCCharString@@QBEPBDXZ = AsText/4
#include <excpt.h>
static long g_thrown;
static int Filter(const void* info) { const unsigned long* record = *(const unsigned long* const*)info; if (record[0] != 0xE06D7363) return EXCEPTION_CONTINUE_SEARCH; g_thrown = *(const long*)record[6]; return EXCEPTION_EXECUTE_HANDLER; }      // the code of a C++ exception and its second parameter, the object
int main()
{
    int i; memset(g_cached, 0x5A, sizeof g_cached); g_there = true; Function(g_cached, 0, &g_name, 3, 7); CHECK(Here() == level); EXPECT("full exists open name clone keep close ~name base ~path "); CHECK(!g_alive);
    for (i = 0; i < 0x30; ++i) CHECK(g_cached[i] == (i == 0x25 || (i >= 4 && i < 8) ? 0 : i == 0x24 ? 1 : 0x5A));
    memset(g_cached, 0x5A, sizeof g_cached); g_there = false; g_file = 0; bool caught = false; __try { Function(g_cached, 0, &g_name, 3, 7); } __except (Filter(GetExceptionInformation())) { caught = true; }
    CHECK(caught && g_thrown == 10); EXPECT("full exists File does not exist: C:/X.BIG "); for (i = 0; i < 0x30; ++i) CHECK(g_cached[i] == 0x5A);
}
''')
