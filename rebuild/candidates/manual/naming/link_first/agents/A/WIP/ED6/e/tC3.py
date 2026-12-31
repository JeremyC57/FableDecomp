"""tC3.py [STAGE] : own-object tests of the 06C rows whose text was changed by hand last: 008942c0 00d1e310 009f9a50 0045228f. Undefined names without a stub here end in NotCalled, which fails the test."""
import sys,os
ST=sys.argv[1] if len(sys.argv)>1 else 'w/06C'; src=open(os.environ['S']+'/keep/ED6/e/tA2.py').read(); exec(src[:src.index('# ---- deque storage')].replace('w/06A',ST))
_ext=ext; REST={}
def T2(a,what,own,stubs,body,main,nc=False,skip=()):
    global ext; U=_ext(a); keep=[u for u in U if any(u.startswith(k) for k in stubs) or u.startswith('??3@')]; other=[u for u in U if u not in keep and u[0]=='?' and not any(u.startswith(s) for s in skip)]
    assert nc or not other,(a,other); ext=lambda _:[u for u in keep if not u.startswith('??3@')]
    if nc: body=''.join('#pragma comment(linker, "/alternatename:%s=@NotCalled@4")\n'%u for u in sorted(other))+'static int g_notcalled; extern "C" void __fastcall NotCalled(void*) { ++g_notcalled; }\n'+body
    T(a,what,own or '@row@0',stubs,body,main); ext=_ext
    if not own:
        q=ST+'/rebuild/tests/'+ent[a]['TestSource']; x=[l for l in open(q).read().split('\n') if 'alternatename:@row@0' not in l]; open(q,'w',newline='').write('\n'.join(x))
