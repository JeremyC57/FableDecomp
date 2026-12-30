RS='''CCharString::CCharString(const char* text, long) { *(const char**)this = text; ++g_live; }
CCharString::~CCharString() { --g_live; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
'''
ts('008f4b00','the dragon takes the animation of the flight, shows it as far as the action has run, and gets the flying mode with its route, its speed and its last action',TCS and '''
    static long self[0x60], dragon[0x60], entry[1] = { 17 }, info[1], set[10]; static void* table[64]; table[62] = (void*)Frame; table[6] = (void*)Delay; float route[6] = { 21, 22, 23, 24, 25, 26 }; long me = (long)self, d = (long)dragon; self[0] = (long)table; self[3] = d; self[0x1d] = (long)entry; self[0x4e] = (long)route; F(self, 0x144) = 2.5f; self[0x53] = 0x44; self[0x54] = (long)info; info[0] = 3; g_new = (void*)g_place;
    CCreatureAction_DragonFlyInto* s = (CCreatureAction_DragonFlyInto*)self;
    #define RUN(time, all, wait) g_time = time; self[4] = all; g_delay = wait; s->CCreatureAction_DragonFlyInto::Initialise(); CHECK(g_live == 0 && F(self, 0x40) == time); WAS 'A', me, 1); WAS 'i', me); WAS 'f', me); WAS 's', d, 17)
    #define PART(x) CHECK(F(set, 0x1c) == x && F(set, 0x20) == x)
    RUN(1, 80, 0); END; g_set = set; RUN(1, 80, 0); WAS '6', me); END; PART(0.25f); RUN(1.5f, 50, 10); WAS '6', me); END; PART(0.5f); RUN(0.25f, 50, 10); WAS '6', me); END; PART(0); RUN(9, 50, 10); WAS '6', me); END; PART(1); CHECK(self[0x4b] == 0 && set[6] == 0 && set[9] == 0);
    Components(dragon, 0x31, (void*)0x800); g_set = 0; RUN(1, 80, 0); WAS 'n', 0x94); WAS 'm', d, me + 0x138, me + 0x12c, 10); WAS 'o', (long)g_place, 0x44, (long)info, 4); WAS 'p', (long)g_place); WAS 'a', 0x800, (long)g_place, 0x33); END; CHECK(F(self, 0x12c) == 21 && F(self, 0x130) == 22 && F(self, 0x134) == 23 && info[0] == 3);
    ((char*)self)[0x148] = 1; route[0] = 77; g_new = 0; RUN(1, 80, 0); WAS 'n', 0x94); WAS 'p', 0); WAS 'a', 0x800, 0, 0x33); END; CHECK(F(self, 0x12c) == 21);
''',TCS+'''static float g_time; static long g_delay; static void* g_new; static void* g_set; static long g_place[0x40]; static float __fastcall Frame(void* self, int) { Did('f', (long)self); return g_time; } static long __fastcall Delay(void* self, int) { Did('6', (long)self); return g_delay; }
long CMainGameComponent::ConstantFPS = 20;
'''+RS+'''void CCombatActionBase::SetCombatAnimation(const CCharString& name) { Did('A', (long)this, !strcmp(*(const char* const*)&name, "FLY_INTO")); }
void CCombatActionBase::Initialise() { Did('i', (long)this); }
namespace { CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase& creature, long action) { Did('s', (long)&creature, action); return (CAnimSet*)g_set; } }
void* __cdecl operator new(unsigned int size) { Did('n', size); return g_new; }
void __cdecl operator delete(void* p) { if (p) Did('d', (long)p); }
template<> CCountedPointer<CTCCreatureModeManager::CModeBase>::CCountedPointer(CTCCreatureModeManager::CModeBase* mode) { Did('p', (long)mode); ((long*)this)[0] = (long)mode; ((long*)this)[1] = 0x33; }
bool CTCCreatureModeManager::AddMode(CCountedPointer<CModeBase> mode) { Did('a', (long)this, ((long*)&mode)[0], ((long*)&mode)[1]); ((long*)&mode)[1] = 0; return true; }
// the mode is only looked at from outside: its constructor writes down what it is given
CTCCreatureModeManager::CModeBase::CModeBase(CThing& thing) : ParentThing(thing) { }
CTCCreatureModeManager::CModeBase::~CModeBase() { }
CCardinalSpline::~CCardinalSpline() { }
CAnimFilterOfGroup::~CAnimFilterOfGroup() { }
bool CAnimFilterOfGroup::operator()(const CAnimationEntry&) const { return false; }
CAnimFilterBase* CAnimFilterOfGroup::Clone() const { return 0; }
CCharString::CCharString() { ++g_live; }
namespace NCreatureMode {
CModeDragonFlyingBase::CModeDragonFlyingBase(CThing& thing) : CTCCreatureModeManager::CModeBase(thing) { }
CModeDragonFlyingBase::~CModeDragonFlyingBase() { }
void CModeDragonFlyingBase::AnimUpdate(CAnimateThing&) { }
unsigned long CModeDragonFlying::GetType() const { return 0; }
const CAnimFilterBase& CModeDragonFlying::GetAnimFilter() const { return *(const CAnimFilterBase*)0; }
void CModeDragonFlying::OnActivate() { }
void CModeDragonFlying::FrameUpdate() { }
void CModeDragonFlying::OnDeactivate() { }
CModeDragonFlying::~CModeDragonFlying() { }
CModeDragonFlying::CModeDragonFlying(CThing& thing, std::vector<C3DVector>& points, const C3DVector& previous, float speed, CCountedPointer<CCreatureActionBase> action) : CModeDragonFlyingBase(thing) { long* a = (long*)&action; Did('m', (long)&thing, (long)&points, (long)&previous, (long)(speed * 4)); Did('o', (long)this, a[0], a[1], a[1] ? *(long*)a[1] : -1); --g_live; }   // the name in its filter does not count
}
''',top='#define FABLE_RETAIL_CMODEBASE_CTOR\n')
ts('00859a70','every start of a strike by a living weapon with a trail becomes a strike event of at least frame 1; it takes the end that fits it, or goes; both frames wait for the delay, and the last end is kept',TCS and '''
    static long self[0x60], creature[0x40], sword[0x60], broken[0x60], stick[0x60], entry[1] = { 17 }, head[4], man[1]; static void* table[8]; static void* mt[1]; mt[0] = (void*)Events; man[0] = (long)mt; g_man = man; table[6] = (void*)Delay; long me = (long)self, c = (long)creature, m = (long)man, w = (long)sword; self[0] = (long)table; self[3] = c; self[0x1d] = (long)entry; self[0x2f] = (long)head; head[0] = head[1] = (long)head; self[0x30] = 77; g_delay = 5;
    Components(sword, 0x4c, (void*)0x700); Components(broken, 0x4c, (void*)0x701); ((char*)broken)[0x91] = 1; SOpen* s = (SOpen*)self;
    static const SEvent ev[9] = { { "S_a", 0, sword }, { "XX", 0.25f, sword }, { "E_a", 0.5f, sword }, { "WS_b", 1, broken }, { "BL", 2, stick }, { "WS_c", 3, sword }, { "WE_c", 3.5f, sword }, { "SBL", 4, sword }, { "S_n", 4, 0 } }; g_ev = ev;
    #define RUN(n) g_n = n; s->SetupCombatStrikeEvents(); CHECK(g_live == 0)
    RUN(9); END; CHECK(self[0x30] == 77); ((char*)self)[0x63] = 1; RUN(9); WAS 'm'); WAS 'E', m, 17);
    WAS 'T', c, 0, 0); WAS 'x', 0x700, 0); WAS 'h', 0, 0); WAS 'n', 0x28); WAS 'c', w, 40, 'p', 1); WAS 'f', 0); WAS 'T', c, 3, 1); WAS 'T', c, 4, 6); WAS 'T', c, 5, 1); WAS 'x', 0x700, 5); WAS 'h', 5, 1); WAS 'n', 0x28); WAS 'c', w, 45, 'p', 90); WAS 'f', 1);
    WAS 'T', c, 7, 2); WAS 'x', 0x700, 7); WAS 'h', 7, 2); WAS 'n', 0x28); WAS 'c', w, 47, 'p', 120); WAS 'f', 2); WAS 'T', c, 8, 0); WAS '6', me); WAS '6', me); WAS 'k', (long)g_made[2]); WAS 'd', 1); END;
    CHECK(self[0x30] == 111 && ((long*)g_made[0])[3] == 6 && ((long*)g_made[0])[4] == 21 && ((long*)g_made[1])[3] == 95 && ((long*)g_made[1])[4] == 111); long* first = (long*)head[0]; long* second = (long*)first[0]; CHECK((void*)first[2] == g_made[0] && (void*)second[2] == g_made[1] && second[0] == (long)head && head[1] == (long)second && first[1] == (long)head && *(long*)first[3] == 1);
    // the end that is found may not lie before the start
    head[0] = head[1] = (long)head; g_nmade = 0; g_early = true; g_delay = 0; RUN(1); CHECK(self[0x30] == 3 && ((long*)g_made[0])[3] == 1 && ((long*)g_made[0])[4] == 3); g_did = 0; head[0] = head[1] = (long)head; g_nmade = 0; g_early = false; RUN(0); WAS 'm'); WAS 'E', m, 17); END; CHECK(self[0x30] == 0);
''',TCS+'''namespace std { template <class T, class A> void list<T, A>::push_back(const T& x) { insert(end(), x); } }   // the row 0x0085AE20
template void std::list<CCountedPointer<CCombatActionBase::CStrikeEvent> >::push_back(const CCountedPointer<CCombatActionBase::CStrikeEvent>&);
struct SOpen : CCombatActionBase { using CCombatActionBase::SetupCombatStrikeEvents; };   // protected in the class
static long g_delay; static long __fastcall Delay(void* self, int) { Did('6', (long)self); return g_delay; }
long CMainGameComponent::ConstantFPS = 30;
struct SEvent { const char* Name; float Time; void* Thing; }; static const SEvent* g_ev; static int g_n; static void* g_man; static bool g_early; static void* g_made[4]; static int g_nmade;
static long* Text(const char* text) { long* p = (long*)calloc(4, 4); p[0] = (long)text; p[1] = strlen(text); p[2] = p[1] + 1; p[3] = 1; return p; }
CCharString::CCharString(const char* text, long) { *(long**)this = Text(text); }
CCharString::CCharString(const CCharString& other) { *(long*)this = *(const long*)&other; }
CCharString::~CCharString() { --g_live; }
const char CCharString::NullChar = 0;
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)((long*)this)[1]; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
const CCharString STRIKE_EVENT_WEAPON_START_IDENTIFIER("WS_"), STRIKE_EVENT_WEAPON_END_IDENTIFIER("WE_"), STRIKE_EVENT_START_IDENTIFIER("S_"), STRIKE_EVENT_END_IDENTIFIER("E_"), STRIKE_EVENT_BEGIN_LEGACY("BL"), STRIKE_EVENT_END_LEGACY("EL"), SECONDARY_STRIKE_EVENT_BEGIN_LEGACY("SBL"), SECONDARY_STRIKE_EVENT_END_LEGACY("SEL");
static void __fastcall Events(void* self, int, unsigned long animation, long* out) { Did('E', (long)self, animation); if (!g_n) return; out[0] = (long)calloc(g_n, 8); out[1] = out[2] = out[0] + 8 * g_n; for (int i = 0; i < g_n; ++i) { ((long*)out[0])[2 * i] = (long)Text(g_ev[i].Name); ((float*)out[0])[2 * i + 1] = g_ev[i].Time; ++g_live; } }
static int Index(const CCharString& name) { for (int i = 0; i < g_n; ++i) if (**(const char* const* const*)&name == g_ev[i].Name) return i; return -1; }
NAnimationEvents::CManager& __fastcall NAnimationEvents::GetGameEventManager() { Did('m'); return *(CManager*)g_man; }
long CTCWeaponTrail::GetStrikeEventIndexFromEventName(const CCharString& name) { int i = Index(name); Did('x', (long)this, i); return 40 + i; }
namespace {
// the third flag has a value only for the old names
CThing* __fastcall GetThingDoingDamageFromCreatureAndEventName(CThing& creature, const CCharString& name, bool weapon, bool legacy, bool primary) { int i = Index(name); Did('T', (long)&creature, i, weapon | legacy << 1 | (legacy && primary) << 2); return (CThing*)g_ev[i].Thing; }
void __fastcall GetHelperPointNamesFromStrikeEventName(const CCharString& name, std::vector<CCharString>& names, bool weapon, bool legacy, bool primary) { Did('h', Index(name), weapon | legacy << 1 | (legacy && primary) << 2); long* v = (long*)&names; v[0] = (long)calloc(2, 4); v[1] = v[2] = v[0] + 8; ((long*)v[0])[0] = (long)Text("p"); ((long*)v[0])[1] = (long)Text("q"); g_live += 2; }
// the nearest end behind the start
void CGetMatchingStrikeEndEventName::operator()(std::pair<CCharString, float>& event) { const char* text = **(char***)&event; long frame = (long)(event.second * 30); if (g_early) { BestEventEndFrame = StrikeEvent->StartFrame; FoundEvent = true; } else if ((text[0] == 'E' || text[1] == 'E') && frame > StrikeEvent->StartFrame && frame < BestEventEndFrame) { BestEventEndFrame = frame; FoundEvent = true; } }
}
static void* __cdecl Give(unsigned int size) { return calloc(1, size); }
void* __cdecl operator new(unsigned int size) { Did('n', size); return Give(size); }
void __cdecl operator delete(void* p) { Did('d', p != 0); }
static void __fastcall DeleteStrike(void* data, int) { Did('k', (long)data); }
CCombatActionBase::CStrikeEvent::CStrikeEvent(CThing* weapon, long index, const CCharString& helper, long start, bool is_weapon, bool legacy, bool primary) : HelperPointName(helper), StrikeEventIndex(index), StartFrame(start) { Did('c', (long)weapon, index, ***(char***)&helper, start); }
template<> CCountedPointer<CCombatActionBase::CStrikeEvent>::CCountedPointer(CCombatActionBase::CStrikeEvent* data) { long* info = (long*)calloc(3, 4); info[0] = 1; info[1] = (long)DeleteStrike; info[2] = (long)data; ((void**)this)[0] = data; ((long**)this)[1] = info; Did('f', g_nmade); g_made[g_nmade++] = data; }
''')
