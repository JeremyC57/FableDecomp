import os,glob,re,subprocess
S=os.environ['S'];L=os.environ['L'];D=L+'/v12/tr/'; R=S+'/wt_coord/rebuild/'
# tree ctor: (base, map ctor, K, V, node size, call of base, call of tree)
P={'00451957':('00451135','00453447','EOpinionReactionType','bool'),'00451998':('00451182','00453465','EOpinionDeedType','bool'),'004dd383':('004dba62','004df8e9','EObjectAugmentationType','long'),
 '004dd4b1':('004dbbba','004df9a0','void*','float'),'00593b3f':('00593351','00594803','CDateAndTime','CWideString'),'005bb066':('005bac2e','005bb3d1','EClothingSuitPart','bool'),
 '00485ac5':('004857bc','00486055','CWideString','bool'),'0059b06e':('0059af5f','0059b32a','FRONTEND_SCREEN','NUISystem::CComponent*'),
 '004dd2d7':('004db97b',None,'EObjectAugmentationType','CObjectAugmentationParticleSet'),'004dd301':('004db9c8',None,'EObjectAugmentationType','CDefString'),'004dd3c4':('004dbaaf',None,'EOpinionAttitudeType','float')}
def dis(a,n): return subprocess.run(['python3',L+'/t/xdis.py','0x'+a,str(n)],capture_output=True,text=True).stdout.split('\n')
def size(b):
    for l in dis(b,12):
        m=re.match(r'\w+ push (0x[0-9a-f]+)$',l)
        if m: return int(m[1],16)
def callat(a,t):
    r=[l[:8] for l in dis(a,42) if l.endswith('call 0x%x'%int(t,16))]; assert len(r)==1,(a,t,r); return r[0].upper()
def leaf(a): return re.search(r'Leaf: (\S+)',open(D+'src/%s.cpp'%a).read())[1]
def body(a):
    t=open(D+'src/%s.cpp'%a).read(); return t[re.search(r'^#',t,re.M).start():]
def w(a,h):
    b=body(a); open(D+'src/%s.cpp'%a,'w').write('\n'.join('// '+x for x in h)+'\n'+b)
PASS={}
for a in open(D+'all.lst').read().split():
    m=re.search(r"Address = '%s'[\s\S]{0,900}?PassPattern = '([^']*)'"%a,open(R+'build_candidates.ps1').read()); PASS[a]=m[1]
NM='no PDB lists it, because the PDB builds use another STL; STLport 4.6 source'
def undefined(a):
    o=subprocess.run(['llvm-nm',D+'obj/%s.obj'%a],capture_output=True,text=True).stdout.split('\n')
    d={l.split()[-1] for l in o if len(l.split())==3 and ' U ' not in l}
    return sorted({l.split()[-1] for l in o if ' U ' in l}-d-{'_malloc','_free','_abort','__purecall','_atexit'})
NEW='void* operator new(size_t) { printf("FAIL operator new was called\\n"); fflush(stdout); exit(16); }\n'
def test(a,kind,n,what,extra=()):
    argn={'BASE':1,'TREE':2,'MAP':0}[kind]; q=''.join(', const void*' for _ in range(argn)); call=''.join(', &g_empty' for _ in range(argn))
    T='''// Behaviour test for 0x%s, %s, linked with the row's object.
// malloc and free are the test's own, so the number and the size of the allocations are seen.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { unsigned long color; Node* parent; Node* left; Node* right; };   // _Rb_tree_node_base; color is the first byte only
struct Tree { Node* header; unsigned long count; unsigned long compare; };

static unsigned long g_block[32];
static unsigned long g_pool[0x4000];
static size_t g_used = 0, g_size = 0;
static int g_watch = 0, g_allocations = 0, g_frees = 0;

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { ++g_allocations; g_size = size; return g_block; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void*) { if (g_watch) ++g_frees; }
%s
extern "C" Tree* __fastcall Construct(Tree* self, void*%s);
#pragma comment(linker, "/alternatename:@Construct@%d=%s")

static int Fail(const char* what) { printf("FAIL %%s\\n", what); return 1; }

int main()
{
    static unsigned long before[32];
    static const char g_empty = 0;
    memset(g_block, 0x5a, sizeof g_block); memcpy(before, g_block, sizeof before);
    Tree tree = { (Node*)1, 0x11111111, 0x22222222 };
    g_watch = 1;
    Tree* result = Construct(&tree, 0%s);
    g_watch = 0;
    if (result != &tree) return Fail("result");
    if (g_allocations != 1 || g_frees != 0) return Fail("number of allocations");
    if (g_size != 0x%x) return Fail("size of the node");
    if (tree.header != (Node*)g_block) return Fail("header");
'''%(a.upper(),what,NEW if '??2@YAPAXI@Z' in undefined(a) else '',q,8+4*argn,leaf(a),call,n)
    if kind=='BASE': T+='''    if (tree.count != 0x11111111 || tree.compare != 0x22222222) return Fail("write behind the base");
    if (memcmp(g_block, before, sizeof before) != 0) return Fail("write to the node");
'''
    else: T+='''    if (tree.count != 0) return Fail("count");
    Node* node = tree.header;
    if (*(unsigned char*)node != 0) return Fail("the header is not red");
    if (node->parent != 0 || node->left != node || node->right != node) return Fail("links of the empty tree");
    if (memcmp(g_block + 4, before + 4, sizeof before - 16) != 0) return Fail("write behind the links");
    if ((tree.compare & 0xffffff00) != 0x22222200) return Fail("write behind the tree");
'''
    T+='    printf("%s\\n");\n    return 0;\n}\n'%PASS[a]
    u=undefined(a)
    if u:
        T+='\n// The other functions of the object do not run here; what they call ends the test.\n'
        T+='extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\\n"); fflush(stdout); exit(16); }\n'
        T+=''.join('#pragma comment(linker, "/alternatename:%s=_NotReached")\n'%s for s in u)
    x='??$__destroy_aux@PAVCShopItemDef@@@std@@YIXPAVCShopItemDef@@0ABU__false_type@0@@Z'
    if x in u:      # link.exe 7.10 does not take /alternatename for this template instance
        T=T.replace('#pragma comment(linker, "/alternatename:%s=_NotReached")\n'%x,'class CShopItemDef;\nnamespace std {\nstruct __false_type;\ntemplate <class I> void __fastcall __destroy_aux(I, I, const __false_type&) { NotReached(); }\ntemplate void __fastcall __destroy_aux<CShopItemDef*>(CShopItemDef*, CShopItemDef*, const __false_type&);\n}\n')
    open(D+'test/%s.cpp'%a,'w').write(T)
