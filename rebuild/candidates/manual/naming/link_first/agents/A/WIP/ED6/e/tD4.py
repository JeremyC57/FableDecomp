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
for _a,_t,_k,_w,_n in (('00431020','unsigned long','K','?WriteSLONG@','4321UL'),('00431102','long','J','?WriteSLONG@','4321'),('0043314a','bool','_N','?WriteEBOOL@','true')):
    _s=_t=='bool'
    T2(_a,'CPersistContext::Transfer<%s>(%s&)'%(_t,_t),None,{_w:'@write_value@12','?TransferBinaryIn@':'@value_in@16','?CheckCRC@':'@check_crc@12'},
'''static char g_log[16]; static int g_l, g_bad; static void Log(char c) { if (g_l < 15) g_log[g_l++] = c; g_log[g_l] = 0; }
typedef TYPE Value; class CPersistContext { public: template<class T> void Transfer(T& value); };
static unsigned long g_context[16]; static struct { Value before, value, after; } g_v; static int g_load, g_save; static Value g_out;
extern "C" void __fastcall check_crc(void* t, void*, const char* name) { Log('c'); if (t != g_context || *name) ++g_bad; }
extern "C" void __fastcall value_in(const Value* traits, void*, void* stream, Value* v) { Log('i'); if (stream != &g_load || v != &g_v.value || *traits != 0) ++g_bad; *v = NEW; }   // the default value in the traits object is zero
extern "C" void __fastcall write_value(void* t, void*, int v) { Log('o'); if (t != &g_save) ++g_bad; g_out = SAVED; }
'''.replace('TYPE',_t).replace('NEW',_n).replace('SAVED','(v & 0xff) == 1' if _s else '(Value)v'),'''    static const Value values[] = { VALUES };
    for (int k = 0; k < (int)(sizeof values / sizeof values[0]); ++k) for (int mode = 0; mode < 6; ++mode) {
        ++g_case; for (int i = 0; i < 16; ++i) g_context[i] = 0x33330000 + i; g_context[0x18 / 4] = mode; g_context[0x24 / 4] = (unsigned long)&g_load; g_context[0x28 / 4] = (unsigned long)&g_save; g_v.before = g_v.after = (Value)1; g_v.value = values[k]; g_l = g_bad = 0; g_out = (Value)!values[k];
        ((CPersistContext*)g_context)->Transfer(g_v.value);
        CHECK(strcmp(g_log, mode == 2 ? "ci" : mode == 3 ? "co" : "c") == 0 && g_bad == 0 && g_v.value == (mode == 2 ? (Value)NEW : values[k]) && g_out == (mode == 3 ? values[k] : (Value)!values[k]) && g_v.before == (Value)1 && g_v.after == (Value)1);
    }
'''.replace('NEW',_n).replace('VALUES','false, true' if _s else '0, 1, 1234, (Value)0x80000001'))
