"""gen_g.py : object tests of C_SLOT_3 into w/SL1/s3 (objects in w/SL1/s3/on)"""
import sys,os,re,glob,struct,shutil
W=os.environ['W']; sys.path.insert(0,'w/UN'); from syms_ import table as table0
def table(p): D,U=table0(p); return D,{n:t for n,t in U if n not in D}
ARG=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import rd,BY
import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
W=os.environ['W']; O='w/SL1/s3'; os.makedirs(O+'/on',exist_ok=True); T=[l.rstrip('\n').split('\t') for l in open('w/SL1/thin.tsv')]
P=lambda x,y:'#pragma comment(linker, "/alternatename:%s=%s")\n'%(x,y)
def passline(a):
    q=glob.glob(W+'/rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; s=open(q,encoding='latin1').read(); return q[len(W)+1:],re.findall(r'(?:printf|puts)\s*\([^;]*?"([^"]*(?:PASS|_OK)[^"]*)"',s)[-1].replace('\\n','')
def put(a,t): q,_=passline(a); os.makedirs(os.path.dirname(O+'/'+q),exist_ok=True); open(O+'/'+q,'w',newline='\n').write(t); shutil.copy('w/SL1/o/%s.obj'%a,O+'/on/')
def steps(a):
    r=[]; cx=None
    for i in md.disasm(rd(int(a,16),64),int(a,16)):
        if i.mnemonic=='lea' and i.op_str.startswith('ecx, [esi'): m=re.search(r'\+ (\w+)\]',i.op_str); cx=int(m[1],0)
        elif i.mnemonic=='mov' and i.op_str in('ecx, esi','esi, ecx'): cx=0
        elif i.mnemonic=='call': r.append(('%08x'%int(i.op_str,16),cx)); cx=None
        elif i.mnemonic=='ret': break
    assert r[-1][0]=='00bfe9bc' and all(x is not None for _,x in r[:-1]),(a,r); return r[:-1]
HEAD='''// Behaviour test for 0x%s %s. It runs the row's own object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
'''
def frame(obj,known,fns):        # traps for every other external of the object
    D,U=table(obj)[:2]; rest=sorted(n for n in U if n not in known and n not in('??2@YAPAXI@Z','??3@YAXPAX@Z','__fltused')); data=[n for n in rest if U[n]!=32]; o=['// Every other function the object names must not be called.\nextern "C" void not_called() { std::printf("unexpected call\\n"); std::exit(9); }\n']
    G=[n for n in rest if n.startswith('??$GetSubDef@VCFireheartMinigameDef')]      # the linker does not take this name as an alias: it gets a body
    o+=[P(n,'_not_called') for n in rest if n not in data+G]
    if G: o.append('''class CFireheartMinigameDef; template<class T> class CDefPointer;
class CDefClassBase { public: template<class T> bool GetSubDef(CDefPointer<const T>*) const; };
template<> bool CDefClassBase::GetSubDef<CFireheartMinigameDef>(CDefPointer<const CFireheartMinigameDef>*) const { not_called(); return false; }
''')
    if data: o.append('extern "C" unsigned int no_data[4] = { 0 };\n'); o+=[P(n,'_no_data') for n in data]
    if '??2@YAPAXI@Z' in U: o.append('void* operator new(unsigned int) { not_called(); return 0; }\n')
    return ''.join(o),D,U
def rec(st,U):                   # recorders of the destructors, in the order of Fable.exe
    o=[];k=set(); L=[]
    for h,off in st:
        n=[x for x in U if x in BY.get(h,())]
        if len(n)!=1: raise SystemExit((h,n,BY.get(h)))
        if n[0] not in k: k.add(n[0]); c=chr(97+len(k)-1); o.append((n[0],'@dtor_%s@4'%c,c))
        L.append(([x[2] for x in o if x[0]==n[0]][0],off))
    return o,k,L
CODE='''static struct Call { char who; void* self; } gCalls[8]; static int gN;
static void note(char who, void* self) { if (gN < 8) { gCalls[gN].who = who; gCalls[gN].self = self; } ++gN; }
%svoid operator delete(void* p) { note('f', p); }
'''
SD='''    // the destructors run first, each once, in the order of Fable.exe; bit 0 alone decides about the free
    static const unsigned int kFlags[] = { 0, 1, 2, 3, 0x100, 0x101, 0xFFFFFFFEu, 0xFFFFFFFFu };
    static const struct { char who; int offset; } kOrder[] = { %s };
    int ok = 1; const int n = sizeof kOrder / sizeof kOrder[0];
    for (int i = 0; i < 8; ++i) {
        unsigned char obj[256], was[256];
        std::memset(obj, 0x5A + i, sizeof obj); std::memcpy(was, obj, sizeof obj);
        std::memset(gCalls, 0, sizeof gCalls); gN = 0;
        void* r = %s(obj, 0x1234, kFlags[i]);
        ok &= r == obj && std::memcmp(obj, was, sizeof obj) == 0 && gN == n + (int)(kFlags[i] & 1);
        for (int k = 0; k < n; ++k) ok &= gCalls[k].who == kOrder[k].who && gCalls[k].self == obj + kOrder[k].offset;
        if (kFlags[i] & 1) ok &= gCalls[n].who == 'f' && gCalls[n].self == obj;
    }
'''
END='''    std::printf(ok ? "%s\\n" : "%s_TEST FAIL\\n");
    return ok ? 0 : 1;
}
'''
def dt(a,g,cn,u,ctor=None):
    obj='w/SL1/o/%s.obj'%(ctor or a); D,U=table(obj)[:2]; o,k,L=rec(steps(a),U); row=ctor or a
    t=HEAD%(row.upper(),cn+('::'+cn.split('::')[-1]+'()' if ctor else "::`scalar deleting destructor'(unsigned int flags)"))
    own='??_7'+g[4:].split('@@UAE')[0]+'@@6B@'
    t+=P('@target@4' if ctor else '@target@12',[n for n in D if n.startswith('??0'+cn+'@@')][0] if ctor else g); t+=P('_own_table',own)+P('_own_delete',g)
    if ctor: b=[n for n in U if n.startswith('??0CChunkedFileSuperChunk@@')][0]; k.add(b); t+=P(b,'@base_ctor@12')
    t+=''.join(P(n,al) for n,al,c in o); f,D,U=frame(obj,k,0); t+=f
    t+=CODE%''.join('extern "C" void __fastcall dtor_%s(void* self) { note(\'%s\', self); }        // %s\n'%(c,c,n) for n,al,c in o)
    t+='extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row\'s object, and its deleting destructor 0x%s\n'%a.upper()
    od='{ '+' }, { '.join("'%s', %d"%x for x in L)+' }'
    if ctor:
        ty=[x for x in ('HLPR','MVEC','MTLS') if x in open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%ctor)[0]).read().split(': CChunkedFileSuperChunk("')[-1][:5]][0]; slots=7
        t+='static char gType[8]; static int gMade;\nextern "C" void __fastcall base_ctor(void* self, int, const char* type) { ++gMade; *(unsigned int*)self = 0x11111111u; std::strncpy(gType, type, 7); }\nextern "C" void* __fastcall target(void* self);\ntypedef void* (__fastcall *Delete)(void*, int, unsigned int);\nint main()\n{\n'
        t+=SD%(od,'((Delete)own_table[0])')
        t+='''    // the constructor: the base with the chunk's type, then the table of the class; nothing else is written
    unsigned int chunk[16]; std::memset(chunk, 0x77, sizeof chunk);
    ok &= target(chunk) == chunk && gMade == 1 && std::strcmp(gType, "%s") == 0 && chunk[0] == (unsigned int)own_table;
    for (int w = 1; w < 16; ++w) ok &= chunk[w] == 0x77777777u;
    ok &= own_table[0] == (void*)own_delete;
'''%ty
    else: t+='extern "C" void* __fastcall target(void* self, int, unsigned int flags);\nint main()\n{\n'+SD%(od,'target')+'    ok &= own_table[0] == (void*)own_delete;            // slot 0 of the class table leads to this function\n'
    put(row,t+END%(passline(row)[1],row)); return o
