"""t12B.py : tests of part 12B. 21 of the 22 initializer rows of strings run on the row's own object (its .CRT$XCU entry runs before main); the others keep HEAD's test. Writes w/12B/rebuild/tests/.."""
import sys,os,re,glob
src=open(os.environ['S']+'/keep/ED6/e/t12A.py').read(); exec(src[:src.index("for a in ('006ddcd0'")].replace("P='w/12A'","P='w/12B'"))
T='''// Behaviour test for 0x@@A@@: links the row's object. Its initializer runs before main and must construct one @@C@@ from the text below; the destructor must run
// once, at exit, on the same object. Both members are defined here.
#include <stdio.h>
#include <process.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@@CTOR@@=@Construct@@@N@@")
#pragma comment(linker, "/alternatename:??1@@C@@@@QAE@XZ=@Destroy@4")
#pragma comment(linker, "/alternatename:_g_literal=@@LIT@@")
@@LINK@@#pragma warning(disable: 4073)
#pragma init_seg(lib)            // Last is made before the row's object and destroyed after it
static int g_bad, g_made, g_gone; static void* g_self; static void* g_dead; static const void* g_from; static @@CH@@ g_text[128]; static long g_length = -1;
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\\n", __LINE__, #x); } } while (0)
extern "C" {
extern const @@CH@@ g_literal[];   // the string literal in the row's object
@@ROW@@void* __fastcall Construct(void* self, int, const @@CH@@* text@@ARG@@) { ++g_made; g_self = self; g_from = text; for (int i = 0; i < 127 && (g_text[i] = text[i]) != 0; ++i) {} @@SET@@return self; }
void __fastcall Destroy(void* self) { ++g_gone; g_dead = self; }
}
struct Last { Last() { WANT(g_made == 0); } ~Last(); } g_last;
Last::~Last()
{
    WANT(g_gone == 1); WANT(g_dead == g_self); WANT(g_made == 1);
    printf(g_bad ? "FAIL\\n" : "@@a@@_TEST PASS\\n"); fflush(stdout);
    _exit(g_bad != 0);
}
int main()
{
    static const @@CH@@ want[] = @@TEXT@@;
    WANT(g_made == 1); WANT(g_gone == 0); WANT(g_self != 0); WANT(g_from == g_literal);@@IS@@ WANT(memcmp(g_text, want, sizeof(want)) == 0); WANT(g_length == -1);
    return 0;
}
'''
def obj(a,name):      # the defined data symbol of the row's object
    b=open(P+'/on/obj/%s.obj'%a,'rb').read(); r=set(x.decode() for x in re.findall(rb'\?'+name.encode()+rb'@[\w?@]*@3VC(?:Char|Wide)String@@[AB]',b)); assert len(r)==1,(a,r); return r.pop()
def lit(a):
    r=set(x.decode() for x in re.findall(rb'\?\?_C@_[01][^\x00]+',open(P+'/on/obj/%s.obj'%a,'rb').read())); assert len(r)==1,(a,r); return r.pop()
n=0
for f in sorted(glob.glob(P+'/rebuild/src/compiled/01/2*/*.cpp')):
    a=f[-12:-4]; t=open(f,encoding='latin1').read(); m=re.search(r'(?m)^(extern const )?(C(?:Char|Wide)String) (\w+)\((L?)("(?:[^"\\]|\\.)*")(, -1)?\); ',t)
    if not m or a=='0121ab3f': continue      # its literal L"\\n" is in the C runtime too, so a test cannot ask for the row's object by it; HEAD's test stays
    wide=m[4]=='L'; ns=re.search(r'(?m)^namespace (\w+) \{',t); assert bool(m[6])!=wide
    u=set(undefined(P+'/on/obj/%s.obj'%a)); C=m[2]; ct='??0CWideString@@QAE@PBG@Z' if wide else '??0CCharString@@QAE@PBDJ@Z'; assert u=={ct,'??1%s@@QAE@XZ'%C,'_atexit'},(a,u)
    txt=eval(m[5]); q=(ns[1]+'::' if ns else '')+m[3]
    R={'A':a.upper(),'C':C,'CTOR':ct,'N':'12' if wide else '16','CH':'unsigned short' if wide else 'char','ARG':'' if wide else ', long length','SET':'' if wide else 'g_length = length; ',
       'TEXT':m[4]+m[5] if not wide else '{ '+', '.join("'%s'"%{'\\':'\\\\','\n':'\\n'}.get(c,c) for c in txt)+', 0 }',
       "LIT":lit(a),"LINK":'' if m[1] else '#pragma comment(linker, "/alternatename:_g_row=%s")\n'%obj(a,m[3]),"ROW":'' if m[1] else "extern char g_row[4];            // the row's string object, an external name\n","IS":'' if m[1] else ' WANT(g_self == g_row);',"a":a}
    x=T
    for k in ("a","A",'CTOR','N','CH','ARG','SET','TEXT','LINK','LIT','ROW','IS','C'): x=x.replace('@@%s@@'%k,R[k])
    write(a,x); n+=1
print('own-object tests',n); assert n==21
