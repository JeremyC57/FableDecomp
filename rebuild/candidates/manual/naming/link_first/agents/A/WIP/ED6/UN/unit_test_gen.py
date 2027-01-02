"""unit_test_gen.py OUT ROW... : writes a behaviour test that runs the row's own object (OUT/on/<row>.obj), for the script functions of a unit:
entity Alloc, deleting destructor of a script or an entity, GetParentScript, an empty Init / OnPredicateFail / OnPersist, script constructor.
Foreign functions are bound to recorders or to one that ends the test. The sizes come from the PDB layout, not from the object.
A row of another kind is refused (printed, nothing written); a row of the right kind with another body fails its test, which the caller sees."""
import sys,os,re,glob,time
W=os.environ['W']; sys.path.insert(0,'w/UN'); from syms_ import table
def one(d,a,e): return glob.glob(f'{W}/rebuild/{d}/{a[:2]}/{a[2:4]}/*_{a}{e}.cpp')[0]
LAY={}; MEM={}      # MEM: the members of an entity class behind PMasterData that have a constructor and a destructor: (offset, class)
for l in open(W+'/ghidra_out/struct_layouts_egor.tsv',encoding='latin1'):
    f=l.rstrip('\n').split('\t')
    if f[0]=='@STRUCT': LAY.setdefault(f[1],set()).add(int(f[2]))
    elif len(f)>4 and f[4]!='_padding_' and int(f[2])>=0x1C and f[3] in('CTimer','CScriptThing'): MEM.setdefault((f[0],int(f[1])),[]).append((int(f[2]),f[3]))
