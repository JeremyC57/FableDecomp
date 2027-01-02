"""mkt.py : tests of the rows that become thin rows of C_CLEAN_1; each runs the object of the row's owner. The names that only other functions of that file call are bound to one trap."""
import os,re,subprocess,sys; K=os.environ['L']+'/kit_CLEAN/'; W=os.environ['W']+'/'
G={'00b2f6e0':('00b2cb40','CEngineSurfaceCompositionManager'),'00412b00':('0040cec0','CUserProfileManager'),'009e16e0':('009d9a30','CRenderManager2D'),'004942a2':('0049166e','CSubtitleRenderer'),'00a555c0':('00a4ee10','C3DAnimation2'),'00732690':('00731d40','CTCSpotLight')}
CRT={'_malloc','_free','_memcpy','_memset','_atexit','__purecall','??2@YAPAXI@Z','??3@YAXPAX@Z','__chkstk','__ftol2','___CxxFrameHandler','__except_list','__fltused','___security_cookie','@__security_check_cookie@4','_sprintf','_sin','_cos','_sqrt','_strlen','_strcmp','_memmove','__except_handler3','_floor','_CxxThrowException','__CxxThrowException@8','??_M@YGXPAXIHP6EX0@Z@Z','??_L@YGXPAXIHP6EX0@Z1@Z','??_7type_info@@6B@','_rand','_wcslen'}
def undef(h): return sorted({l.split()[-1] for l in subprocess.check_output(['objdump','-t',K+'o/%s.obj'%h],text=True).split('\n') if '(sec  0)' in l and '(scl   2)' in l})
def weak(h): return {l.split()[-1] for l in subprocess.check_output(['objdump','-t',K+'o/%s.obj'%h],text=True).split('\n') if '(scl 105)' in l}
def outside(h,own):   # link.exe does not take a name with "$$CB" as the first one of /alternatename: GetSubDef<T> gets a body instead
    s=''
    for n in undef(h):
        m=re.match(r'\?\?\$GetSubDef@V(\w+)@@@CDefClassBase@@QBE_NPAV\?\$CDefPointer@\$\$CBV',n)
        if m: s+='class %s; template <class T> class CDefPointer;\nclass CDefClassBase { public: template <class T> bool GetSubDef(CDefPointer<T const>*) const; };\ntemplate <> bool CDefClassBase::GetSubDef(CDefPointer<%s const>*) const { Outside(); return false; }\n'%(m[1],m[1]); own=set(own)|{n}
    return s+''.join('#pragma comment(linker, "/alternatename:%s=_Outside")\n'%n for n in undef(h) if n not in CRT and n not in own)
CAT=subprocess.check_output(['git','-C',W,'show','HEAD:rebuild/build_candidates.ps1'],text=True)
def info(a): i=CAT.index("Address = '%s'"%a); e=CAT[i:CAT.index('\n    }',i)]; return re.search(r"TestSource = '([^']*)'",e)[1],re.search(r"PassPattern = '([^']*)'",e)[1]
def put(a,t): T,P=info(a); o=K+'st/rebuild/tests/'+T; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(t.replace('@PASS@',P)); return o,P

