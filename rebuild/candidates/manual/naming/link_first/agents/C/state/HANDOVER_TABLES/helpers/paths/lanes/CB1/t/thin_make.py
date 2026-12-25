# thin_make.py : write the thin ??_G rows of A2 into W, and the operator delete declaration of the units that need it
from lib import *
import textwrap,slots
SKIP={'00bba240'}
TH={'00b4a480':('00b4a4a0','00b47b50','??_ECEngineLightingManager@@WM@AEPAXI@Z',12,'012a223c'),'00bdaec0':('00bdaf60','00bd9ed0','??_ECEngineLandscapeMemoryManager@@W3AEPAXI@Z',4,'012a7ca8')}
DELB='    static void __fastcall operator delete(void* object);   // 0x00BEB550'
TEST="""// Behaviour of %(cls)s's deleting destructor (0x%(A)s): `delete` through a pointer to the base runs the destructor once and frees the object once;
// an explicit destructor call (flags 0) runs it and frees nothing. Self-contained model: the row's object is the unit that emits the function.
#include <cstdio>
#include <cstdlib>
static int g_destroyed = 0, g_freed = 0;
static void* g_block = 0;
struct Base { virtual ~Base() { } };
struct Object : Base {
    int state;
    Object() : state(1) { }
    virtual ~Object() { ++g_destroyed; }
    static void* operator new(size_t size) { return std::malloc(size); }
    static void operator delete(void* block) { ++g_freed; g_block = block; std::free(block); }
};
int main()
{
    Object* object = new Object;
    Base* base = object;
    delete base;
    if (g_destroyed != 1 || g_freed != 1 || g_block != object) { std::printf("%(a)s FAIL delete\\n"); return 1; }
    Object* kept = new Object;
    kept->~Object();
    if (g_destroyed != 2 || g_freed != 1) { std::printf("%(a)s FAIL destructor call\\n"); return 1; }
    std::free(kept);
    std::printf("%(pat)s\\n");
    return 0;
}
"""
only=set(sys.argv[1:]); T=open(L+'/t/thin.tsv','w'); T.write('row\tparent\told\tnew\n')
rtti=lambda t: (lambda c: (lambda td: rd(td+8,160).split(b'\0')[0].decode() if td and rd(td+8,4) else None)(dw(c+12)) if c and rd(c,16) else None)(dw(t-4))
for r in csv.DictReader(open(PL+'/C4/EDITS.tsv'),delimiter='\t'):
    if r['group']!='A2_thin_dtor': continue
    a=re.search(r'_([0-9a-f]{8})\.cpp',r['file_or_row'])[1]
    if only and a not in only or a in SKIP: continue
    P=open(PL+'/C4/patches/%s.patch'%a).read(); par=re.search(r'\+#include "[^"]*_([0-9a-f]{8})\.cpp"',P)[1]
    new=r['new']; cls=undname(new).split("`scalar")[0]
    cls=re.sub(r'^.*?__thiscall ','',cls).rstrip(':').replace('class ','').replace('struct ','')
    g=pairs(a); pp=pairs(par); vt=[(s,t,[i for i in range(80) if dw(int(t,16)+4*i)==int(a,16)]) for s,t in pp[2] if s.startswith('??_7')]
    own=[(s,t,i) for s,t,i in vt if i and i[0]<20 and rtti(int(t,16)) and new[4:].split('@@')[0] in (rtti(int(t,16)) or '')]
    pd=pdb(new)+[x+' (`vector deleting destructor\')' for x in pdb(new.replace('??_G','??_E'))]
    dt=[(s,t) for s,t in g[2] if not s.startswith('??3') and t not in('00beb550','00af8650')]
    n=len(bytes.fromhex('')) 
    U=cat()[par]['Source']; leafp=pairs(par)[1]; what=undname(leafp); what=re.sub(r'^(public|private|protected): ','',what)
    kind='constructor' if leafp.startswith('??0') else 'destructor' if leafp.startswith('??1') else 'function'
    pl=slots.places(a); assert len(pl)==1 and pl[0][3]==0 and pl[0][0][4:]==new[4:].split('@@UAE')[0]+'@@',(a,pl)
    ev='slot 0 of the class table 0x%s in Fable.exe, whose type descriptor names %s'%(pl[0][2].upper(),cls)
    if pd: ev+='; the name is in '+', '.join(pd)
    calls=' and '.join('0x'+x.upper() for x in sorted({x for s,x in g[2] if not s.startswith('??_7')}))
    H=["// %s::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set"%cls,'// Leaf: '+new,'// Retail: Fable.exe (TLC, VC7.1) @ 0x%s.'%a.upper()]
    f=flags(par)
    if f: H.append('// Flags: '+f)
    def wr(s): H.extend('// '+x if i==0 else '//   '+x for i,x in enumerate(textwrap.wrap(s,140)))
    wr('Identity: '+ev+'. It calls '+calls+'.')
    wr('Was the stand-in '+undname(r['old']).replace('public: ','').replace('class ','').replace('struct ','').split('(')[0].split(' ')[-1].split('::')[-1]+'.') if 0 else None
    wr('Unit (Option S): the compiler generates this function beside the class table and it has no text of its own. The unit of the %s 0x%s emits it.'%(kind,par.upper()))
    H.append('#include "../src/compiled/%s"'%U)
    open(W+'/'+src(a),'w',newline='').write('\n'.join(H)+'\n')
    tt=head(tst(a))
    if tt.count(chr(10))<4 and 'int main' in tt:
        pat=cat()[a].get('PassPattern','PASS_'+a)
        open(W+'/'+tst(a),'w',newline='').write(TEST%dict(cls=cls,a=a,A=a.upper(),n=0,pat=pat))
    T.write('\t'.join([a,par,r['old'],new])+'\n')
    pf=PL+'/C4/patches/%s.patch'%par
    if os.path.exists(pf) and 'operator delete' in open(pf).read() and par!='00af7a90':
        p=W+'/'+src(par); t=open(p,newline='').read(); h=t
        if 'operator delete(void* object);   // 0x00BEB550' not in t:
            m=re.search(r'^(class|struct)[^\n]*\bCEngineSubPrimitiveBase\b[^\n;]*\{[^\n]*\n(public:[^\n]*\n)?',t,re.M)
            assert m,par
            t=t[:m.end()]+DELB+'\n'+t[m.end():]; open(p,'w',newline='').write(t)
    if par=='00af7a90':
        p=W+'/'+src(par); t=open(p,newline='').read()
        if '0x00AF8650' not in t:
            m=re.search(r'^class CParticle : [^\n]*\n',t,re.M); t=t[:m.end()]+'    static void __fastcall operator delete(void* object);                 // 0x00AF8650\n'+t[m.end():]; open(p,'w',newline='').write(t)

