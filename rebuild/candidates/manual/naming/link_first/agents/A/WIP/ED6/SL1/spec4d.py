# the last five of C_SLOT_4
HEAL="14"
SCR={'??0CScriptThing@@QAE@ABV0@@Z':'@thing_copy@12','??1CScriptThing@@UAE@XZ':'@thing_end@4','?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z':'@set_predicate@12',
  '?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ':'@is_ending@4','??0CCharString@@QAE@PBDJ@Z':'@text_make@16','??1CCharString@@QAE@XZ':'@text_end@4','?IsDistanceBetweenThingsUnder@@YI_NABVCScriptThing@@0M@Z':'@is_near@12'}
SCF='''// The entity: its class table, the game interface, the thing Me (3 words), the parent script, the master data. gLog is the order of the calls, gBad counts wrong arguments.
extern "C" void* alive_table[]; static unsigned int gEntity[8], gHero[3]; static void* gGameTable[1000]; static void* gGame[1] = { gGameTable };
static char gLog[256]; static int gAt, gBad, gTests, gStop, gNear, gTexts; static unsigned int* gThing;
static void step(char c, int right) { if (gAt < 255) gLog[gAt++] = c; gBad += !right; }
extern "C" void* __fastcall thing_copy(unsigned int* self, int, unsigned int* from) { step('c', from == gEntity + 2); gThing = self; for (int i = 0; i < 3; ++i) self[i] = from[i]; return self; }        // CScriptThing copy 0x004ABE90
extern "C" void __fastcall thing_end(unsigned int* self) { step('e', self == gThing && self[-1] == (unsigned int)alive_table); }        // ~CScriptThing 0x004AA840
extern "C" void __fastcall set_predicate(void* self, int, unsigned int* predicate) { step('S', self == gEntity && predicate[0] == (unsigned int)alive_table && predicate + 1 == gThing); }        // 0x00F35B10
extern "C" bool __fastcall is_ending(void* self) { step('T', self == gEntity); return ++gTests == gStop; }        // 0x00F35B30
extern "C" void* __fastcall text_make(const char** self, int, const char* text, long length) { ++gTexts; gBad += length != -1; *self = text; return self; }        // 0x0099EBF0
extern "C" void __fastcall text_end(const char** self) { --gTexts; *self = 0; }        // 0x0099EAE0
extern "C" bool __fastcall is_near(void* a, void* b, float distance) { step('D', a == gEntity + 2 && b == gHero && distance == @DIST@f); return gNear-- > 0; }        // 0x00CBE2FF
static void __fastcall new_frame(void* self) { step('N', self == gGame); }        // slot 7 of the game interface
static void* __fastcall get_hero(void* self) { step('H', self == gGame); return gHero; }        // slot 70
'''
SCM='''    for (int i = 0; i < 1000; ++i) gGameTable[i] = (void*)not_called; gGameTable[7] = (void*)new_frame; gGameTable[70] = (void*)get_hero; gEntity[1] = (unsigned int)gGame;
'''
SCE='''    // slot 2 of the predicate's table, the deleting destructor: the thing, the base class's table, the free on bit 0 alone
    for (unsigned int flags = 0; flags < 4; ++flags) {
        unsigned int p[4] = { 1, 2, 3, 4 }; gThing = p + 1; gAt = gN = 0; p[0] = (unsigned int)alive_table; void* r = ((void* (__fastcall*)(void*, int, unsigned int))alive_table[2])(p, 7, flags);
        ok &= r == p && gAt == 1 && gLog[0] == 'e' && p[0] == (unsigned int)predicate_table && gN == (int)(flags & 1) && (!gN || is(0, 'f', p));
    }
    ok &= gBad == 0 && gTexts == 0;
'''
SCT={'??_7CIsThingAlive@NScript@@6B@':'alive_table','??_7CPredicateBase@NScript@@6B@':'predicate_table'}
@reg('00d2c530')
def f():
    gen('00d2c530','CBattleGuard::Main()',('?Main@CBattleGuard@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ','@target@4'),
    {**SCR,'??0CBaseObject@@IAE@XZ':'@object_make@4','??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ':'@resource_end@4','?FadeOutAndKillEntity@@YIXABVCScriptThing@@M_N1@Z':'@fade_out@16'},
    SCF.replace('@DIST@','18.0')+'''extern "C" void* resource_table[]; extern "C" void* predicate_table[]; static unsigned int* gResource;
extern "C" void* __fastcall object_make(unsigned int* self) { step('r', 1); gResource = self; self[0] = 0x11111111u; self[1] = self[2] = self[3] = 0xCCCCCCCCu; return self; }        // CBaseObject() 0x0099A380
extern "C" void __fastcall resource_end(unsigned int* self) { step('R', self == gResource && self[0] == (unsigned int)resource_table && self[2] == 0 && self[3] == 0); }        // 0x007E74D0
extern "C" void __fastcall fade_out(void* thing, float time, bool a, bool b) { step('K', thing == gEntity + 2 && time == 1.0f && a && b); }        // 0x00CBE716
static void __fastcall set_faction(void* self, int, void* thing, const char** faction) { step('F', self == gGame && thing == gEntity + 2 && gTexts == 1 && !std::strcmp(*faction, "FACTION_VILLAGERS")); }        // slot 601
extern "C" void __fastcall target(void* self);
''',SCM+'''    gGameTable[601] = (void*)set_faction;
    // the thread ends at the test number stop (0: never); the hero is near for that many passes
    static const struct { int stop, near_passes; const char* want; } kCase[] = { { 1, 0, "cSeNT" }, { 0, 0, "cSeNTrFHDTKR" }, { 2, 0, "cSeNTrFHDTR" }, { 2, 3, "cSeNTrFHDNTR" }, { 3, 3, "cSeNTrFHDNTHDNTR" },
        { 0, 3, "cSeNTrFHDNTHDNTHDNTHDTKR" }, { 5, 3, "cSeNTrFHDNTHDNTHDNTHDTR" } };
    for (int i = 0; i < 7; ++i) {
        gAt = gTests = gN = 0; gStop = kCase[i].stop; gNear = kCase[i].near_passes; target(gEntity); gLog[gAt] = 0; ok &= std::strcmp(gLog, kCase[i].want) == 0 && gN == 0;
    }
'''+SCE,{**SCT,'??_7CScriptGameResourceObjectScriptedThingBase@@6B@':'resource_table'})
@reg('00df9710')
def f():
    gen('00df9710','CIsAGuard::Main()',('?Main@CIsAGuard@CQ_TraderConflictEvilScript@NScript@@EAEXXZ','@target@4'),SCR,
    SCF.replace('@DIST@','15.0')+'''extern "C" void* predicate_table[]; static unsigned char gParent[0x80]; static void* gThingTable[79]; static int gAny, gByHero, gAbility, gHeal;
static int is_hero(const char** who) { return gTexts >= 1 && !std::strcmp(*who, "SCRIPT_NAME_HERO"); }
static bool __fastcall is_hit(void* self, int, const char** who) { if (!**who) { step('a', self == gEntity + 2); return gAny != 0; } step('b', self == gEntity + 2 && is_hero(who)); return gByHero != 0; }        // slot 21 of CScriptThing
static bool __fastcall is_hit_by(void* self, int, int ability, const char** who) { step('z', self == gEntity + 2 && ability == @HEAL@ && is_hero(who)); return gHeal != 0; }        // slot 41
static bool __fastcall is_hit_by_any(void* self, int, const char** who) { step('y', self == gEntity + 2 && is_hero(who)); return gAbility != 0; }        // slot 42
static void __fastcall modify_health(void* self, int, void* thing, float amount, bool kill) { step('h', self == gGame && thing == gEntity + 2 && amount == 40.0f && !kill); }        // slot 265
extern "C" void __fastcall target(void* self);
'''.replace('@HEAL@',HEAL),SCM+'''    gGameTable[265] = (void*)modify_health; for (int i = 0; i < 79; ++i) gThingTable[i] = (void*)not_called;
    gThingTable[21] = (void*)is_hit; gThingTable[41] = (void*)is_hit_by; gThingTable[42] = (void*)is_hit_by_any; gEntity[2] = (unsigned int)gThingTable; gEntity[5] = (unsigned int)gParent;
    // hit by anything, by the hero, by an ability of the hero, by the healing one; near; the test number that ends the thread; the calls; the player is engaged afterwards
    static const struct { int any, hero, ability, heal, near_passes, stop; const char* want; int engaged; } kCase[] = {
        { 0, 0, 0, 0, 0, 1, "cSeNT", 0 }, { 0, 0, 0, 0, 0, 2, "cSeNTT", 0 }, { 0, 0, 0, 0, 0, 3, "cSeNTTNT", 0 },
        { 0, 0, 0, 0, 0, 4, "cSeNTTNTabyHDNT", 0 },                    // nothing hits it
        { 1, 0, 0, 0, 0, 5, "cSeNTTNTabyThHDNT", 0 },                 // hit by something else: it loses health
        { 1, 0, 0, 0, 0, 4, "cSeNTTNTabyT", 0 },
        { 1, 0, 1, 1, 0, 5, "cSeNTTNTabyzThHDNT", 0 },                // the hero only healed it
        { 1, 0, 1, 0, 0, 5, "cSeNTTNTabyzbyzTHDT", 1 },               // another ability of the hero: the player is engaged
        { 1, 0, 1, 0, 0, 6, "cSeNTTNTabyzbyzTHDTNT", 1 },
        { 1, 0, 1, 0, 0, 4, "cSeNTTNTabyzbyzT", 0 },
        { 1, 1, 0, 0, 0, 5, "cSeNTTNTabbTHDT", 1 }, { 0, 1, 1, 1, 0, 5, "cSeNTTNTabTHDT", 1 }, { 0, 0, 1, 0, 0, 5, "cSeNTTNTabyzTHDT", 1 }, { 0, 0, 1, 1, 0, 4, "cSeNTTNTabyzHDNT", 0 },
        { 0, 0, 0, 0, 1, 5, "cSeNTTNTabyHDTT", 1 }, { 0, 0, 0, 0, 1, 4, "cSeNTTNTabyHDT", 0 },          // the hero is near
        { 1, 1, 1, 1, -1, 3, "cSeNTTT", 1 }, { 1, 1, 1, 1, -1, 5, "cSeNTTTNTT", 1 } };                                   // the player is engaged from the start
    for (int i = 0; i < 18; ++i) {
        gAny = kCase[i].any; gByHero = kCase[i].hero; gAbility = kCase[i].ability; gHeal = kCase[i].heal; gNear = kCase[i].near_passes; gStop = kCase[i].stop;
        std::memset(gParent, 0, sizeof gParent); gParent[0x6A] = gNear < 0; gAt = gTests = gN = 0; target(gEntity); gLog[gAt] = 0;
        ok &= std::strcmp(gLog, kCase[i].want) == 0 && gParent[0x6A] == kCase[i].engaged && gN == 0;
        if (std::strcmp(gLog, kCase[i].want)) std::printf("%d: %s wanted %s\\n", i, gLog, kCase[i].want);
    }
'''+SCE,SCT)
UP='@CUserProfileManager@@QBEMXZ'; GET=['GetSoundVolume','GetDialogueVolume','GetMusicVolume','GetHUDAlpha','GetGamma','GetTextureDetail','GetCameraSensitivity','GetMeshDetail','GetEffectsDetail','GetMaxShadowDetail','GetMaxTextureDetail','GetMaxMeshDetail','GetMaxEffectsDetail']
@reg('0054bbb0')
def f():
    gen('0054bbb0','CSlider::GetValueFromProfile()',('?GetValueFromProfile@CSlider@NUISystem@@MAEXXZ','@target@4'),
    {'?Get@CUserProfileManager@@SIAAV1@XZ':'@get_profile@0','??A?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEAAVCUIState@NUISystem@@ABK@Z':'-',**{'?'+g+UP:'@profile_%d@4'%i for i,g in enumerate(GET)}},
    '''// Each getter of the profile has a number: 0 to 8 give a value (2 to 10), 9 to 12 a maximum (5, 9, 17, 33). The minimum is 1, so the divisions are exact.
static unsigned char gProfile[0x180]; static unsigned char gSlider[0x1E0]; static float gState[16]; static int gBad;
static float& at(int offset) { return *(float*)(gSlider + offset); }
static float got_value(int which) { return which < 9 ? which + 2.0f : (1 << (which - 7)) + 1.0f; }
static float got(int which, void* self) { note('p', self, which); return got_value(which); }
'''+''.join('extern "C" float __fastcall profile_%d(void* self) { return got(%d, self); }        // %s\n'%(i,i,g) for i,g in enumerate(GET))+'''extern "C" void* __fastcall get_profile() { return gProfile; }        // 0x0040D2A0
namespace NUISystem { class CUIState; }
namespace std { template<class K> struct less; template<class T> class allocator; template<class A, class B> struct pair;
template<class K, class T, class C, class A> class map { public: T& operator[](const K& key); }; }
typedef std::map<unsigned long, NUISystem::CUIState, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, NUISystem::CUIState> > > CStates;
template<> NUISystem::CUIState& CStates::operator[](const unsigned long& key) { note('m', this, key); return *(NUISystem::CUIState*)gState; }        // 0x0042D5B1, a template name has no alias
static void __fastcall change_position(void* self, int, const float* delta, float time, bool linear) { note('c', self, *(const unsigned int*)&delta[0], *(const unsigned int*)&delta[1]); gBad += time != 0.0f || linear; }        // slot 32
static void* gTable[33];
static unsigned int bits(float x) { return *(unsigned int*)&x; }
extern "C" void __fastcall target(void* self);
''','''    for (int i = 0; i < 32; ++i) gTable[i] = (void*)not_called; gTable[32] = (void*)change_position;
    // the action, the getter of the value (-1: the shadow detail, a member), the getter of the maximum (0: none)
    static const struct { long action; int value, maximum; } kCase[] = { { 0x29, 0, 0 }, { 0x58, 1, 0 }, { 0x2A, 2, 0 }, { 0x4E, 3, 0 }, { 0x28, 4, 0 }, { 0x103, -1, 9 }, { 0x10A, 5, 10 }, { 0x13E, 6, 0 }, { 0x12A, 7, 11 }, { 0x12B, 8, 12 } };
    for (long action = -2; action < 0x180; ++action) for (int form = 0; form < 5; ++form) {        // form 4: both ranges are negative
        int value_getter = -2, maximum_getter = 0; for (int i = 0; i < 10; ++i) if (kCase[i].action == action) { value_getter = kCase[i].value; maximum_getter = kCase[i].maximum; }
        float maximum = maximum_getter ? got_value(maximum_getter) : 17.0f, min_x = form == 4 ? maximum + 16.0f : form & 2 ? maximum : 1.0f, max_y = form == 4 ? -6.0f : form & 1 ? 2.0f : 10.0f;        // no range: the thumb does not move
        std::memset(gSlider, 0, sizeof gSlider); std::memset(gProfile, 0, sizeof gProfile); *(void**)gSlider = gTable; *(long*)(gSlider + 0x1D4) = action;
        at(0x34) = 3.0f; at(0x38) = 5.0f; at(0x184) = 64.0f; at(0x188) = 32.0f; at(0x18C) = min_x; at(0x190) = 2.0f; at(0x194) = 17.0f; at(0x198) = max_y; at(0x1A8) = 12.5f; at(0x1B1) = 21.0f; at(0x1B9) = 22.0f;
        gProfile[0xC] = form & 1; *(float*)(gProfile + 0x40) = 6.0f; *(float*)(gProfile + 0xFC) = 12.0f; gState[2] = 100.0f; gState[3] = 200.0f; gN = 0;
        unsigned char before[0x1E0]; std::memcpy(before, gSlider, sizeof before); target(gSlider);
        if (value_getter == -2) { ok &= gN == 0 && std::memcmp(before, gSlider, sizeof before) == 0; continue; }        // any other action: nothing
        float value = value_getter >= 0 ? got_value(value_getter) : form & 1 ? 12.0f : 6.0f; int n = 0;
        if (value_getter >= 0) ok &= is(n++, 'p', gProfile, value_getter); if (maximum_getter) ok &= is(n++, 'p', gProfile, maximum_getter);
        float x = maximum == min_x ? 0.0f : (value - min_x) * 64.0f / (maximum - min_x) - 3.0f, y = max_y == 2.0f ? 0.0f : (12.5f - 2.0f) * 32.0f / (max_y - 2.0f) - 5.0f;
        ok &= is(n, 'c', gSlider, bits(x), bits(y)) && is(n + 1, 'm', gSlider + 0x24, 0) && gN == n + 2 && gState[2] == 100.0f + x && gState[3] == 200.0f + y;
        float* f = (float*)(before + 0x1A4); *f = value; *(float*)(before + 0x1AD) = value; *(float*)(before + 0x1B5) = value; *(float*)(before + 0x194) = maximum; ok &= std::memcmp(before, gSlider, sizeof before) == 0;
    }
    ok &= gBad == 0;
''',delete=False)
@reg('00d0c2c0')
def f():
    F='@CBanditForger@CQ_BanditCampBossBattleScript@NScript@@'; gen('00d0c2c0','CBanditForger::Alloc(CQ_BanditCampBossBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)',('?Alloc'+F+'SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z','@target@16'),
    {'??0CScriptThing@@QAE@ABV0@@Z':'@thing_copy@12'},'''extern "C" void* forger_table[]; extern "C" void* entity_table[];
static unsigned int gBlock[3][8]; static int gNews, gFail;
void* operator new(unsigned int size) { void* p = gNews == gFail ? 0 : gBlock[gNews]; ++gNews; note('n', p, size); return p; }
extern "C" void* __fastcall thing_copy(unsigned int* self, int, unsigned int* from) { note('c', self, (unsigned int)from, self[-2] == (unsigned int)entity_table, self[-1]); for (int i = 0; i < 3; ++i) self[i] = from[i]; return self; }        // CScriptThing copy 0x004ABE90
static void* __fastcall delete_it(void* self, int, unsigned int flags) { note('D', self, flags); return self; }
extern "C" void* __fastcall target(void* result, void* parent, void* data, void* me);
''','''    unsigned int parent[0x60 / 4], me[3] = { 0x31, 0x32, 0x33 }, data; for (int i = 0; i < 0x18; ++i) parent[i] = 0x100 + i;
    for (gFail = 2; gFail >= 0; --gFail) {                     // both blocks; no memory for the count block; none for the entity
        unsigned int r[2] = { 9, 9 }; gN = gNews = 0; for (int i = 0; i < 8; ++i) gBlock[0][i] = gBlock[1][i] = 0xCCCCCCCCu;
        ok &= target(r, parent, &data, me) == r && is(0, 'n', gFail ? gBlock[0] : 0, 0x20);
        if (!gFail) { ok &= gN == 1 && r[0] == 0 && r[1] == 0; break; }
        unsigned int* e = gBlock[0]; unsigned int* b = gBlock[1];
        ok &= gN == 3 && is(1, 'c', e + 2, (unsigned int)me, 1, parent[0x10]) && is(2, 'n', gFail == 2 ? b : 0, 0xC) && r[0] == (unsigned int)e && r[1] == (gFail == 2 ? (unsigned int)b : 0);
        ok &= e[0] == (unsigned int)forger_table && e[1] == parent[0x10] && e[2] == 0x31 && e[3] == 0x32 && e[4] == 0x33 && e[5] == (unsigned int)parent && e[6] == (unsigned int)&data;
        if (gFail == 1) continue;
        ok &= b[0] == 1 && b[2] == (unsigned int)e && b[3] == 0xCCCCCCCCu;
        // the function of the count block deletes the object through slot 0, and leaves a null alone
        void* table[1] = { (void*)delete_it }; void* object[1] = { table }; gN = 0; ((void (__fastcall*)(void*))b[1])(object); ok &= gN == 1 && is(0, 'D', object, 1); ((void (__fastcall*)(void*))b[1])(0); ok &= gN == 1;
    }
''',{'??_7CBanditForger@CQ_BanditCampBossBattleScript@NScript@@6B@':'forger_table','??_7CEntityScriptBase@@6B@':'entity_table'},new=True)
@reg('00555eb0')
def f():
    U='@NUISystem@@'; gen('00555eb0','CScrollableList::Initialise()',('?Initialise@CScrollableList@NUISystem@@UAEXXZ','@target@4'),
    {'??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z':'@action_pointer@12','??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z':'@component_pointer@12','??0CAction@NUISystem@@QAE@XZ':'@action_make@4',
     '?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z':'@add_param@16','?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@J@Z':'@create_component@12','?GetInstance@CManager@NUISystem@@SIPAV12@XZ':'@get_manager@0',
     '?Initialise@CChangingStateComponent@NUISystem@@UAEXXZ':'@base_initialise@4','?UpdateVisibleList@CScrollableList@NUISystem@@IAEXMM@Z':'@update_list@16'},'''extern "C" void* value_table[];
static unsigned int gList[0x180 / 4], gManager[1], gArrow[2][1], gParent[1], gNews[4][4], gHeads[2][3], gCount[4][3]; static int gNew, gMade, gHead, gPointers, gBad; static unsigned int gDefinition[0x150 / 4];
void* operator new(unsigned int size) { void* p = gNews[gNew++ & 3]; note('n', p, size); return p; }
static void __fastcall destroy_it(void* object) { note('x', object); }
static void* counted(unsigned int* self, void* object) { unsigned int* c = gCount[gPointers++ & 3]; c[0] = 1; c[1] = (unsigned int)destroy_it; c[2] = (unsigned int)object; self[0] = (unsigned int)object; self[1] = (unsigned int)c; return self; }
extern "C" void* __fastcall action_pointer(unsigned int* self, int, void* object) { note('q', object); return counted(self, object); }        // 0x0042AA29
extern "C" void* __fastcall component_pointer(unsigned int* self, int, void* object) { note('o', object); return counted(self, object); }        // 0x00429C15
extern "C" void* __fastcall action_make(unsigned int* self) { unsigned int* h = gHeads[gHead++ & 1]; h[0] = h[1] = (unsigned int)h; self[1] = (unsigned int)h; note('a', self); return self; }        // CAction() 0x0042BE50
extern "C" void __fastcall add_param(unsigned int* self, int, void* param, unsigned int* action) { note('P', self, (unsigned int)param, action[0], self[0]); }        // CAction::AddParam 0x0053FDE0
extern "C" void* __fastcall create_component(void* self, int, long definition) { gBad += self != gManager; void* p = gArrow[gMade++ & 1]; note('C', p, definition); return p; }        // 0x0041D21B
extern "C" void* __fastcall get_manager() { return gManager; }        // 0x0041E5F2
extern "C" void __fastcall base_initialise(void* self) { note('b', self); }        // CChangingStateComponent::Initialise 0x0052C730
extern "C" void __fastcall update_list(void* self, int, float move, float fade) { gBad += move != 0.0f || fade != 0.0f; note('u', self); }        // 0x00555A90
static void* __fastcall get_definition(void* self, int, void** result) { note('d', self); *result = gDefinition; return result; }        // slot 108, GetDef
static void* __fastcall get_parent(void* self) { gBad += self != gList; return gParent; }        // slot 52
static void __fastcall set_parent(void* self, int, void* parent) { note('s', self, (unsigned int)parent); }        // slot 51
static void __fastcall initialise(void* self) { note('i', self); }        // slot 43
static void __fastcall add_action(void* self, int, unsigned int* action) { note('A', self, action[0]); }        // slot 80
static void __fastcall add_child(void* self, int, unsigned int* child) { note('h', self, child[0]); }        // slot 59 of the parent
static void __fastcall end_definition(void* self) { note('e', self); }        // slot 1 of the definition
extern "C" void __fastcall target(void* self);
''','''    static void* own[110]; static void* arrow[110]; static void* parent[110]; static void* definition[2] = { (void*)not_called, (void*)end_definition };
    for (int i = 0; i < 110; ++i) own[i] = arrow[i] = parent[i] = (void*)not_called;
    own[108] = (void*)get_definition; own[52] = (void*)get_parent; arrow[51] = (void*)set_parent; arrow[43] = (void*)initialise; arrow[80] = (void*)add_action; parent[59] = (void*)add_child;
    for (int form = 0; form < 8; ++form) {                     // bit 0: an up arrow, bit 1: a down arrow, bit 2: nobody else holds the definition
        for (int i = 0; i < 0x60; ++i) gList[i] = 0xCCCCCCCCu; gList[0] = (unsigned int)own; gParent[0] = (unsigned int)parent; gArrow[0][0] = gArrow[1][0] = (unsigned int)arrow;
        unsigned char* d = (unsigned char*)gDefinition; std::memset(d, 0, sizeof gDefinition); gDefinition[0] = (unsigned int)definition; gDefinition[1] = form & 4 ? 1 : 2; *(float*)(d + 0x58) = 47.0f; *(long*)(d + 0x142) = 6; *(float*)(d + 0x146) = 8.0f;
        if (form & 1) *(long*)(d + 0x134) = 77; if (form & 2) *(long*)(d + 0x130) = 78;
        for (int i = 0; i < 4; ++i) for (int k = 0; k < 4; ++k) gNews[i][k] = 0xCCCCCCCCu;
        gN = gNew = gMade = gHead = gPointers = gMalloc = 0; target(gList); gMalloc = -1;
        int n = 2, a = 0; ok &= is(0, 'b', gList) && is(1, 'd', gList) && gList[0x15C / 4] == 0 && gList[0x164 / 4] == 6 && *(float*)&gList[0x168 / 4] == 8.0f && gList[0x160 / 4] == 5 && gList[0x16C / 4] == 0xCCCCCCCCu;
        for (int side = 0; side < 2; ++side) {
            if (!(form >> side & 1)) { ok &= gList[0x170 / 4 + side] == 0xCCCCCCCCu; continue; }
            void* p = gArrow[a]; unsigned int* act = gNews[a * 2]; unsigned int* value = gNews[a * 2 + 1]; unsigned int* node = gHeap[a]; unsigned int* head = gHeads[a]; unsigned int* c = gCount[a * 2];
            ok &= gList[0x170 / 4 + side] == (unsigned int)p && is(n, 'C', p, 77 + side) && is(n + 1, 'o', p) && is(n + 2, 'h', gParent, (unsigned int)p) && is(n + 3, 's', p, (unsigned int)gParent) && is(n + 4, 'i', p);
            ok &= is(n + 5, 'n', act, 0x10) && is(n + 6, 'a', act) && is(n + 7, 'q', act) && is(n + 8, 'n', value, 0xC) && is(n + 9, 'm', node, 0xC) && is(n + 10, 'P', act, (unsigned int)(gList + 6), (unsigned int)act, 0x123) && is(n + 11, 'A', p, (unsigned int)act);
            ok &= is(n + 12, 'x', act) && is(n + 13, 'f', c + 3) && is(n + 14, 'x', p) && is(n + 15, 'f', c); n += 16; ++a;
            ok &= value[0] == (unsigned int)value_table && value[1] == 3 && value[2] == (unsigned int)(0x10 + side) && node[0] == (unsigned int)head && node[1] == (unsigned int)head && node[2] == (unsigned int)value && head[0] == (unsigned int)node && head[1] == (unsigned int)node;
        }
        ok &= is(n++, 'u', gList) && gDefinition[1] == (form & 4 ? 0u : 1u); if (form & 4) ok &= is(n++, 'e', gDefinition); ok &= gN == n;
    }
    for (unsigned int flags = 0; flags < 4; ++flags) for (int which = 0; which < 2; ++which) {            // slot 0 of both parameter classes: the free on bit 0 alone
        unsigned int p[3] = { 0, 3, 5 }; gN = 0; void* r = ((void* (__fastcall*)(void*, int, unsigned int))(which ? param_table : value_table)[0])(p, 7, flags); ok &= r == p && gN == (int)(flags & 1) && (!gN || is(0, 'f', p)) && p[1] == 3;
    }
    ok &= gBad == 0;
''',{'??_7CActionParamSLONG@NUISystem@@6B@':'value_table','??_7CActionParam@NUISystem@@6B@':'param_table'},new=True)