HEAD='''// Behaviour test for 0x%s %s. It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
'''
NOT='''// Every other function the object names must not be called.
extern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }
'''
K={}
K['sdtor']='''static char gLog[16]; static int gN; static void* gDtorThis; static void* gFreed;
extern "C" void __fastcall base_dtor(void* self) { if (gN < 15) gLog[gN++] = 'd'; gDtorThis = self; }
void operator delete(void* p) { if (gN < 15) gLog[gN++] = 'f'; gFreed = p; }
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
int main()
{
    // bit 0 alone decides about the free; the base destructor runs first, once, on the same object
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    int ok = 1;
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[@SIZE@ + 16], was[@SIZE@ + 16];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gLog, 0, sizeof gLog); gN = 0; gDtorThis = gFreed = 0;
        void* r = target(obj, 0x1234, kFlags[i]);
        ok &= r == obj && gDtorThis == obj && std::memcmp(obj, was, sizeof obj) == 0;
        ok &= kFlags[i] & 1 ? std::strcmp(gLog, "df") == 0 && gFreed == obj : std::strcmp(gLog, "d") == 0 && gFreed == 0;
    }
@END@'''
K['sdtor1']=K['sdtor'].replace('static void* gFreed;\n','static void* gFreed; static void* gMemberThis;\nextern "C" void __fastcall member_dtor(void* self) { if (gN < 15) gLog[gN++] = \'m\'; gMemberThis = self; }\n',1).replace('the base destructor runs first, once, on the same object','the @MC@ at +@MO@ goes first, then the base, each once').replace('gDtorThis = gFreed = 0;','gDtorThis = gFreed = gMemberThis = 0;').replace('gDtorThis == obj &&','gDtorThis == obj && gMemberThis == obj + @MO@ &&').replace('"df"','"mdf"').replace('"d"','"md"')
K['Alloc']='''static char gLog[16]; static int gN; static unsigned int gSize[4]; static int gNews, gNull;
static unsigned int gMem[4][32]; static void* gCopyThis; static const void* gCopyFrom; static void* gVptrAtCopy; static void* gGameAtCopy;
void* operator new(unsigned int size)
{
    if (gN < 15) gLog[gN++] = 'n';
    int i = gNews++; if (i > 3) std::exit(8);
    gSize[i] = size; std::memset(gMem[i], 0xCD, sizeof gMem[i]);
    return i == gNull ? 0 : gMem[i];
}
void operator delete(void*) { if (gN < 15) gLog[gN++] = 'f'; }
extern "C" void* __fastcall copy_thing(void* self, int, const void* from)
{
    if (gN < 15) gLog[gN++] = 'c';
    gCopyThis = self; gCopyFrom = from; gVptrAtCopy = (void*)gMem[0][0]; gGameAtCopy = (void*)gMem[0][1];
    std::memset(self, 0x77, 12);                                    // CScriptThing is 12 bytes
    return self;
}
extern "C" void* own_table[]; extern "C" void* base_table[];        // the class tables in the row's object
extern "C" void** __fastcall target(void** result, void* parent, void* data, const void* me);
extern "C" void __fastcall delete_data(void* p);
static int gDeletes; static void* gDeleteThis; static unsigned int gDeleteFlags;
static void* __fastcall fake_dtor(void* self, int, unsigned int flags) { ++gDeletes; gDeleteThis = self; gDeleteFlags = flags; return self; }
static int run(int null_at)
{
    static unsigned int parent[0x48 / 4], data[2], me[3]; void* out[4]; int ok = 1;
    for (int i = 0; i < 0x48 / 4; ++i) parent[i] = 0xA0000000u + i;
    out[0] = out[1] = (void*)0x11111111; out[2] = out[3] = (void*)0x22222222;
    std::memset(gLog, 0, sizeof gLog); gN = gNews = 0; gNull = null_at; gCopyThis = 0; gCopyFrom = 0;
    ok &= target(out, parent, data, me) == out && out[2] == (void*)0x22222222 && out[3] == (void*)0x22222222 && gSize[0] == @SIZE@;
    if (null_at == 0) return ok && std::strcmp(gLog, "n") == 0 && out[0] == 0 && out[1] == 0;   // no object: both halves are zero
    const unsigned int* o = gMem[0]; const unsigned int* c = gMem[1];
    ok &= std::strcmp(gLog, "ncn") == 0 && gSize[1] == 12 && out[0] == (void*)o;
    ok &= gCopyThis == (void*)(o + 2) && gCopyFrom == me && gVptrAtCopy == base_table && gGameAtCopy == (void*)0xA0000010u;
    ok &= o[0] == (unsigned int)own_table && o[1] == 0xA0000010u && o[2] == 0x77777777u && o[3] == 0x77777777u && o[4] == 0x77777777u;
    ok &= o[5] == (unsigned int)parent && o[6] == (unsigned int)data;
    for (int k = 7; k < 32; ++k) ok &= o[k] == 0xCDCDCDCDu;         // the constructor leaves every other member alone
    if (null_at == 1) return ok && out[1] == 0;                     // no count block: the object is handed over without one
    ok &= out[1] == (void*)c && c[0] == 1 && c[1] == (unsigned int)delete_data && c[2] == (unsigned int)o && c[3] == 0xCDCDCDCDu;
    void* table[1] = { (void*)fake_dtor }; void* thing[1] = { table };
    gDeletes = 0; ((void (__fastcall*)(void*))c[1])(0); ok &= gDeletes == 0;
    ((void (__fastcall*)(void*))c[1])(thing); return ok && gDeletes == 1 && gDeleteThis == thing && gDeleteFlags == 1;
}
int main()
{
    int ok = own_table != base_table;
    ok &= run(-1); ok &= run(1); ok &= run(0);
@END@'''
K['Alloc1']=K['Alloc'].replace('extern "C" void* own_table[];','static void* gMemberThis; static void* gParentAtMember;\nextern "C" void* __fastcall make_member(void* self)                       // the @MC@ at +@MO@\n{\n    if (gN < 15) gLog[gN++] = \'m\';\n    gMemberThis = self; gParentAtMember = (void*)gMem[0][5]; std::memset(self, 0x66, @MS@); return self;\n}\nextern "C" void* own_table[];',1).replace('"ncn"','"ncmn"').replace('gCopyFrom = 0;','gCopyFrom = 0; gMemberThis = 0;').replace('    for (int k = 7; k < 32; ++k) ok &= o[k] == 0xCDCDCDCDu; ','    ok &= gMemberThis == (void*)(o + @MO@ / 4) && gParentAtMember == parent;\n    for (int k = 7; k < 32; ++k) ok &= o[k] == (k >= @MO@ / 4 && k < (@MO@ + @MS@) / 4 ? 0x66666666u : 0xCDCDCDCDu); ')
K['GetParentScript']='''extern "C" void* __fastcall target(const void* self);
int main()
{
    int ok = 1; unsigned int obj[@WORDS@], was[@WORDS@];
    for (int i = 0; i < @WORDS@; ++i) was[i] = obj[i] = 0xB0000000u + i;
    ok &= target(obj) == (void*)0xB0000005u;                        // ParentClass at +0x14
    obj[5] = was[5] = 0; ok &= target(obj) == 0 && std::memcmp(obj, was, sizeof obj) == 0;
@END@'''
K['empty']='''extern "C" void __fastcall target(void* self@ARGD@);
int main()
{
    int ok = 1; unsigned int obj[@WORDS@], was[@WORDS@];
    for (int i = 0; i < @WORDS@; ++i) was[i] = obj[i] = 0xB0000000u + i;
@ARGV@    target(obj@ARGC@); ok &= std::memcmp(obj, was, sizeof obj) == 0@ARGT@;      // the function is empty: nothing is called, nothing changes
@END@'''
K['ctor']='''static int gBase; static void* gBaseThis;
extern "C" void* __fastcall base_ctor(void* self) { ++gBase; gBaseThis = self; std::memset(self, 0x33, 0x48); return self; }   // writes over what came too early
extern "C" void* own_table[];                                       // the class table in the row's object
extern "C" void* __fastcall target(void* self, int, void* data, void* game);
int main()
{
    int ok = 1, data = 0, game = 0; unsigned int obj[0x48 / 4 + 4];
    std::memset(obj, 0x5A, sizeof obj);
    ok &= target(obj, 0x1234, &data, &game) == obj && gBase == 1 && gBaseThis == obj && obj[0] == (unsigned int)own_table;
    for (int i = 1; i < 0x40 / 4; ++i) ok &= obj[i] == 0x33333333u;
    ok &= obj[0x40 / 4] == (unsigned int)&game && obj[0x44 / 4] == (unsigned int)&data;
    for (int k = 0x48 / 4; k < 0x48 / 4 + 4; ++k) ok &= obj[k] == 0x5A5A5A5Au;
@END@'''
class OWN_(dict):                                                          # CPersistContext::Transfer<T>, never called by these functions: the linker takes no other name for a template function
    T={'_N':'bool','J':'long','K':'unsigned long','H':'int','I':'unsigned int','M':'float'}; R=re.compile(r'\?\?\$Transfer@(_N|[JKHIM])@CPersistContext@@QAEXPBDAA(_N|[JKHIM])AB(_N|[JKHIM])@Z$')
    def __contains__(s,n): m=s.R.match(n); return bool(m) and m[1]==m[2] and (m[3]==m[1] or m[3]=='1')
    def text(s,names): return '' if not names else 'class CPersistContext { public: template <class T> void Transfer(const char* name, T& value, const T& standard); };\n'+''.join('template <> void CPersistContext::Transfer<%s>(const char*, %s&, const %s&) { not_called(); }\n'%((s.T[s.R.match(n)[1]],)*3) for n in names)
