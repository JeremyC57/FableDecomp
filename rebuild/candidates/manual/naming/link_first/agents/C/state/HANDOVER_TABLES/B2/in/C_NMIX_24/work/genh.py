"""gent.py [ROW..]: the tests of the rows whose own object has to be linked (tests/ROW.cpp). Callees are stubs that write down how they are called (gens.py)"""
import sys,re
B='SCRATCH/lanes/CD2/x24/'; sys.path.insert(0,B)
import gens
PS=open(B+'../tree/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
PRE='''#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
'''
T={}
HANDD={'00512410':[(r'\bf\((?=[xy], )','(Dirty(), f)(')],'0065f056':[(r'\(\*n\)\(p\)','(Dirty(), *n)(p)')],'0085afd0':[(r'\bf\(t\)','(Dirty(), f)(t)')],'00946c60':[(r'\bf\(c\)','(Dirty(), f)(c)')],
'0065d795':[(r'new \(m\) CIntell','new ((Dirty(), (void*)m)) CIntell')],'0065e133':[(r'new \(m\) CIntell','new ((Dirty(), (void*)m)) CIntell')],'00717f90':[(r'new \(m\) CIntell','new ((Dirty(), (void*)m)) CIntell')]}
def dirt(r,b):
    """puts Dirty() in front of every call of the row's own function"""
    if r in HANDD:
        n=0
        for p,q in HANDD[r]: b,k=re.subn(p,q,b); n+=k
        assert n,r; return b
    m=re.match(r'\?\?\$(\w+)@|\?(\w+)@',gens.NM[r]); k=m[1] or m[2]; o='';i=0;n=0
    for x in list(re.finditer(r'(?<![\w&])'+k+r'\b',b)):
        a=x.start(); e=x.end()
        if a<i: continue
        while e<len(b) and b[e]==' ': e+=1
        if b[e]=='<':
            q=0
            while True:
                q+=(b[e]=='<')-(b[e]=='>'); e+=1
                if not q: break
        if b[e]!='(': continue
        # back over A::B<..>:: in front of the name
        while b[a-2:a]=='::':
            a-=2
            if b[a-1]=='>':
                q=0
                while True:
                    a-=1; q+=(b[a]=='>')-(b[a]=='<')
                    if not q: break
            while re.match(r'\w',b[a-1]): a-=1
        if b[a-2:a]=='->' or b[a-1]=='.' and not b[a-2].isdigit():
            z=a-(2 if b[a-1]=='>' else 1); s=z
            if b[s-1]==')':
                q=0
                while True:
                    s-=1; q+=(b[s]==')')-(b[s]=='(')
                    if not q: break
            else:
                while re.match(r'\w',b[s-1]): s-=1
            if s<i: continue
            o+=b[i:s]+'(Dirty(), '+b[s:z]+')'; i=z; n+=1
        else:
            q=0;f=e
            while True:
                q+=(b[f]=='(')-(b[f]==')'); f+=1
                if not q: break
            o+=b[i:a]+'(Dirty(), '+b[a:f]+')'; i=f; n+=1
    assert n,(r,k); return o+b[i:]
def guard(b):
    """a second pair of brackets where a template list would cut the argument of CHECK"""
    o='';i=0
    while True:
        j=b.find('CHECK(',i)
        if j<0: return o+b[i:]
        k=1;e=j+6
        while k: k+=(b[e]=='(')-(b[e]==')');e+=1
        x=b[j+6:e-1];q=0;top=False
        for ch in x: q+=(ch=='(')-(ch==')'); top|=ch==',' and not q
        o+=b[i:j]+('CHECK((%s))'%x if top else 'CHECK(%s)'%x);i=e
def pat(r):
    b=PS[PS.index("Address = '%s'"%r):]; return re.sub(r'\\(.)',r'\1',re.search(r"PassPattern = '([^']*)'",b)[1])
def t(r,say,body,bodies={},data={},bases={},hand=(),own=True,more=(),pre='',post='',first=()):
    if r not in gens.NM: return
    s=gens.gen(r,bodies,data,bases,hand,own,more,'',first)
    T[r]=f'// Behaviour test of 0x{r.upper()}, run on the object of the row: {say}\n#define ROW "{r}"\n{PRE}{pre}{s}{post}int main()\n{{\n{guard(dirt(r,body)).strip(chr(10)).rstrip()}\n    if (g_bad) {{ printf("{r} FAIL\\n"); return 1; }}\n    printf("{pat(r)}\\n");\n    return 0;\n}}\n'
D={'operator delete':"{ Did('d', (long)a0); }"}
def d(**k): return dict(D,**k)