GT='''// Behaviour test for 0x00456CFF, the deleting destructor of COpinionReactionMaskDef, linked with the row's object: the nodes of the map are freed, then its header node, then the
// destructor of the base runs on the object, and only a flag with bit 0 set frees the object, last. The order is logged by the test's own free, base destructor and operator delete.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node { unsigned long color; Node* parent; Node* left; Node* right; unsigned long value[2]; };
static Node g_header, g_first, g_second;
static unsigned char g_object[0x48];
static unsigned long g_pool[0x4000];
static size_t g_used = 0;
static int g_watch = 0, g_steps = 0;
static struct { char what; const void* on; } g_log[16];
static void Log(char what, const void* on) { if (g_steps < 16) { g_log[g_steps].what = what; g_log[g_steps].on = on; } ++g_steps; }

extern "C" void* __cdecl malloc(size_t size)
{
    if (g_watch) { Log('m', 0); return 0; }
    void* p = g_pool + g_used; g_used += (size + 7) / 8 * 2;               // for the C library itself
    return g_used > sizeof g_pool / 4 ? 0 : p;
}
extern "C" void __cdecl free(void* p) { if (g_watch) Log('f', p); }
extern "C" void __fastcall BaseDestructor(void* self) { Log('b', self); }
extern "C" void __cdecl Delete(void* p) { Log('d', p); }
#pragma comment(linker, "/alternatename:??1CParentDefClassBase@@UAE@XZ=@BaseDestructor@4")
void operator delete(void* p) { Delete(p); }

extern "C" void* __fastcall Destroy(void* self, void*, unsigned int flags);
#pragma comment(linker, "/alternatename:@Destroy@12=??_GCOpinionReactionMaskDef@@UAEPAXI@Z")

static int Check(int nodes, unsigned int flags)
{
    memset(g_object, 0x5a, sizeof g_object); memset(&g_header, 0, sizeof g_header); memset(&g_first, 0, sizeof g_first); memset(&g_second, 0, sizeof g_second);
    g_header.left = g_header.right = &g_header;
    if (nodes > 0) { g_header.parent = g_header.left = g_header.right = &g_first; g_first.parent = &g_header; g_first.color = 1; }
    if (nodes > 1) { g_first.right = g_header.right = &g_second; g_second.parent = &g_first; }
    *(Node**)(g_object + 0x3c) = &g_header; *(unsigned long*)(g_object + 0x40) = nodes;
    g_steps = 0; g_watch = 1;
    void* result = Destroy(g_object, 0, flags);
    g_watch = 0;
    if (result != g_object) { printf("FAIL result\\n"); return 0; }
    int n = 0, first = 0, second = 0;
    for (; n < nodes; ++n) { if (g_log[n].what != 'f') break; if (g_log[n].on == &g_first) ++first; if (g_log[n].on == &g_second) ++second; }
    if (n != nodes || first != (nodes > 0) || second != (nodes > 1)) { printf("FAIL nodes\\n"); return 0; }
    if (g_log[n].what != 'f' || g_log[n].on != &g_header) { printf("FAIL header node\\n"); return 0; }
    ++n;
    if (g_log[n].what != 'b' || g_log[n].on != g_object) { printf("FAIL base destructor\\n"); return 0; }
    ++n;
    if (flags & 1) { if (g_log[n].what != 'd' || g_log[n].on != g_object) { printf("FAIL delete\\n"); return 0; } ++n; }
    if (g_steps != n) { printf("FAIL number of steps\\n"); return 0; }
    return 1;
}

int main()
{
    for (int nodes = 0; nodes < 3; ++nodes)
        for (unsigned int flags = 0; flags < 4; ++flags)
            if (!Check(nodes, flags)) return 1;
    printf("%s\\n");
    return 0;
}

// The other functions of the object do not run here; what they call ends the test.
extern "C" void __cdecl NotReached() { printf("FAIL a function outside the test was called\\n"); fflush(stdout); exit(16); }
'''
def gtest():
    a='00456cff'; u=[s for s in undefined(a) if s not in ('??1CParentDefClassBase@@UAE@XZ','??3@YAXPAX@Z','??_GCOpinionReactionMaskDef@@UAEPAXI@Z')]
    open(D+'test/%s.cpp'%a,'w').write(GT%PASS[a]+''.join('#pragma comment(linker, "/alternatename:%s=_NotReached")\n'%s for s in u))
