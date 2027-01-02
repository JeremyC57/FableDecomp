"""gen4.py [ROWS] : object tests of C_SLOT_4 into w/SL1/s4 (objects in w/SL1/s4/on)"""
import sys,os,re,glob,struct
W0=os.environ['W']; sys.path.insert(0,'w/UN'); from syms_ import table as table0
ARG=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import rd,BY,T,Ob,ah
O='w/SL1/s4'; SPEC={}
for l in open('w/SL1/new_names4.tsv'):       # own names that this kit changes
    x,y=l.split(); BY[x].add(y)
HEAP='''// Blocks of the function under test are counted (gMalloc >= 0) and lie in gHeap; the run-time library takes its own from gOther.
static unsigned int gHeap[8][16]; static int gMalloc = -1;
extern "C" void* __cdecl malloc(unsigned int size)
{
    static double gOther[65536]; static unsigned int gUsed;
    if (gMalloc < 0) { void* p = gOther + gUsed; gUsed += (size + 7) / 8; if (gUsed > 65536) std::exit(8); return p; }
    void* p = gHeap[gMalloc++]; note('m', p, size); return p;
}
'''
GETDEF='''class CSpecialAbilitiesCreatureTintDef; template<class T> class CDefPointer;
class CDefinitionManager { public: template<class T> bool GetDef(long, CDefPointer<const T>*) const; };        // the linker does not take this name as an alias: it gets a body
template<> bool CDefinitionManager::GetDef<CSpecialAbilitiesCreatureTintDef>(long, CDefPointer<const CSpecialAbilitiesCreatureTintDef>*) const { not_called(); return false; }
'''
P=lambda x,y:'#pragma comment(linker, "/alternatename:%s=%s")\n'%(x,y)
def tpath(a): return glob.glob(O+'/rebuild/tests/*/*/*_%s_test.cpp'%a)[0]
def passline(a):
    q=glob.glob(W0+'/rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; s=open(q,encoding='latin1').read(); r=re.findall(r'(?:printf|puts)\s*\([^;]*?"([^"]*(?:PASS|_OK)[^"]*)"',s)[-1].replace('\\n',''); return a+'_TEST PASS' if r=='PASS' else r
HEAD='''// Behaviour test for 0x%s %s. It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
'''
REC='''static struct Call { char who; void* self; unsigned int a, b, c; } gCalls[40]; static int gN;
static void note(char who, void* self, unsigned int a = 0, unsigned int b = 0, unsigned int c = 0) { if (gN < 40) { Call n = { who, self, a, b, c }; gCalls[gN] = n; } ++gN; }
static int is(int i, char who, void* self, unsigned int a = 0, unsigned int b = 0, unsigned int c = 0) { return gCalls[i].who == who && gCalls[i].self == self && gCalls[i].a == a && gCalls[i].b == b && gCalls[i].c == c; }
'''
def tables(a):
    o=Ob(O+'/on/%s.obj'%a); R=[]
    for i,(n,v,sc,c) in sorted(o.sy.items()):
        if not n.startswith('??_7') or sc<=0 or c!=2 or any(n==x[0] for x in R): continue
        nm,d,rel=o.sec[sc]; H=sorted(T.get(ah(n),())); 
        if len(H)!=1: print(a,'table',n,H); continue
        R.append((n,int(H[0],16),['%08x'%struct.unpack('<I',rd(int(H[0],16)+4*k,4))[0] for k in range((len(d)-v)//4)]))
    return R
def gen(a,title,target,al,funcs,body,tn={},bodyfn='',delete=True,new=None,skip=()):
    """target (symbol, decorated) ; al {symbol: decorated C name} ; funcs C text with the recorders ; tn {class table symbol: C name}"""
    D,U0=table0(O+'/on/%s.obj'%a); U={n:t for n,t in U0 if n not in D}; out=HEAD%(a.upper(),title); known=dict(al); decl=[]; chk=[]; k=0; alias=''; slots=''
    plain=lambda c: c[1:].split('@')[0] if c[0]=='@' else c[1:]
    for n,adr,S in tables(a):
        if n in skip: continue
        t=tn.get(n) or 'table_%08x'%adr; alias+=P('_'+t,n); decl.append('extern "C" void* %s[];          // the class table 0x%08X as the row\'s object has it'%(t,adr)); one=[]
        for i,h in enumerate(S):
            if h=='00bfea08': continue                       # __purecall
            c=sorted(x for x in BY.get(h,()) if (x in D or x in U) and not x.startswith('??_E')); e='own'
            if not c: c=sorted(x for x in BY.get(h,()) if x.startswith('??_G')) or sorted(x for x in BY.get(h,()) if x[0]=='?'); e='not in the object'; print(a,t,i,h,c)
            x=c[0]
            if x in known: s=plain(known[x])
            else:
                s='slot_%s'%h; known[x]='_'+s
                if x in U and x not in al: slots+='extern "C" void %s() { not_called(); }\n'%s; 
                else: decl.append('extern "C" void %s();'%s)
                alias+=P(x,'_'+s) if x in U else P('_'+s,x)
            one.append('%s[%d] == (void*)%s'%(t,i,s))
        if one: chk.append((t,adr,one))
    out+=P(target[1],target[0])+''.join(P(x,y) for x,y in al.items() if y!='-')+alias
    std={'??2@YAPAXI@Z','??3@YAXPAX@Z','??_U@YAPAXI@Z','??_V@YAXPAX@Z','__fltused','_free','_malloc','__ftol2','_rand','__purecall','@__security_check_cookie@4','___security_cookie'}
    gd=[n for n in U if n.startswith('??$GetDef@VCSpecialAbilitiesCreatureTintDef')]; rest=sorted(n for n in U if n not in gd and n not in known and n not in std and not n.startswith('??_E')); data=[n for n in rest if U[n]!=32]
    out+='extern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }          // every other function the object names must not be called\n'+''.join(P(n,'_not_called') for n in rest if n not in data)
    if gd: out+=GETDEF
    if data: out+='extern "C" unsigned int no_data[4] = { 0 };\n'+''.join(P(n,'_no_data') for n in data)
    out+='\n'.join(decl)+'\n'+slots+REC
    if '??2@YAPAXI@Z' in U and not new: out+='void* operator new(unsigned int) { not_called(); return 0; }\n'
    if '_free' in U and 'free(void*' not in funcs: out+='extern "C" void __cdecl free(void* p) { note(\'m\', p); }            // the run-time library calls it too, outside of the counted calls\n'
    if '_malloc' in U and ' malloc(' not in funcs: out+=HEAP
    if delete: out+="void operator delete(void* p) { note('f', p); }\n"
    out+=funcs
    if chk:
        out+='// Each slot of the class tables leads to the function that Fable.exe has there.\nstatic int tables_ok()\n{\n    return '+'\n        && '.join(' && '.join(o[i:i+1][0] for i in range(len(o))) for t,adr,o in chk)+';\n}\n'
    out+=bodyfn+'int main()\n{\n    int ok = %s;\n'%('tables_ok()' if chk else '1')+body+'''    std::printf(ok ? "%s\\n" : "%s_TEST FAIL\\n");
    return ok ? 0 : 1;
}
'''%(passline(a),a)
    open(tpath(a),'w',newline='\n').write(out)
exec(open('w/SL1/spec4.py').read())
for a in (ARG or SPEC): SPEC[a]()