for a,(g,par,new,off,vt) in TH.items():
    cls=undname('??_G'+new[4:].split('@@W')[0]+'@@UAEPAXI@Z').split('__thiscall ')[1].split('::`')[0]
    assert dw(int(vt,16))==int(a,16)
    H=["// [thunk] %s::`vector deleting destructor' `adjustor{%d}'(unsigned int) -- entry in the table of the second base: this -= %d, jump to the deleting destructor 0x%s"%(cls,off,off,g.upper()),'// Leaf: '+new,
       '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 8 bytes: `sub ecx,%d ; jmp 0x%s`.'%(a.upper(),off,g.upper()),
       '// Identity: slot 0 of the class table 0x%s in Fable.exe, the table of the base at +%d of %s. No PDB lists thunks: this is'%(vt.upper(),off,cls),
       "//   the compiler's spelling, as in the landed 0x00B83D20 and 0x009D80A0.",
       '// Unit (Option S): the compiler generates this function beside the class tables and it has no text of its own. The unit of the destructor 0x%s emits it.'%par.upper(),
       '#include "../src/compiled/%s"'%cat()[par]['Source']]
    open(W+'/'+src(a),'w',newline='').write('\n'.join(H)+'\n'); T.write('\t'.join([a,par,pairs(a)[1],new])+'\n')