T2('008942c0','CGameScriptInterface::MsgOnChestOpeningCancelled() const','@row@8',{'?RemoveMessage@':'@remove_message@12','?GetMaxWorld':'@max_frame@8','?GetMinWorld':'@min_frame@8','??$FindMost':None},
'''static char g_log[32]; static int g_l, g_bad; static void Log(char c) { if (g_l < 31) g_log[g_l++] = c; g_log[g_l] = 0; }
static void* g_self[4]; static void* g_world[0x40]; static int g_manager[4]; class CMessageEvent; static const CMessageEvent* g_found;
extern "C" long __fastcall min_frame(void* t, void*) { Log('m'); if (t != g_self) ++g_bad; return 11; }
extern "C" long __fastcall max_frame(void* t, void*) { Log('M'); if (t != g_self) ++g_bad; return 22; }
extern "C" void __fastcall remove_message(void* t, void*, const CMessageEvent* e) { Log('r'); if (t != g_manager || e != g_found) ++g_bad; }
class CMessageEventFilter_IsOfType { public: long type; };
class CMessageEventManager { public: template<class F> const CMessageEvent* FindMostRecentMessage(const F& filter) const; };
template<> const CMessageEvent* CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>(const CMessageEventFilter_IsOfType& filter) const { Log('f'); if ((const void*)this != g_manager || filter.type != 72) ++g_bad; return g_found; }
extern "C" unsigned char __fastcall row(void* t, void*);
''','''    for (int found = 0; found < 2; ++found) {
        ++g_case; memset(g_world, 0x33, sizeof g_world); g_self[0] = g_self[2] = g_self[3] = (void*)0x44444444; g_self[1] = g_world; g_world[0x60 / 4] = g_manager; g_l = g_bad = 0; g_found = found ? (const CMessageEvent*)0x1234 : 0;
        CHECK(row(g_self, 0) == found); CHECK(strcmp(g_log, found ? "mMfr" : "mMf") == 0 && g_bad == 0);
    }
''')
T2('00d1e310','NScript::CQ_BreakSiegeScript::CGuardHoldingBandit::Init()','@row@8',{'??1CBase':'@base_dtor@8','??0CCharString':'@string_ctor@16','??1CCharString':'@string_dtor@8'},
'''#pragma comment(linker, "/alternatename:_thing_table=??_7CScriptThing@@6B@")
extern "C" void* thing_table[];
struct Info { unsigned long count; void (__fastcall* destroy)(void*); void* data; }; struct Thing { void* table; void* data; Info* info; };
static char g_log[32]; static int g_l, g_bad; static void Log(char c) { if (g_l < 31) g_log[g_l++] = c; g_log[g_l] = 0; }
static void* g_iface[2]; static struct { void* table; void* iface; Thing me; void* parent; void* master; } g_bandit; static Info g_mine, g_theirs; static void *g_string, *g_result; static int g_a, g_b;
static void __fastcall Destroy(void* p) { Log('d'); if (p != &g_b) ++g_bad; }
void operator delete(void* p) { Log('i'); if (p != &g_theirs) ++g_bad; }
extern "C" void __fastcall base_dtor(void* t, void*) { Log('b'); if (t != g_result) ++g_bad; }
extern "C" void* __fastcall string_ctor(void* t, void*, const char* text, long length) { Log('c'); g_string = t; if (strcmp(text, "VILLAGE_KNOTHOLEGLADE") || length != -1) ++g_bad; return t; }
extern "C" void __fastcall string_dtor(void* t, void*) { Log('~'); if (t != g_string) ++g_bad; }
static void __fastcall Pushable(void* t, void*, Thing me, unsigned char on) { Log('p'); if (t != g_iface || me.table != thing_table || me.data != &g_a || me.info != g_bandit.me.info || on) ++g_bad; if (me.info) { if (me.info->count != 8) ++g_bad; --me.info->count; } }
static Thing* __fastcall GetThing(void* t, void*, Thing* result, void* name) { Log('g'); if (t != g_iface || name != g_string) ++g_bad; g_result = result; result->table = 0; result->data = &g_b; result->info = g_bandit.master ? &g_theirs : 0; return result; }
static void __fastcall Attach(void* t, void*, const Thing* me, const Thing* village) { Log('a'); if (t != g_iface || me != &g_bandit.me || village != g_result || village->data != &g_b) ++g_bad; }
extern "C" void __fastcall row(void* t, void*); static void __fastcall Other(void*) { Log('?'); }
''','''    static void* table[0xe00 / 4]; for (int i = 0; i < 0xe00 / 4; ++i) table[i] = (void*)Other; table[0xd30 / 4] = (void*)Pushable; table[0x120 / 4] = (void*)GetThing; table[0x7b0 / 4] = (void*)Attach;
    for (int mine = 0; mine < 2; ++mine) for (int theirs = 0; theirs < 3; ++theirs) {
        ++g_case; g_iface[0] = table; g_bandit.table = 0; g_bandit.iface = g_iface; g_bandit.me.table = thing_table; g_bandit.me.data = &g_a; g_bandit.me.info = mine ? &g_mine : 0; g_bandit.parent = 0; g_bandit.master = theirs ? &g_bandit : 0;
        g_mine.count = 7; g_mine.destroy = Destroy; g_mine.data = &g_a; g_theirs.count = theirs; g_theirs.destroy = Destroy; g_theirs.data = &g_b; g_l = g_bad = g_notcalled = 0;
        row(&g_bandit, 0); CHECK(strcmp(g_log, theirs == 1 ? "pcgadib~" : "pcgab~") == 0); CHECK(g_bad == 0 && g_notcalled == 0 && g_mine.count == 7);
        if (theirs == 2) CHECK(g_theirs.count == 1); CHECK(g_bandit.me.data == &g_a);
    }
''',nc=True)
T2('009f9a50','std::map<long, CCharString>::clear()','@row@8',{'?_M_erase@':'@erase@12'},
'''struct Node { unsigned char colour; unsigned char pad[3]; Node* parent; Node* left; Node* right; }; struct Map { Node* header; unsigned count; unsigned after; };
static Map g_map; static Node g_header, g_n[3]; static int g_erased, g_bad;
extern "C" void __fastcall erase(void* t, void*, Node* x) { ++g_erased; if (t != &g_map || x != &g_n[0] || g_header.parent != &g_n[0] || g_header.left != &g_n[1] || g_header.right != &g_n[2] || !g_map.count) ++g_bad; }   // the root goes in before the header is reset
extern "C" void __fastcall row(void* t, void*);
''','''    static const unsigned counts[] = { 0, 1, 2, 77, 0x80000000 };
    for (int c = 0; c < 5; ++c) {
        ++g_case; g_map.header = &g_header; g_map.count = counts[c]; g_map.after = 0x5a5a5a5a; memset(g_n, 0x33, sizeof g_n); g_header.colour = 7; g_header.parent = &g_n[0]; g_header.left = &g_n[1]; g_header.right = &g_n[2]; g_erased = g_bad = 0;
        Node kept = g_header; row(&g_map, 0); CHECK(g_map.header == &g_header && g_map.count == 0 && g_map.after == 0x5a5a5a5a && g_bad == 0 && g_header.colour == 7);
        if (!counts[c]) { CHECK(g_erased == 0 && memcmp(&kept, &g_header, sizeof kept) == 0); } else { CHECK(g_erased == 1 && g_header.parent == 0 && g_header.left == &g_header && g_header.right == &g_header); }
    }
''')
T2('0045228f','CPersistContext::Transfer<CDefString>(CDefString&)',None,{'?WriteSLONG@':'@write_long@12','?TransferBinaryIn@':'@string_in@12','?CheckCRC@':'@check_crc@12'},
'''static char g_log[16]; static int g_l, g_bad; static void Log(char c) { if (g_l < 15) g_log[g_l++] = c; g_log[g_l] = 0; }
class CDefString { public: long position; long after; }; class CPersistContext { public: template<class T> void Transfer(T& value); };
static unsigned long g_context[16]; static CDefString g_value; static int g_load, g_save;
extern "C" void __fastcall check_crc(void* t, void*, const char* name) { Log('c'); if (t != g_context || *name) ++g_bad; }
extern "C" void __fastcall string_in(void* t, void*, void* stream) { Log('i'); if (t != &g_value || stream != &g_load) ++g_bad; g_value.position = 4321; }
extern "C" void __fastcall write_long(void* t, void*, long v) { Log('o'); if (t != &g_save || v != 1234) ++g_bad; }
''','''    for (int mode = 0; mode < 6; ++mode) {
        ++g_case; for (int i = 0; i < 16; ++i) g_context[i] = 0x33330000 + i; g_context[0x18 / 4] = mode; g_context[0x24 / 4] = (unsigned long)&g_load; g_context[0x28 / 4] = (unsigned long)&g_save; g_value.position = 1234; g_value.after = 99; g_l = g_bad = 0;
        ((CPersistContext*)g_context)->Transfer(g_value);
        CHECK(strcmp(g_log, mode == 2 ? "ci" : mode == 3 ? "co" : "c") == 0 && g_bad == 0 && g_value.position == (mode == 2 ? 4321 : 1234) && g_value.after == 99);
    }
''')