OWN=OWN_()
DEL='void operator delete(void*) { not_called(); }\n'; NEW='void* operator new(unsigned int) { not_called(); return 0; }\n'
NAME={'??_G':'sdtor','??0':'ctor','?Alloc':'Alloc','?GetParentScript':'GetParentScript','?Init':'empty','?OnPredicateFail':'empty','?OnPersist':'empty'}
def make(a,obj):
    src=open(one('src/compiled',a,''),encoding='latin1').read(); leaf=re.search(r'^// Leaf: (\S+)',src,re.M)[1]; D,U=table(obj); U={n:t for n,t in U if n not in D}
    title=re.sub(r'^// (.*?)( -- .*)?$',r'\1',src.split('\n')[0]); m=re.match(r'\?\?_G|\?\?0|\?\w+',leaf); cls=re.sub(r'^(\?\?_G|\?\?0|\?\w+@)','',leaf).split('@')[0]; k=NAME.get(m[0])
    if leaf not in D: return None,'the object does not define the row function'
    if not k: return None,'no form for '+m[0]
    entity='??1CEntityScriptBase@@UAE@XZ' in U or k in('Alloc','GetParentScript','empty'); size=sorted(LAY.get(cls,()))
    if len(size)>1:                                                        # several classes of this name: the one the source cites from the PDB, else the largest (not for Alloc, which has to know it)
        c=re.search(r'%s \((\d+) bytes'%cls,src); size=[int(c[1])] if c and int(c[1]) in size else size[-1:] if k!='Alloc' else size
    if entity and len(size)!=1: return None,'size of %s in the PDB: %s'%(cls,size or 'none')
    size=size[0] if entity else 0x48; arg=m[0]=='?OnPersist'
    mem=MEM.get((cls,size),[]) if entity else []; base=k                    # one such member: its own form; the offset is the PDB's
    if k in('sdtor','Alloc') and len(mem)==1: k+='1'
    k,form=base,k
    bind=[({'sdtor':'@target@12','ctor':'@target@16','Alloc':'@target@16'}.get(k,'@target@12' if arg else '@target@4'),leaf)]; known=set()
    def r(name,alias): known.add(name); bind.append((name,alias))          # an unresolved name of the object -> a function of the test
    def b(alias,name): known.add(name); bind.append((alias,name))          # a name of the test -> something in the object
    if form=='sdtor1': r({'CTimer':'??1CTimer@@QAE@XZ','CScriptThing':'??1CScriptThing@@UAE@XZ'}[mem[0][1]],'@member_dtor@4')
    if form=='Alloc1': r('??0%s@@QAE@XZ'%mem[0][1],'@make_member@4')
    if k=='sdtor': r('??1CEntityScriptBase@@UAE@XZ' if entity else '??1CScriptBase@@UAE@XZ','@base_dtor@4')
    if k=='ctor': r('??0CScriptBase@@QAE@XZ','@base_ctor@4'); b('_own_table','??_7'+leaf[3:].split('@@QAE')[0]+'@@6B@')
    if k=='Alloc': r('??0CScriptThing@@QAE@ABV0@@Z','@copy_thing@12'); b('_own_table','??_7'+leaf[len('?Alloc@'):].split('@@SI')[0]+'@@6B@'); b('_base_table','??_7CEntityScriptBase@@6B@'); b('@delete_data@4','?DeleteData@?$CCountedPointer@VCEntityScriptBase@@@@SIXPAX@Z')
    for al,n in bind:
        if al[0] in '_@' and n[0]=='?' and n not in D: return None,'the object has no '+n
    own=[n for n in U if n in OWN]; rest=sorted(n for n in U if n not in known and n not in OWN and n not in('??2@YAPAXI@Z','??3@YAXPAX@Z','__fltused','__purecall')); data=[n for n in rest if U[n]!=32]
    o=[HEAD%(a.upper(),title)]; P=lambda x,y:'#pragma comment(linker, "/alternatename:%s=%s")\n'%(x,y); o+=[P(x,y) for x,y in bind]
    if rest or own or k!='Alloc': o.append(NOT)
    o+=[P(n,'_not_called') for n in rest if n not in data]
    if data: o.append('extern "C" unsigned int no_data[4] = { 0 };\n'); o+=[P(n,'_no_data') for n in data]
    o.append(OWN.text(own))
    if '??2@YAPAXI@Z' in U and k!='Alloc': o.append(NEW)
    if '??3@YAXPAX@Z' in U and k not in('Alloc','sdtor'): o.append(DEL)
    old=open(one('tests',a,'_test'),encoding='latin1').read(); ps=re.findall(r'(?:printf|puts)\s*\([^;]*?"([^"]*PASS[^"]*)"',old)
    if not ps: return None,'no pass line in the old test'
    p=ps[-1].replace('\\n',''); t=K[form]
    if form!=k: t=t.replace('@MC@',mem[0][1]).replace('@MO@',str(mem[0][0])).replace('@MS@',{'CTimer':'4','CScriptThing':'12'}[mem[0][1]])
    for x,y in {'@ARGD@':', int, void* context' if arg else '','@ARGV@':'    unsigned int context[4] = { 1, 2, 3, 4 }, same[4] = { 1, 2, 3, 4 };\n' if arg else '','@ARGC@':', 0x1234, context' if arg else '','@ARGT@':' && std::memcmp(context, same, sizeof same) == 0' if arg else '','@SIZE@':str(size),'@WORDS@':str(size//4),'@END@':'    std::printf(ok ? "%s\\n" : "%s_TEST FAIL\\n");\n    return ok ? 0 : 1;\n}\n'%(p,a)}.items(): t=t.replace(x,y)
    o.append(t); return ''.join(o),form
if __name__=='__main__':
    out=sys.argv[1]; t0=time.time(); n=0
    for a in sys.argv[2:]:
        t,k=make(a,f'{out}/on/{a}.obj')
        if t is None: print(a,'REFUSED',k); continue
        q=out+'/'+one('tests',a,'_test')[len(W)+1:]; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',newline='\n').write(t); n+=1; print(a,k,len(t.split('\n')),'lines')
    print('written %d of %d, %.1f s'%(n,len(sys.argv)-2,time.time()-t0))
