"""gen6.py [ROW..]: behaviour tests of the constructors of C_CTCTAB_6 and of the deleting destructors beside their class tables -> d6/tests/ROW.cpp. Each test links the row's own object.
Expected values come from Fable.exe: emu.py runs the function there (members set, calls made, in their order); the owner of each table slot is read from the class table."""
import re,sys,os,struct,subprocess
sys.path.insert(0,'$S/lanes/CD2/d6'); import emu; from emu import L,OBJ,HEAP,THING,IMG
sys.path[:0]=[L+'ht/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch']; import decl_check as DC
D=L+'d6/'; W=L+'ht/rebuild/'; O=os.environ.get('OD',D+'obj/n/')+'/'
ps=open(W+'build_candidates.ps1',encoding='utf-8-sig').read()
def pat(r): b=ps[ps.index("Address = '%s'"%r):]; b=b[:b.index('    }')]; return re.search(r"PassPattern = '([^']*)'",b)[1]
slf={}
for l in open(W+'oracles/self_symbols.tsv',errors='replace'): q=l.split('\t'); slf[int(q[0],16) if re.fullmatch('[0-9a-f]{8}',q[0]) else 0]=q[1]
R=open(D+'rows6.txt').read().split()
for r in R:
    m=re.search(r'^// Leaf:\s*(\S+)',open(D+f'src/{r}.cpp').read(),re.M)
    if m and '@' in m[1]: slf[int(r,16)]=m[1]
und={}
def undn(ns):
    ns=[n for n in ns if n not in und]
    if ns:
        o=subprocess.run(['llvm-undname'],input='\n'.join(ns)+'\n',capture_output=True,text=True).stdout.split('\n')
        for i,x in enumerate(o):
            if x in ns and i+1<len(o): und[x]=o[i+1]
def clean(t): t=re.sub(r'\b(class|struct|enum|union) ','',t); t=t.replace(',',', ').replace('  ',' '); return re.sub(r'>(?=>)','> ',t)
def proto(s):
    undn([s]); t=und.get(s,''); m=re.match(r'(?:(public|protected|private): )?(static )?(virtual )?(.*?)\s*__(?:thiscall|cdecl|stdcall|fastcall) (.*)$',t)
    if not m: return None
    ret,rest=clean(m[4]).strip(),clean(m[5]); k=rest.endswith(' const'); rest=rest[:-6] if k else rest; i=len(rest)-1; d=0
    while True:
        d+=(rest[i]==')')-(rest[i]=='(')
        if d==0: break
        i-=1
    q=rest[:i]; a=rest[i+1:-1]; a='' if a=='void' else a; A=[];d=0;c=''
    for ch in a:
        if ch in '<(': d+=1
        if ch in '>)': d-=1
        if ch==',' and d==0: A.append(c.strip()); c=''
        else: c+=ch
    if c.strip(): A.append(c.strip())
    j=len(q); d=0
    for x in range(len(q)-1,0,-1):
        d+=(q[x]=='>')-(q[x]=='<')
        if d==0 and q[x-1:x+1]=='::': j=x-1; break
    return dict(acc=m[1],virt=bool(m[3]),ret=ret,cls=q[:j],name=q[j+2:],args=A,const=k)
def dflt(t):
    t=t.strip()
    if t.endswith('&'): return '*(%s*)g_blob'%t[:-1].strip()
    if t.endswith('*'): return '0'
    return {'bool':'false','float':'0.0f','long':'0','int':'0','unsigned long':'0','unsigned __int64':'0'}.get(t) or (f'*(const {t}*)g_blob' if re.match(r'C[A-Z0-9]|std::(vector|list|map)',t.split('::')[-1] if not t.startswith('std') else t) else f'({t})0')
def retn(t):
    if t=='void': return ''
    if t.endswith('&'): return ' return *(%s*)g_blob;'%t[:-1].strip()
    return ' return %s;'%dflt(t)
def objinfo(r):
    sc,sy=DC.read(O+r+'.obj'); Q=DC._key(sc); ref=[]
    for i in Q.values():
        for of,j,ty in sc[i]['rel']: ref.append(sy[j])
    return sorted({x['name'] for x in ref if x['sec']==0 and x['cls']==2})
