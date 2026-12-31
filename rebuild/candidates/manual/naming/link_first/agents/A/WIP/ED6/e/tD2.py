"""tC3.py [STAGE] : own-object tests of the 06C rows whose text was changed by hand last: 008942c0 00d1e310 009f9a50 0045228f. Undefined names without a stub here end in NotCalled, which fails the test."""
import sys,os
ST=sys.argv[1] if len(sys.argv)>1 else 'w/06D'; src=open(os.environ['S']+'/keep/ED6/e/tA2.py').read(); exec(src[:src.index('# ---- deque storage')].replace('w/06A',ST))
_ext=ext; REST={}
def T2(a,what,own,stubs,body,main,nc=False,skip=()):
    global ext; U=_ext(a); keep=[u for u in U if any(u.startswith(k) for k in stubs) or u.startswith('??3@')]; other=[u for u in U if u not in keep and u[0]=='?' and not any(u.startswith(s) for s in skip)]
    assert nc or not other,(a,other); ext=lambda _:[u for u in keep if not u.startswith('??3@')]
    if nc: body=''.join('#pragma comment(linker, "/alternatename:%s=@NotCalled@4")\n'%u for u in sorted(other))+'static int g_notcalled; extern "C" void __fastcall NotCalled(void*) { ++g_notcalled; }\n'+body
    T(a,what,own or '@row@0',stubs,body,main); ext=_ext
    if not own:
        q=ST+'/rebuild/tests/'+ent[a]['TestSource']; x=[l for l in open(q).read().split('\n') if 'alternatename:@row@0' not in l]; open(q,'w',newline='').write('\n'.join(x))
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
