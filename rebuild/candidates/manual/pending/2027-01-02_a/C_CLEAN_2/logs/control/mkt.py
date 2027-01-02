"""mkt.py : the seven object tests of C_CLEAN_2; every one runs the object of 0x0043A570 (player_gui.obj's ~CPlayerGui with its seven neighbours)"""
import os,re,subprocess; K=os.environ['L']+'/kit_C_CLEAN_2/'; W=os.environ['W'].rstrip('/')+'/'
CAT=subprocess.check_output(['git','-C',W,'show','HEAD:rebuild/build_candidates.ps1'],text=True)
def info(a): i=CAT.index("Address = '%s'"%a); e=CAT[i:CAT.index('\n    }',i)]; return re.search(r"TestSource = '([^']*)'",e)[1],re.search(r"PassPattern = '([^']*)'",e)[1]
LC='?clear@?$_List_base@V%s@NPlayerGui@@V?$allocator@V%s@NPlayerGui@@@std@@@std@@QAEXXZ'; SM,ST='CScreenMessage','CScriptScreenText'
DQ='??1?$deque@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@QAE@XZ'
ALT=lambda a,b:'#pragma comment(linker, "/alternatename:%s=%s")\n'%(a,b)
COMMON='''#include <stdio.h>
#include <string.h>
typedef unsigned long D;
static int g_fails; static char g_log[8000], g_want[8000]; static bool g_on; static unsigned char* g_self;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: not so: %s\\n", __LINE__, #c); } } while (0)
// Every block the test hands out lies in g_blocks; a call is logged with the place of its argument: in the object (+) or in the blocks (#).
static D g_blocks[0x800]; static int g_used;
static D* Block(int words) { D* p = g_blocks + g_used; g_used += words; return p; }
static void Put(char* log, const char* what, void* p) { int at = (int)((unsigned char*)p - g_self); bool in = at >= 0 && at < 0x1000; sprintf(log + strlen(log), "%s%c%x ", what, in ? '+' : '#', in ? at : (int)((D*)p - g_blocks)); }
static void Want(const char* what, void* p) { Put(g_want, what, p); }
static void Same(const char* name) { if (strcmp(g_log, g_want)) { int i = 0; while (g_log[i] == g_want[i]) ++i; while (i && g_want[i - 1] != ' ') --i; ++g_fails; printf("%s: call at %d: %.60s\\n   expected %.60s\\n", name, i, g_log + i, g_want + i); } g_log[0] = g_want[0] = 0; }
// Stand-ins for what the object calls outside. The C library frees memory of its own before and after the test.
extern "C" void __cdecl free(void* p) { if (g_on) Put(g_log, "free", p); }
void __cdecl operator delete(void* p) { Put(g_log, "delete", p); }
extern "C" void __fastcall EndString(void* p) { Put(g_log, "string", p); }
extern "C" void __fastcall EndQueue(void* p) { Put(g_log, "queue", p); }
extern "C" void __fastcall EndRendererBase(void* p) { Put(g_log, "base", p); }
extern "C" void __fastcall EndHandleBase(void* p) { Put(g_log, "handlebase", p); }
extern "C" void __fastcall ClearMessages(void* p) { Put(g_log, "messages", p); }
extern "C" void __fastcall ClearTexts(void* p) { Put(g_log, "texts", p); }
extern "C" void __fastcall EndTexture(void* p) { Put(g_log, "texture", p); }
'''+ALT('??1CWideString@@QAE@XZ','@EndString@4')+ALT(DQ,'@EndQueue@4')+ALT('??1CBaseClassNonCopyable@@MAE@XZ','@EndRendererBase@4')+ALT('??1CBaseClass@@UAE@XZ','@EndHandleBase@4')+ALT(LC%(SM,SM),'@ClearMessages@4')+ALT(LC%(ST,ST),'@ClearTexts@4')+ALT('?Uninitialise@CTexture@@QAEXXZ','@EndTexture@4')+ALT('?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A','_g_guiDefinition')+'''extern "C" void* g_guiDefinition; void* g_guiDefinition;   // the static CPlayerGui::PGuiDef, one pointer
static D& At(int offset) { return *(D*)(g_self + offset); }
extern "C" void __fastcall Trap(void* p) { Put(g_log, "TRAP", p); }
extern "C" void* __fastcall DeleteHandle(void* p, D, D flags) { Put(g_log, flags ? "WRONGFLAG" : "handle", p); return p; }
static void* const g_handleTable[4] = { (void*)DeleteHandle, (void*)Trap, (void*)Trap, (void*)Trap };
// A vector at an offset: count elements of some words each. Mode 0: no block; 1: a block without elements; 2: with elements.
static void Vector(int offset, int words, int count, int mode, bool handles)
{
    D* p = mode ? Block(words * count + 2) : 0; At(offset) = (D)p; At(offset + 4) = (D)(mode == 2 ? p + words * count : p); At(offset + 8) = (D)(mode ? p + words * count + 2 : 0);
    if (handles && p) for (int i = 0; i < count; ++i) p[i * words] = (D)g_handleTable;
}
static void WantVector(int offset, int words, const char* element)
{
    D* p = (D*)At(offset); D* e = (D*)At(offset + 4);
    if (element) for (D* q = p; q != e; q += words) Want(element, q);
    if (p) Want("free", p);
}
// CSubtitleRenderer: six vectors, seven strings, the queue and the tag, last member first; then the base class.
static void MakeRenderer(int at, int mode)
{
    Vector(at + 0x94, 2, 2, mode, true); Vector(at + 0xa0, 2, 4, mode, true); Vector(at + 0xac, 2, 3, mode, true);
    Vector(at + 0xb8, 4, 2, mode, false); Vector(at + 0xc4, 5, 3, mode, false); Vector(at + 0xd0, 1, 4, mode, false);
}
static void WantRenderer(int at)
{
    WantVector(at + 0xd0, 1, "string"); WantVector(at + 0xc4, 5, "string"); WantVector(at + 0xb8, 4, 0);
    WantVector(at + 0xac, 2, "handle"); WantVector(at + 0xa0, 2, "handle"); WantVector(at + 0x94, 2, "handle");
    for (int s = 0x74; s >= 0x5c; s -= 4) Want("string", g_self + at + s);
    Want("queue", g_self + at + 0x34); Want("string", g_self + at + 0x30); Want("base", g_self + at);
}
'''
GUI='''// CPlayerGui at its real offsets. References: 0 = no pointer, 1 = the only one, 2 = one of two.
static int g_counted[42]; static D g_memory[0x1000 / 4], g_image[0x1000 / 4]; extern "C" void* GuiTable[]; extern "C" void* GuiBaseTable[]; extern "C" void* HandleTable[];
extern "C" void __fastcall DeleteDefinition(void* p) { Put(g_log, "definition", p); CHECK(((D*)p)[1] == 0 && g_guiDefinition == p && At(0) == (D)GuiTable); }
extern "C" void __fastcall NotifyReleased(void* p, D, void* handle) { Put(g_log, "released", p); Put(g_log, "by", handle); CHECK(((D*)p)[1] == 1 && At(0x31c) == (D)HandleTable); }
extern "C" void __fastcall DeletePrimitive(void* p) { Put(g_log, "primitive", p); CHECK(((D*)p)[1] == 0); }
extern "C" void __fastcall DeleteData(void* p) { Put(g_log, "data", p); }
static void* const g_definitionTable[4] = { (void*)Trap, (void*)DeleteDefinition, (void*)Trap, (void*)Trap };
static void* const g_primitiveTable[5] = { (void*)Trap, (void*)DeletePrimitive, (void*)Trap, (void*)NotifyReleased, (void*)Trap };
'''+ALT('_GuiTable','??_7CPlayerGui@@6B@')+ALT('_GuiBaseTable','??_7?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@6B@')+ALT('_HandleTable','??_7CEnginePrimitiveHandle@@6B@')+'''static D *g_definition, *g_primitive, *g_manager; static D* g_infos[42]; static int g_references[42];
static void MakeGui(int mode, int references, int step)   // step: every counted pointer has another number of references
{
    g_used = 0; memset(g_blocks, 0, sizeof g_blocks); g_self = (unsigned char*)g_memory; for (int i = 0; i < 0x400; ++i) g_memory[i] = 0xA5000000 + i; int k;
    for (k = 0; k < 42; ++k) {
        g_counted[k] = k < 35 ? 0x138 + 8 * k : 0x2cc + 8 * (k - 35); int n = g_references[k] = (references + step * k) % 4;
        D* info = g_infos[k] = n ? Block(3) : 0; D* data = Block(1); if (info) { info[0] = n; info[1] = (D)DeleteData; info[2] = (D)data; } At(g_counted[k]) = (D)data; At(g_counted[k] + 4) = (D)info;
    }
    g_definition = references ? Block(2) : 0; if (g_definition) { g_definition[0] = (D)g_definitionTable; g_definition[1] = references; } g_guiDefinition = g_definition;
    g_primitive = references ? Block(2) : 0; if (g_primitive) { g_primitive[0] = (D)g_primitiveTable; g_primitive[1] = references; } At(0x320) = (D)g_primitive;
    g_manager = mode ? Block(16) : 0; if (g_manager) for (k = 0; k < 16; ++k) g_manager[k] = 0xB6000000 + k; if (g_manager) for (k = 1; k < 8; k += 3) g_manager[k] = mode == 2 ? (D)Block(2) : 0;
    At(0x32c) = (D)g_manager; At(0x328) = mode ? (D)Block(3) : 0; At(0x324) = mode ? (D)Block(3) : 0;
    Vector(0x304, 2, 3, mode, true); Vector(0x310, 2, 2, mode, true); Vector(0x2c0, 1, 3, mode, false); Vector(0x26c, 1, 4, mode, false); Vector(0x260, 1, 3, mode, false); Vector(0x254, 1, 2, mode, false);
    MakeRenderer(0x18, mode);
}
static void WantCounted(int k) { if (g_references[k] == 1) { Want("data", (void*)At(g_counted[k])); Want("delete", g_infos[k]); } }
static void WantGui(int references)
{
    int k; if (references == 1) Want("definition", g_definition);
    if (g_manager) { for (k = 7; k > 0; k -= 3) if (g_manager[k]) Want("free", (void*)g_manager[k]); Want("delete", g_manager); }
    Want("messages", g_self + 0x328); if (At(0x328)) Want("free", (void*)At(0x328)); Want("texts", g_self + 0x324); if (At(0x324)) Want("free", (void*)At(0x324));
    if (references == 1) { Want("released", g_primitive); Want("by", g_self + 0x31c); Want("primitive", g_primitive); } Want("handlebase", g_self + 0x31c);
    WantVector(0x310, 2, "handle"); WantVector(0x304, 2, "handle"); for (k = 41; k >= 35; --k) WantCounted(k);
    WantVector(0x2c0, 1, 0); Want("texture", g_self + 0x2b4); WantVector(0x26c, 1, 0); WantVector(0x260, 1, 0); WantVector(0x254, 1, 0); for (k = 34; k >= 0; --k) WantCounted(k);
    WantRenderer(0x18);
    memcpy(g_image, g_memory, sizeof g_image); g_image[0] = (D)GuiBaseTable; g_image[0x31c / 4] = (D)HandleTable; g_image[0x320 / 4] = 0; for (k = 0; k < 42; ++k) g_image[g_counted[k] / 4] = g_image[g_counted[k] / 4 + 1] = 0;
}
static void CheckGui(const char* name, int references)
{
    Same(name); CHECK(g_guiDefinition == 0); for (int i = 0; i < 0x400; ++i) if (g_memory[i] != g_image[i]) { ++g_fails; printf("%s: word +%x is %lx, expected %lx\\n", name, i * 4, g_memory[i], g_image[i]); break; }
    if (references) CHECK(g_definition[1] == (D)references - 1 && g_primitive[1] == (D)references - 1);
    for (int k = 0; k < 42; ++k) if (g_infos[k]) CHECK(g_infos[k][0] == (D)g_references[k] - 1);
}
'''
NOTE='the object of 0x0043A570'
def t_renderer():
    return '''// Behaviour test of 0x00443E20, CSubtitleRenderer::~CSubtitleRenderer, run on %s, which writes it: the compiler makes it where a CSubtitleRenderer member ends.
// Expected from the code of Fable.exe: the members end last first, each vector its elements from the first to the last and then its block, and the base class ends at the end.
'''%NOTE+COMMON+'''extern "C" void __fastcall Function(void* self);
'''+ALT('@Function@4','??1CSubtitleRenderer@@UAE@XZ')+'''int main()
{
    static D memory[0x400], before[0x400]; static const char* const name[3] = { "no blocks", "empty blocks", "elements" }; g_on = true;
    for (int mode = 0; mode < 3; ++mode) {
        g_used = 0; memset(g_blocks, 0, sizeof g_blocks); for (int i = 0; i < 0x400; ++i) memory[i] = 0xA5000000 + i; g_self = (unsigned char*)memory; MakeRenderer(0, mode); WantRenderer(0);
        memcpy(before, memory, sizeof memory); Function(memory); Same(name[mode]); CHECK(!memcmp(before, memory, sizeof memory));   // it writes nothing into the object
    }
    g_on = false; printf(g_fails ? "FAIL\\n" : "@PASS@\\n"); return g_fails ? 1 : 0;
}
'''
CASES='''    for (int mode = 0; mode < 3; ++mode) for (int references = 0; references < 4; ++references) for (int step = 0; step < 2; ++step) {
        char name[60]; sprintf(name, "blocks %d, references %d, step %d", mode, references, step); MakeGui(mode, references, step); WantGui(references);
'''
def t_gui():
    return '''// Behaviour test of 0x0043A570, CPlayerGui::~CPlayerGui, run on its own object with stand-ins for what it calls outside.
// Expected from the code of Fable.exe: the static definition loses its reference and the pointer is cleared; then the members end last first: the screens manager, the two lists,
// the picture handle, two vectors of handles, seven counted pointers, a vector, the texture, three vectors, 35 counted pointers, and the subtitle renderer at +0x18
// (0x00443E20, in the same object).
'''+COMMON+GUI+'''extern "C" void __fastcall Function(void* self);
'''+ALT('@Function@4','??1CPlayerGui@@UAE@XZ')+'''int main()
{
    g_on = true;
'''+CASES+'''        Function(g_self); CheckGui(name, references);
    }
    g_on = false; printf(g_fails ? "FAIL\\n" : "@PASS@\\n"); return g_fails ? 1 : 0;
}
'''
def t_delete():
    return '''// Behaviour test of 0x00444F20, the scalar deleting destructor of CPlayerGui, run on %s, which writes it together with the class table. The destructor is the real one.
// Expected from the code of Fable.exe: the destructor runs once; the memory is freed only if bit 0 of the flag is set; the object is returned.
'''%NOTE+COMMON.replace('#include <string.h>\n','#include <string.h>\n#include <malloc.h>\n')+GUI+'''extern "C" void* __fastcall Function(void* self, D, D flags);
'''+ALT('@Function@12','??_GCPlayerGui@@UAEPAXI@Z')+'''int main()
{
    static const D flags[6] = { 0, 1, 2, 3, 0xfffffffe, 0xffffffff }; g_on = true;
    for (int f = 0; f < 6; ++f) {
        char name[40]; sprintf(name, "flags %lx", flags[f]); MakeGui(f % 3, 1, 1); WantGui(1); if (flags[f] & 1) Want("delete", g_self);
        char* before = (char*)_alloca(16); void* result = Function(g_self, 0, flags[f]); char* after = (char*)_alloca(16);
        CHECK(result == g_self && before - after == 16); CheckGui(name, 1);   // and the argument is taken off the stack
    }
    g_on = false; printf(g_fails ? "FAIL\\n" : "@PASS@\\n"); return g_fails ? 1 : 0;
}
'''
def t_list(a,e,own,what,log):
    return '''// Behaviour test of 0x%s, %s, run on %s.
// Expected from the code of Fable.exe: the list is cleared, then its header node is freed if there is one. The list object is not written.
'''%(a.upper(),what,NOTE)+COMMON+'''extern "C" void __fastcall Function(void* list);
'''+ALT('@Function@4',own)+'''int main()
{
    static D list[4]; g_on = true; g_self = (unsigned char*)(list + 1);
    for (int node = 0; node < 2; ++node) {
        list[0] = 0x11; list[1] = node ? (D)Block(3) : 0; list[2] = 0x22; D head = list[1]; Want("%s", list + 1); if (node) Want("free", (void*)head);
        Function(list + 1); Same(node ? "with a header node" : "without a header node"); CHECK(list[0] == 0x11 && list[1] == head && list[2] == 0x22);
    }
    g_on = false; printf(g_fails ? "FAIL\\n" : "@PASS@\\n"); return g_fails ? 1 : 0;
}
'''%log
B='??1?$_List_base@V%s@NPlayerGui@@V?$allocator@V%s@NPlayerGui@@@std@@@std@@QAE@XZ'; LI='??1?$list@V%s@NPlayerGui@@V?$allocator@V%s@NPlayerGui@@@std@@@std@@QAE@XZ'
T={'00443e20':t_renderer(),'0043a570':t_gui(),'00444f20':t_delete(),
'004405d0':t_list('004405d0',ST,B%(ST,ST),'the destructor of the base of std::list<NPlayerGui::CScriptScreenText>','texts'),'00440650':t_list('00440650',SM,B%(SM,SM),'the destructor of the base of std::list<NPlayerGui::CScreenMessage>','messages'),
'00440cb0':t_list('00440cb0',ST,LI%(ST,ST),'std::list<NPlayerGui::CScriptScreenText>::~list','texts'),'00440d40':t_list('00440d40',SM,LI%(SM,SM),'std::list<NPlayerGui::CScreenMessage>::~list','messages')}
if __name__=='__main__':
    for a,t in T.items():
        f,P=info(a); o=K+'st/rebuild/tests/'+f; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w').write(t.replace('@PASS@',P))
        r=subprocess.run(['python3',os.environ['KEEP']+'/runtest.py',K+'o/new.obj',o,P,K+'w'],capture_output=True,text=True); print(a,(r.stdout+r.stderr)[:900])