LAB={0x686800:'base+',0x686830:'base-',0x771200:'driver+',0x75c180:'camera+',0x4d3a03:'shape+',0xa01b10:'ptr+',0xa01c10:'ptr-',0x99e4b0:'string+',0x99eae0:'string-',0x99b510:'wide-',0x5bff07:'inventory+',0x5c00a0:'inventory-',0x66e734:'screen+',
0x4e5c2f:'group+',0x4e5c71:'group-',0x4d49e3:'smashable+',0x4db004:'smashable-',0x4bd390:'register+',0x4c0000:'unregister+'}
SIZE={0x686800:12,0x771200:12,0xa01b10:8,0x99e4b0:4,0x66e734:4,0x5bff07:0x130,0x4e5c2f:0x24}   # bytes that a constructor called here owns (the stand-in fills them, not the row)
LABEXTRA={}
CORE='''CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CTCBase::CTCBase(CThing& thing) : ParentThing(&thing) { ToBeRemoved = false; IsInGlobalUpdateTCs = false; CHECK((void*)&thing == (void*)g_thing); Log("base+", this); }
CTCBase::~CTCBase() { Log("base-", this); }
'''
HEAD='''#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <new>
%s
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %%d: %%s\\n", __LINE__, #c); } } while (0)
static unsigned char g_thing[0x100], g_blob[0x400];
static char* g_obj; static char g_log[2048]; static bool g_quiet;
static void Log(const char* what, const void* where)            // what ran, and for which offset of the object
{
    if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%%s%%x ", what, offset); else sprintf(g_log + strlen(g_log), "%%slocal ", what);
}
// A stand-in of a base with bases of its own notes one line for all of them.
static void Instead(const char* what, const void* where) { g_log[0] = 0; Log(what, where); }
static char g_ran[128]; static void Ran(char who) { size_t n = strlen(g_ran); if (n < 126) g_ran[n] = who; }
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
struct Node { Node* next; Node* prev; };                        // a list's own node
struct TreeNode { bool black; TreeNode* parent; TreeNode* left; TreeNode* right; };
void operator delete(void* p) { if (p == g_obj) strcat(g_log, "delete "); free(p); }
'''
T6={}; MORE={}
if os.path.exists(D+'more.tsv'):
    for l in open(D+'more.tsv'): q=l.rstrip('\n').split('\t'); MORE.setdefault(q[0],[]).append(q[1])
for l in open(L+'tt/T6.tsv'):
    a,n,k,rs=l.rstrip('\n').split('\t')[:4]
    for r in rs.split(','): T6.setdefault(r,[]).append((int(a,16),n,int(k)))
rd32=lambda va: struct.unpack_from('<I',IMG,va-0x400000)[0]
def bases(c): return BASES.get(c,['CTCBase'])
def define(s,c,chain):          # C++ text of the stand-in of an undefined symbol
    for k,v in SPECIAL.items():
        if s.startswith(k): return v
    p=proto(s)
    if not p: return f'// ?? {s}\n'
    if p['name']==p['cls'].split('::')[-1] or p['name'].startswith('~'): return f'// ?? {und[s]}\n'
    if p['cls']==c or p['cls'] in OWN.get(c,()): w='D'
    elif p['cls'] in('CTCBase',): w='B'
    else: w='P'
    if p['virt']: return f"{p['ret']} {p['cls']}::{p['name']}({', '.join(p['args'])}){' const' if p['const'] else ''} {{ Ran('{w}');{retn(p['ret'])} }}\n"
    return f'// ?? {und[s]}\n'