for a,g,u,cn,kd,d,n in T:
    if a not in('006c4430','00bba240'): dt(a,g,cn,u)
a='006c4430'; g='??_GCTCFadeOutAndIn@@UAEPAXI@Z'; kn={'??1CTCBase@@UAE@XZ','_free'}
t=HEAD%(a.upper(),"CTCFadeOutAndIn::`scalar deleting destructor'(unsigned int flags)")+P('@target@12',g)+P('_own_table','??_7CTCFadeOutAndIn@@6B@')+P('_own_delete',g)+P('??1CTCBase@@UAE@XZ','@dtor_b@4')+frame('w/SL1/o/%s.obj'%a,kn,0)[0]
t+=CODE%'extern "C" void __fastcall dtor_b(void* self) { note(\'b\', self); }        // ~CTCBase\n'
t+='''extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x006C4430
static int gFrees; static void* gList;
extern "C" void __cdecl free(void* p) { if (p && p == gList) ++gFrees; }
static void __fastcall destroy(void* self, int, unsigned int flags) { note(flags == 0 ? 'p' : '?', self); }      // slot 0 of a CIntelligentPointer
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
// The list FadingThings (+0x18) holds n pointers of 8 bytes each; the object's own ~vector (equal to 0x004406D0) destroys them in order and frees the storage.
int main()
{
    int ok = own_table[0] == (void*)own_delete; void* table[1] = { (void*)destroy };
    for (int n = 0; n < 4; ++n) for (unsigned int flags = 0; flags < 4; ++flags) {
        unsigned char obj[256]; std::memset(obj, 0x5A, sizeof obj);
        void* list[10]; for (int i = 0; i < 10; ++i) list[i] = i & 1 ? 0 : (void*)table;
        void** v = (void**)(obj + 0x18); v[0] = list; v[1] = list + 2 * n; v[2] = list + 10;
        gN = gFrees = 0; gList = list; void* r = target(obj, 0x1234, flags);
        ok &= r == obj && gN == n + 1 + (int)(flags & 1) && gFrees == 1;
        for (int k = 0; k < n; ++k) ok &= gCalls[k].who == 'p' && gCalls[k].self == list + 2 * k;
        ok &= gCalls[n].who == 'b' && gCalls[n].self == obj;
        if (flags & 1) ok &= gCalls[n + 1].who == 'f' && gCalls[n + 1].self == obj;
    }
'''; put(a,t+END%(passline(a)[1],a))
a='00bba240'; g='??_GCEngineInternalPrimitiveParticleDecalGroup@@UAEPAXI@Z'; L='??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ'; C=[n for n in table('w/SL1/o/%s.obj'%a)[1] if n.startswith('?clear@?$_List_base@VCEnginePrimitiveHandle@@')][0]
t=HEAD%(a.upper(),"CEngineInternalPrimitiveParticleDecalGroup::`scalar deleting destructor'(unsigned int flags)")+P('@target@12',g)+P('_own_table','??_7CEngineInternalPrimitiveParticleDecalGroup@@6B@')+P('_root_table','??_7CIVCountedPointeeBase@@6B@')+P('_own_delete',g)+P(L,'@dtor_l@4')+P(C,'@clear_h@4')+frame('w/SL1/o/%s.obj'%a,{L,C,'_free'},0)[0]
t+=CODE%'extern "C" void __fastcall dtor_l(void* self) { note(\'l\', self); }        // ~_List_base<long> 0x0042AB73\nextern "C" void __fastcall clear_h(void* self) { note(\'c\', self); }       // _List_base<CEnginePrimitiveHandle>::clear 0x00834F90\nextern "C" void __cdecl free(void* p) { note(\'m\', p); }\n'
t+='''extern "C" void* own_table[]; extern "C" void own_delete();          // the class table in the row's object, and its deleting destructor 0x00BBA240
extern "C" void* root_table[];                                         // the table of CIVCountedPointeeBase, 0x012354D0
extern "C" void* __fastcall target(void* self, int, unsigned int flags);
// The object's own ~CEngineInternalPrimitiveParticleGroup (equal to 0x00BBA140) runs: the id list +0x58, the array +0x4C, the handle list +0x48, the table of the root base.
int main()
{
    int ok = own_table[0] == (void*)own_delete;
    for (int i = 0; i < 16; ++i) {
        unsigned int obj[64], was[64]; static int array_, node_; const unsigned int flags = i & 3;
        std::memset(obj, 0x5A, sizeof obj); obj[0x4C / 4] = i & 4 ? (unsigned int)&array_ : 0; obj[0x48 / 4] = i & 8 ? (unsigned int)&node_ : 0;
        std::memcpy(was, obj, sizeof obj); was[0] = (unsigned int)root_table;
        gN = 0; void* r = target(obj, 0x1234, flags); int k = 0;
        ok &= gCalls[k].who == 'l' && gCalls[k].self == obj + 0x58 / 4; ++k;
        if (i & 4) { ok &= gCalls[k].who == 'm' && gCalls[k].self == &array_; ++k; }
        ok &= gCalls[k].who == 'c' && gCalls[k].self == obj + 0x48 / 4; ++k;
        if (i & 8) { ok &= gCalls[k].who == 'm' && gCalls[k].self == &node_; ++k; }
        if (flags & 1) { ok &= gCalls[k].who == 'f' && gCalls[k].self == obj; ++k; }
        ok &= r == obj && gN == k && std::memcmp(obj, was, sizeof obj) == 0;
    }
'''; put(a,t+END%(passline(a)[1],a))
for c,a in (('00aa9650','00aab110'),('00aae090','00aaee70'),('00aae2a0','00aaeeb0'),('00abfb90','00ac1900')): x=[z for z in T if z[0]==a][0]; dt(a,x[1],x[3],x[2],c)
for a,c,n in (('004de912','CFishingDef',124),('004e3e69','CReplaceableMeshDef',52)):
    t=HEAD%(a.upper(),c+'::GetSizeofClass()')+P('@target@4','?GetSizeofClass@%s@@UAEKXZ'%c)+frame('w/SL1/o/%s.obj'%a,{'?GetSizeofClass@%s@@UAEKXZ'%c},0)[0]+'extern "C" unsigned long __fastcall target(void* self);\nint main()\n{\n    int ok = target(0) == %d && target((void*)0x1234) == %d;      // the object is not read\n'%(n,n); put(a,t+END%(passline(a)[1],a))
