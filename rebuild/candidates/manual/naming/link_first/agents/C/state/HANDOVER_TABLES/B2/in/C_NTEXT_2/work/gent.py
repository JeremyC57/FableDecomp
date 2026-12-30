"""gent.py [ROW..]: the tests of the rows whose own object has to be linked (tests/ROW.cpp). Callees are stubs that write down how they are called (gens.py)"""
import sys,re
B='SCRATCH/lanes/CD2/nt2/'; sys.path.insert(0,B)
import gens
PS=open(B+'../tree/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
PRE='''#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
// The stack below the caller is filled before each call, so that a start value that gets lost is seen.
static unsigned char g_fill = 0x5a;
static void FillStack() { unsigned char stack[0x800]; memset(stack, g_fill, sizeof stack); }
static void (*Fill)() = FillStack;
#define CHECK(c) do { Fill(); if (!(c)) { ++g_bad; printf("%s line %d: %s\\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define FILL Fill()
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
// slot 1 of a counted object: called when the last reference goes
static void __fastcall Gone(void* self, int) { Did('r', (long)self); }
static void* g_counted[2] = { 0, (void*)Gone };
'''
T={}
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
def t(r,say,body,bodies={},data={},bases={},hand=(),own=True,more=(),pre='',post='',first=(),sub=()):
    if r not in gens.NM: return
    s=gens.gen(r,bodies,data,bases,hand,own,more,'',first)
    for a,b in sub: assert a in s,(r,a); s=s.replace(a,b)
    T[r]=f'// Behaviour test of 0x{r.upper()}, run on the object of the row: {say}\n#define ROW "{r}"\n{PRE}{pre}{s}{post}int main()\n{{\n    g_read = g_did = 0;\n{guard(body).strip(chr(10)).rstrip()}\n    if (g_bad) {{ printf("{r} FAIL\\n"); return 1; }}\n    printf("{pat(r)}\\n");\n    return 0;\n}}\n'
D={'operator delete':"{ Did('d', (long)a0); }"}
def d(**k): return dict(D,**k)
exec(open(B+'gent1.py').read())
import os
for x in ('gent2.py','gent3.py','gent4.py','gent5.py','gent6.py'):
    if os.path.exists(B+x): exec(open(B+x).read())
if __name__=='__main__':
    for r in sys.argv[1:] or T: open(B+f'tests/{r}.cpp','w').write(T[r])
    print(len(T),'tests')