TRAP="""// The other names belong to functions of that file which this test does not call.
extern "C" void __cdecl Outside() { printf("a function outside the test was called\\n"); exit(1); }
"""
def gtest(a):
    h,c=G[a]; d='??1%s@@UAE@XZ'%c; assert d in undef(h)
    return """// Behaviour test of 0x%s, the scalar deleting destructor of %s, run on the object of 0x%s, which writes it together with the class table.
// The destructor and operator delete are stand-ins. The function calls the destructor once with its object, then frees the object only if bit 0 of the flag is set, and returns the object.
#include <stdio.h>
#include <stdlib.h>
static int g_step, g_ended, g_freed; static void* g_endedWhat; static void* g_freedWhat;
void __cdecl operator delete(void* p) { g_freed = ++g_step; g_freedWhat = p; }
extern "C" void __fastcall EndObject(void* self) { g_ended = ++g_step; g_endedWhat = self; }
extern "C" void* __fastcall Subject(void* self, unsigned long, unsigned int flags);
int main()
{
    static const unsigned int flags[] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff, 0x100, 0x101 }; static char object[64]; int fails = 0;
    for (int i = 0; i < 8; ++i) {
        for (int k = 0; k < 64; ++k) object[k] = (char)(k + 1);
        g_step = g_ended = g_freed = 0; g_endedWhat = g_freedWhat = 0; void* self = object + 16;
        if (Subject(self, 0, flags[i]) != self) { ++fails; printf("flags %%x: another result\\n", flags[i]); }
        if (g_ended != 1 || g_endedWhat != self) { ++fails; printf("flags %%x: the destructor is not the first call, or has another object\\n", flags[i]); }
        if (flags[i] & 1 ? g_freed != 2 || g_freedWhat != self || g_step != 2 : g_step != 1) { ++fails; printf("flags %%x: freed %%d, %%d calls\\n", flags[i], g_freed, g_step); }
        for (int k = 0; k < 64; ++k) if (object[k] != (char)(k + 1)) { ++fails; printf("flags %%x: byte %%d is written\\n", flags[i], k); break; }
    }
    printf(fails ? "FAIL\\n" : "@PASS@\\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@12=??_G%s@@UAEPAXI@Z")
#pragma comment(linker, "/alternatename:%s=@EndObject@4")
"""%(a.upper(),c,h.upper(),c,d)+TRAP+outside(h,{d})
def dtest(a,h,c,what,own,size,smart):
    d='??1%s@@UAE@XZ'%c; U=undef(h); assert d not in U
    return """// Behaviour test of 0x%s, the destructor that VC7.1 makes for %s, run on the object of 0x%s, which writes it together with the class table.
// %s
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long D;
static char g_log[200]; static D* g_self;
static void Put(const char* what, void* at) { sprintf(g_log + strlen(g_log), "%%s+%%x ", what, (unsigned)((char*)at - (char*)g_self)); }
extern "C" void __fastcall EndBase(void* self) { Put("base", self); }
"""%(a.upper(),c,h.upper(),what)+("""extern "C" void __fastcall EndPointer(void* self) { Put("pointer", self); }
""" if smart else '')+"""extern "C" void __fastcall DeleteDef(void* def) { sprintf(g_log + strlen(g_log), "%%s ", ((D*)def)[1] == 0 && g_self[3] == (D)def ? "definition" : "WRONG"); }
extern "C" void __fastcall Trap(void*) { strcat(g_log, "TRAP "); }
extern "C" void __fastcall Subject(void* self);
int main()
{
    static void* const table[3] = { (void*)Trap, (void*)DeleteDef, (void*)Trap }; int fails = 0;
    for (D count = 0; count < 4; ++count) {   // 0: no definition; else the references to it, this object's one included
        D object[%d], def[3] = { (D)table, count, 0x77 }; for (int k = 0; k < %d; ++k) object[k] = 0x1000 + k;
        object[3] = count ? (D)def : 0; g_self = object; g_log[0] = 0; Subject(object);
        const char* want = count == 1 ? "%sdefinition base+0 " : "%sbase+0 ";
        if (strcmp(g_log, want)) { ++fails; printf("count %%lu: %%s, not %%s\\n", count, g_log, want); }
        if (count && def[1] != count - 1 || def[2] != 0x77) { ++fails; printf("count %%lu: the definition has %%lu\\n", count, def[1]); }
        for (int k = 0; k < %d; ++k) if (object[k] != (k == 3 ? 0 : 0x1000 + k)) { ++fails; printf("count %%lu: word %%d is %%lx\\n", count, k, object[k]); }
    }
    printf(fails ? "FAIL\\n" : "@PASS@\\n"); return fails != 0;
}
#pragma comment(linker, "/alternatename:@Subject@4=%s")
#pragma comment(linker, "/alternatename:??1CTCBase@@UAE@XZ=@EndBase@4")
"""%(size,size,smart,smart,size,d)+('#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@EndPointer@4")\n' if smart else '')+TRAP+outside(h,own)
T='??1CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ'; TC='??0CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ'; BL='?Blend@CBlendedEnvironmentTheme@NEnvironmentInternal@@QBEXAAV12@ABV12@M@Z'; UP='?Update@CEnvironment@@QAEXM@Z'
CC='??0CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ'; CD='??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ'
def etest():
    h='006b42f0'; U=undef(h); FI=[n for n in U if n.startswith('?_M_fill_insert@')][0]
    return """// Behaviour test of 0x01229390, the exit function of the static `interpolated_theme` in CEnvironment::RenderUpdate, run on the object of 0x006B42F0.
// RenderUpdate itself registers the function: the test runs it up to the first Blend, where it leaves, and then calls what was registered.
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
typedef unsigned long D;
static jmp_buf g_leave; static int g_made, g_ended, g_registered, g_blends; static void* g_madeWhat; static void* g_endedWhat; static void (__cdecl* g_exit)();
extern "C" void* __fastcall MakeTheme(void* self) { ++g_made; g_madeWhat = self; return self; }
extern "C" void __fastcall EndTheme(void* self) { ++g_ended; g_endedWhat = self; }
extern "C" int __cdecl atexit(void (__cdecl* f)()) { if (g_made == 1 && !g_blends) { ++g_registered; g_exit = f; } return 0; }
extern "C" void __fastcall Blend(void*, D, void* result, void*, float) { ++g_blends; if (result != g_madeWhat) g_blends = 100; longjmp(g_leave, 1); }
extern "C" void __fastcall Update(void*, D, float) { }
extern "C" void* __fastcall MakeChannel(void* self) { return self; }
extern "C" void __fastcall EndChannel(void*) { }
extern "C" void __fastcall Insert(void*, D, void*, D, void*) { }
extern "C" void __fastcall RenderUpdate(void* self, D, float fraction);
#define CHECK(c) do { if (!(c)) { ++fails; printf("not so: %s\\n", #c); } } while (0)
int main()
{
    static D environment[0x1000]; int fails = 0;
    for (int run = 1; run <= 3; ++run) {   // the static is made and registered in the first run only
        if (!setjmp(g_leave)) { RenderUpdate(environment, 0, 0.5f); ++fails; printf("no Blend\\n"); }
        CHECK(g_made == 1 && g_registered == 1 && g_ended == 0 && g_blends == run);
    }
    if (g_exit) g_exit();
    CHECK(g_ended == 1 && g_endedWhat == g_madeWhat && g_endedWhat && g_made == 1 && g_registered == 1);
    printf(fails ? "FAIL\\n" : "@PASS@\\n"); return fails != 0;
}
"""+''.join('#pragma comment(linker, "/alternatename:%s=%s")\n'%x for x in ((T,'@EndTheme@4'),(TC,'@MakeTheme@4'),(BL,'@Blend@20'),(UP,'@Update@12'),(CC,'@MakeChannel@4'),(CD,'@EndChannel@4'),(FI,'@Insert@20'),('@RenderUpdate@12','?RenderUpdate@CEnvironment@@QAEXM@Z')))+TRAP+outside(h,{T,TC,BL,UP,CC,CD,FI})
if __name__=='__main__':
    OUT={a:gtest(a) for a in G}
    OUT['007dfaf0']=dtest('007dfaf0','007df610','CTCWallMountEffects','The pointer to the acting creature ends first, then the definition loses one reference and is deleted with the last one, then the base class ends.',{'??1CTCBase@@UAE@XZ','??1CBaseIntelligentPointer@@UAE@XZ'},9,'pointer+14 ')
    OUT['007e24d0']=dtest('007e24d0','007e2450','CTCFishingRod','The definition loses one reference and is deleted with the last one, then the base class ends.',{'??1CTCBase@@UAE@XZ'},4,'')
    OUT['01229390']=etest(); HOME=dict([(a,v[0]) for a,v in G.items()]+[('007dfaf0','007df610'),('007e24d0','007e2450'),('01229390','006b42f0')])
    for a,t in OUT.items():
        o,P=put(a,t); r=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',K+'o/%s.obj'%HOME[a],o,P,K+'w'],capture_output=True,text=True); print(a,HOME[a],(r.stdout+r.stderr)[:700])