a='004e28b6'; D,U=table('w/SL1/o/%s.obj'%a)[:2]; b=[n for n in U if n in BY['00431f10']]; v=[n for n in U if n in BY['0046078c']]; assert len(b)==1==len(v),(b,v)
t=HEAD%(a.upper(),'CSkeletalMorphDef::Copy(const CDefClassBase*)')+P('@target@12','?Copy@CSkeletalMorphDef@@UAEXPBVCDefClassBase@@@Z')+P(b[0],'@assign_base@12')+P(v[0],'@assign_list@12')+frame('w/SL1/o/%s.obj'%a,{b[0],v[0]},0)[0]
t+='''static char gLog[8]; static int gN; static void* gTo[2]; static const void* gFrom[2];
extern "C" void* __fastcall assign_base(void* self, int, const void* other) { if (gN < 7) gLog[gN++] = 'b'; gTo[0] = self; gFrom[0] = other; return self; }
extern "C" void* __fastcall assign_list(void* self, int, const void* other) { if (gN < 7) gLog[gN++] = 'l'; gTo[1] = self; gFrom[1] = other; return self; }
extern "C" void __fastcall target(void* self, int, const void* other);
int main()
{
    unsigned char a[64], b[64], a0[64], b0[64]; std::memset(a, 0x31, 64); std::memset(b, 0x42, 64); std::memcpy(a0, a, 64); std::memcpy(b0, b, 64);
    target(a, 0x1234, b);
    // the base is copied first, then the list at +0x28; every other byte stays
    int ok = std::strcmp(gLog, "bl") == 0 && gTo[0] == a && gFrom[0] == b && gTo[1] == a + 0x28 && gFrom[1] == b + 0x28;
    ok &= std::memcmp(a, a0, 64) == 0 && std::memcmp(b, b0, 64) == 0;
'''; put(a,t+END%(passline(a)[1],a))
a='00b23990'; t=HEAD%(a.upper(),'CEngine::Release()')+P('@target@4','?Release@CEngine@@UAEXXZ')+frame('w/SL1/o/%s.obj'%a,set(),0)[0]+'''static int gN; static void* gSelf; static unsigned int gFlags; static int gWrong;
void* __fastcall destroy(void* self, int, unsigned int flags) { ++gN; gSelf = self; gFlags = flags; return self; }
void __fastcall other_slot(void*) { ++gWrong; }
extern "C" void __fastcall target(void* self);
int main()
{
    void* table[4] = { (void*)destroy, (void*)other_slot, (void*)other_slot, (void*)other_slot }; void* engine[2] = { table, 0 };
    target(0); int ok = gN == 0;                                     // no engine: nothing happens
    target(engine); ok &= gN == 1 && gSelf == engine && gFlags == 1 && gWrong == 0;      // slot 0, with the flag for the free
'''; put(a,t+END%(passline(a)[1],a))
a='00b23d80'; n='?StartStaticMapUpdatePass@CEngine@@UAEXABVCWideString@@JABVCStaticMapGenerationVisibiilityInfo@@ABV?$CArray@VCCharString@@@@@Z'
t=HEAD%(a.upper(),'CEngine::StartStaticMapUpdatePass(...)')+P('@target@24',n)+frame('w/SL1/o/%s.obj'%a,set(),0)[0]+'''extern "C" void __fastcall target(void* self, int, const void* name, long pass, const void* info, const void* list);
int main()
{
    unsigned char o[4][32], was[4][32]; for (int i = 0; i < 4; ++i) std::memset(o[i], 0x21 + i, 32); std::memcpy(was, o, sizeof o);
    int before = 0x5A5A, after = 0xA5A5;
    for (int k = 0; k < 64; ++k) target(o[0], 0x1234, o[1], k, o[2], o[3]);                // does nothing and takes its four arguments off the stack
    int ok = std::memcmp(was, o, sizeof o) == 0 && before == 0x5A5A && after == 0xA5A5;
'''; put(a,t+END%(passline(a)[1],a)); print('ok')