if __name__=='__main__':
    gtest()
    for t,(b,m,K,V) in P.items():
        n=size(b); ty='pair<const %s, %s>'%(K,V)
        w(b,['std::_Rb_tree_base<%s>::_Rb_tree_base(const allocator&) -- allocates the header node of an empty tree, 0x%x bytes (STLport 4.6 _tree.h)'%(ty,n),'Leaf: '+leaf(b),
             'Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 22 bytes, compiled for size, `ret 4`; its one call is at 0x%s in the tree constructor 0x%s.'%(b.upper(),callat(t,b),t.upper()),
             'Name: '+NM+'.','Thin row: the file of %s holds the copy.'%(('the map constructor 0x'+m.upper()) if m else {'004db97b':'0x004EC526','004db9c8':'0x004EC526','004dbaaf':'0x004E26BC'}[b])])
        if m:
            w(t,['std::_Rb_tree<%s>::_Rb_tree(const less&, const allocator&) of map<%s, %s> -- an empty tree: only the header node (STLport 4.6 _tree.h)'%(K,K,V),'Leaf: '+leaf(t),
             'Retail: Fable.exe (TLC, VC7.1) @ 0x%s, 42 bytes, compiled for size, `ret 8`; its one call is at 0x%s in the map constructor 0x%s.'%(t.upper(),callat(m,t),m.upper()),
             'Name: '+NM+'.','Thin row: the file of the map constructor holds the copy.'])
        print(t,b,m,hex(n),K,V)
    w('00486055',['std::map<CWideString, bool>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries','Leaf: '+leaf('00486055'),
      'Retail: Fable.exe (TLC, VC7.1) @ 0x00486055, 25 bytes, compiled for size; calls at 0x0047E060 in 0x0047DF8A (CTCInGameMenu::Signatures) and at 0x00595496 in 0x005953E2 (CFrontEndManager::Signatures).',
      'Name: FableWin.pdb and Ego_d.pdb. Callee: the tree constructor 0x00485AC5.'])
    w('0059b32a',['std::map<FRONTEND_SCREEN, NUISystem::CComponent*>::map() -- STLport 4.6 map default constructor: the tree constructor with empty less / allocator temporaries','Leaf: '+leaf('0059b32a'),
      'Retail: Fable.exe (TLC, VC7.1) @ 0x0059B32A, 25 bytes, compiled for size; its one call is at 0x0059541D in 0x005953E2 (NUISystem::CFrontEndManager::m_mapScreens).',
      'Name: FableWin.pdb and Ego_d.pdb. Callee: the tree constructor 0x0059B06E.'])
    w('00456cff',['COpinionReactionMaskDef::`scalar deleting destructor\'(unsigned int) -- destroys the map and the base, then frees the object when bit 0 of the flag is set','Leaf: ??_GCOpinionReactionMaskDef@@UAEPAXI@Z',
      'Retail: Fable.exe (TLC, VC7.1) @ 0x00456CFF, compiled for size, `ret 4`; slot 0 of the class table 0x01233D84.','Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.','Thin row: the file of the constructor 0x00456CE1 holds the copy.'])
    for t,(b,m,K,V) in P.items():
        n=size(b); test(b,'BASE',n,'the constructor of the tree base of map<%s, %s>'%(K,V))
        if m: test(t,'TREE',n,'the tree constructor of map<%s, %s>'%(K,V))
    test('00486055','MAP',0x18,'the constructor of map<CWideString, bool>'); test('0059b32a','MAP',0x18,'the constructor of map<FRONTEND_SCREEN, NUISystem::CComponent*>')