def slots(r):                    # names in the class tables of the row's object, for slots whose function has no line in self_symbols.tsv
    sc,sy=DC.read(O+r+'.obj'); out={}
    for x in (sy if isinstance(sy,list) else sy.values()):
        if x and str(x['name']).startswith('??_7') and x['sec']>0: out[x['name']]={(of-x['value'])//4:sy[j]['name'] for of,j,ty in sc[x['sec']-1]['rel']}
    return out
def has(r,n): sc,sy=DC.read(O+r+'.obj'); return any(x['name'].startswith(n) and x['sec']>0 and x['cls']==2 for x in sy.values())
def table(r,c):
    TN=slots(r)
    out=[];want='';cal=[]
    for a,n,k in T6[r]:
        if not n.startswith('??_7'+c.split('::')[-1]+'@'): continue
        sec='@@6BC' in n and ('CBase@NHero' in n or 'CAGraphic' in n)
        for i in range(k):
            h=rd32(a+4*i); s=slf.get(h,''); s=s if s.startswith('?') and '@' in s and proto(s) and proto(s)['virt'] else TN.get(n,TN.get(n.replace('CTCInventoryBase@@@','CTCInventoryBase@NInventory@@@'),{})).get(i,s)
            if h==0xBFEA08 or (i==0 and not sec) or s.startswith('??_'): continue
            p=proto(s) if s.startswith('?') else None
            if not p or not p['virt']: raise SystemExit(f'{r} {c} slot {i} {h:08x} {s}')
            if p['name'].startswith('~'): continue
            w='D' if p['cls']==c or p['cls'] in OWN.get(c,()) else 'B' if p['cls']=='CTCBase' else 'P'
            args=', '.join(dflt(x) for x in p['args']); al=ALIAS.get((c,s))
            if (c,p['name']) in SKIP or p['name'] in SKIP: continue
            if p['acc']=='protected':
                cn='Call_'+re.sub(r'\W','_',p['cls']); cal.append((cn,p,args)); out.append(f"{cn}::{p['name']}_{len([x for x in cal if x[0]==cn and x[1]['name']==p['name']])}(p);")
            else: out.append(f"static_cast<{p['cls']}*>(p)->{p['name']}({args});" if p['cls']!=c else f"p->{p['name']}({args});")
            want+=w
    t='';cs={}
    for cn,p,args in cal: cs.setdefault((cn,p['cls']),[]).append((p,args))
    for (cn,b),fs in cs.items():
        t+=f'struct {cn} : public {b} {{                         // protected functions: a derived class may name them\n'; k={}
        for p,args in fs:
            k[p['name']]=k.get(p['name'],0)+1; ty=f"{p['ret']} ({b}::*f)({', '.join(p['args'])}){' const' if p['const'] else ''}"
            t+=f"    static void {p['name']}_{k[p['name']]}({b}* p) {{ {ty} = &{cn}::{p['name']}; (p->*f)({args}); }}\n"
        t+='};\n'
    ls=[];cur='   '
    for x in out:
        if len(cur)+len(x)>158: ls.append(cur); cur='   '
        cur+=' '+x
    ls.append(cur); return t+f"static void CallTable({c}* p)                                    // every function of the class table but the destructor, in the order of the slots\n{{\n"+'\n'.join(ls)+'\n}\n',want
def label(t,off):
    n=LAB.get(t) or LABEXTRA.get(t)
    if not n: raise SystemExit(f'no label for {t:08x} {slf.get(t)}')
    return f'{n}{off:x} ' if 0<=off<0x400 else f'{n}local '
def logstr(lg,own=None):
    o=''
    for x in lg:
        if x[0]=='ERR': raise SystemExit(str(x))
        if x[0]=='delete': o+='delete ' if x[1]==OBJ else ''
        elif x[0] in('malloc','free'): pass
        elif x[0] in EXTRALOG: o+=EXTRALOG[x[0]](x)
        else: o+=label(x[0],x[1]-OBJ)
    return o
def image(ob,bl,size,skip):
    chk='';i=0;rows=[]
    b=[]
    for k in range(size):
        b.append('**' if any(a<=k<e for a,e in skip) else '--' if ob[k]==0xab else '%02x'%ob[k])
    for k in range(0,size-3,4):
        v=struct.unpack_from('<I',ob,k)[0]
        if '**' in b[k:k+4]: continue
        if v in bl: b[k:k+4]=['pp']*4; rows.append((k,bl[v],'tree' if ob is None else '')) 
        elif 0x122d000<=v<0x1375000: b[k:k+4]=['tt']*4
    return b,rows
def gen(r,g=None):
    CUR[:]=[r]; s=SPEC[r]; c=s['c']; t=open(D+f'src/{r}.cpp').read(); sh=c.split('::')[-1]
    m=re.search(r'^'+sh+r'::'+sh+r'\(',t,re.M); pre=t[:m.start()]
    pre='\n'.join(l for l in pre.split('\n') if not l.startswith('//') and not re.match(r'\s*#\s*pragma optimize',l) and l.strip()); pre=re.sub(r'\bnamespace NGraphicAppearance \{\s*$','',pre)
    pre=s.get('pre',lambda x:x)(pre)
    if 'fable_string.h' not in pre: pre='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'+pre.replace('#define FABLE_RETAIL_CCHARSTRING\n','')
    elif 'FABLE_RETAIL_CCHARSTRING\n' not in pre+'\n': pre='#define FABLE_RETAIL_CCHARSTRING\n'+pre
    if re.match('CTCInventory(Cl|Ex|Map|Qu)',c): pre+='\nnamespace NInventory { class CItem { public: ~CItem() { } long words[5]; }; }          // complete, for the destructor of the base'
    U=objinfo(r); undn(U); chain=bases(c)
    body='// Stand-ins for the functions that the object calls or has in its class table. Each notes that it ran: B = CTCBase, P = another base, D = the class\'s own.\n'+CORE
    done=set()
    for x in U+MORE.get(r,[]):
        if x in done or x.startswith('??0'+sh+'@') or 'CallTable' in x or x.startswith('??1?$map@') and 'STLP_MAP_DTOR_DECL_ONLY' not in pre or x in('??3@YAXPAX@Z','??_7type_info@@6B@') or x.startswith('_') or x.startswith('??0CTCBase@@') or x.startswith('??1CTCBase@@') or re.match(r'\?\?[01]CBaseClass(NonCopyable)?@@',x): continue
        done.add(x); d=define(x,c,chain); body+=d
    body=re.sub(r'// \?\? [^\n]*\n','',body)
    lg,ob,bl,u=emu.run(int(r,16),[THING],size=0x400,ret=s.get('ret',{}),thing=s.get('thing',{}))
    lc=logstr(lg); size=s['size']
    skip=[(0,s.get('base',12))]+[(x[1]-OBJ,x[1]-OBJ+(SIZE.get(x[0]) or s.get('own',{}).get(x[0],0))) for x in lg if isinstance(x[0],int) and 0<=x[1]-OBJ<0x400 and x[1]!=OBJ]
    im,nodes=image(ob,bl,size,skip)
    # table pointers of further bases
    lines=[]; 
    for k in range(0,size,16): lines.append('    "'+''.join(im[k:k+16])+'"'+(';' if k+16>=size else '')+f'      // +0x{k:x}')
    img='// The object after the constructor, byte by byte: -- not written, tt a class table, pp a block of malloc, ** written by a base or member constructor (a stand-in here).\nstatic const char g_image[] =\n'+'\n'.join(lines)+'''
static bool ImageIs(const unsigned char* p)
{
    for (int i = 0; g_image[2 * i]; ++i) {
        char a = g_image[2 * i], b = g_image[2 * i + 1]; bool good = true;
        if (a == '-') good = p[i] == 0xAB;
        else if (a == 't' || a == 'p') good = (i & 3) != 0 || (*(const unsigned long*)(p + i) != 0 && *(const unsigned long*)(p + i) != 0xABABABAB);
        else if (a != '*') { unsigned value; char text[3] = { a, b, 0 }; sscanf(text, "%x", &value); good = p[i] == value; }
        if (!good) { printf("byte +0x%x is %02x, not %c%c\\n", i, p[i], a, b); return false; }
    }
    return true;
}
'''
    nc=''
    for k,sz,_ in nodes:
        z=[x for x in range(0)]; hp=struct.unpack_from('<I',ob,k)[0]; h=bytes(u.mem_read(hp,16)); w=struct.unpack('<4I',h)
        if w[0]==hp and w[1]==hp: nc+=f'    {{ Node* n = At<Node*>(p, 0x{k:x}); CHECK(n->next == n && n->prev == n && _msize(n) == 0x{sz:x}); }}      // an empty list: its node points to itself\n'
        elif w[1]==0 and w[2]==hp and w[3]==hp: nc+=f'    {{ TreeNode* n = At<TreeNode*>(p, 0x{k:x}); CHECK(!n->black && n->parent == 0 && n->left == n && n->right == n && _msize(n) == 0x{sz:x}); }}      // an empty map: the head node\n'
        else: raise SystemExit(f'{r} node {k:x} {w}')
    ct,want=table(r,c)
    tabs=' and '.join('0x%08X'%a for a,n,k in T6[r] if n.startswith('??_7'+sh+'@'))
    def mk(rr,ctor):
        if ctor: h=f'''// Behaviour test for 0x{rr.upper()} {c}::{sh}(CThing&). It links the row's own object, runs the constructor, calls every function of the class table and deletes the object.
// Expected values from Fable.exe: the calls that the constructor makes and the bytes that it writes; the owner of each slot of the class table {tabs}; the calls of the
// deleting destructor in slot 0. The callees are stand-ins that note who was called and for which offset of the object.
'''
        else: h=f'''// Behaviour test for 0x{rr.upper()} {c}::`scalar deleting destructor'(unsigned int). It links the row's own object, which has the class table with the function in slot 0.
// Expected values from Fable.exe: the calls that the function makes, in this order; then operator delete when bit 0 of the argument is set, and not when it is clear. The callees are stand-ins.
'''
        ga=g or s['g']; pr=s.get('dtorpre',b''); f=lambda k,i=(): emu.run(int(ga,16),[k],pre=IM0,into=i,thing=s.get('thing',{}))[0]
        IM0=bytes(0 if x==0xab else x for x in ob[:size]); IM0=IM0[:4]+struct.pack('<I',THING)+IM0[8:]; i=[x[0] for x in f(0) if isinstance(x[0],int)][:1]
        if i and i[0] not in LAB and has(r,'??1'+sh+'@'): l0,l1=logstr(f(0,i)),logstr(f(1,i))
        else:
            if i and i[0] not in LAB: LABEXTRA.setdefault(i[0],'own-')
            l0,l1=logstr(f(0)),logstr(f(1))
        new=f'new (p) {c}(thing)'
        if s.get('direct'): new=f'({c}*)p; Construct(component, thing)'
        su=s.get('setup',''); mk1=f'''    void* p = malloc(sizeof({c})); memset(p, 0xAB, sizeof({c})); g_obj = (char*)p;
    CThing& thing = *(CThing*)g_thing;
    {c}* component = {new};
'''
        fin='''    if (g_fails) { printf("log %s\\n", g_log); return 1; }
'''
        if ctor: mn=f'''int main()
{{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
{su}{mk1}    CHECK((void*)component == p && sizeof({c}) == 0x{size:x} && strcmp(g_log, "{lc}") == 0);
    CHECK(ImageIs((const unsigned char*)p));
{nc}{fin}    CallTable(component);
    CHECK(strcmp(g_ran, "{want}") == 0);
    g_log[0] = 0; g_quiet = false;
    delete component;
    CHECK(strcmp(g_log, "{l1}") == 0);
    if (g_fails) {{ printf("log %s\\ntable %s\\n", g_log, g_ran); return 1; }}
'''
        else: mn=f'''int main()
{{
    memset(g_thing, 0, sizeof g_thing); g_thing[0x18] = 7;          // CThing::UniqueID
{su}{mk1}    g_log[0] = 0; g_quiet = false;
    component->~{sh}();                                          // slot 0 with 0: the object is destroyed, its memory stays
    CHECK(strcmp(g_log, "{l0}") == 0);
{fin}    g_quiet = false; g_log[0] = 0; memset(p, 0xAB, sizeof({c})); component = {new};
    g_log[0] = 0; g_quiet = false;
    delete component;                                            // slot 0 with 1
    CHECK(strcmp(g_log, "{l1}") == 0);
{fin}'''
        return h+HEAD%pre.rstrip('\n')+s.get('data','')+body+({1:f'static void Construct({c}* p, CThing& thing) {{ p->{c}::{c}(thing); }}         // the constructor alone: the class is abstract\n',2:f'struct Maker : public {c} {{ static void Make({c}* p, CThing& thing) {{ static_cast<Maker*>(p)->{c}::{c}(thing); }} }};                      // the constructor is protected\nstatic void Construct({c}* p, CThing& thing) {{ Maker::Make(p, thing); }}\n'}.get(s.get('direct'),''))+(img+ct if ctor else '')+mn+f'''    printf("{pat(rr)}\\n");
    return 0;
}}
'''
    return mk(r,True),(mk(g,False) if g else None)
exec(open(D+'spec6.py').read())
if __name__=='__main__':
    os.makedirs(D+'tests',exist_ok=True); G={l.split('\t')[1]:l.split('\t')[0] for l in open(D+'thin.tsv')}
    for r in SPEC:
        if len(sys.argv)>1 and r not in sys.argv[1:]: continue
        g=G.get(r) or (SPEC[r].get('g') if SPEC[r].get('g') in R else None); a,b=gen(r,g); open(D+f'tests/{r}.cpp','w').write(a); print(r,len(a),0,end=' ')
        if b: open(D+f'tests/{g}.cpp','w').write(b); print(g,end='')
        print()
