"""tests.py : (tree root) tests that run the rows' own code, for the rows whose test only printed PASS or modelled a class the row no longer has"""
import glob
def t_(a): g=glob.glob('rebuild/tests/00/c?/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
def s_(a): g=glob.glob('rebuild/src/compiled/00/c?/*_%s.cpp'%a); return '#include "../%s"\n'%g[0][len('rebuild/'):]
MAIN='''int main()
{
    int step = Check();
    if (step) { std::printf("%s_TEST FAIL step %%d\\n", step); return 1; }
    std::printf("%s_TEST PASS\\n");
    return 0;
}
'''
def T(a,what,body,pre='',src=None): return '// Behaviour test for 0x%s: %s\n#include <cstdio>\n#include <cstdlib>\n#include <cstring>\n'%(a.upper(),what)+pre+s_(src or a)+body+MAIN%(a,a)
SL='''int CLS::IsArray() { return 0; }  int CLS::IsTree() { return 0; }  void CLS::MorphToArray(void*) { }  void CLS::MorphToTree(void*) { }  RESERVE
void CLS::Add(void*, void*) { }  void CLS::Remove(void*, void*) { }  void* CLS::Find(void*, const void*) { return 0; }  void* CLS::FindByKey(void*, const void*) { return 0; }
void* CLS::GetItemByIndex(long) { return 0; }  long CLS::GetCount() { return 0; }  void* CLS::GetFirst() { return 0; }  void* CLS::GetLast() { return 0; }  void CLS::ForEach(void*) { }
'''
def slots(c,res='void CLS::Reserve(long) { }'): return SL.replace('RESERVE',res).replace('CLS',c)
LOG='''static int g_nBreaks = 0, g_nLines = 0; static char g_szLine[256]; static char g_szSent[256];
static char g_nil[1] = { 0 }; char* _afxPchNil = g_nil;
static void __fastcall Sink(const char* message) { ++g_nLines; std::strcpy(g_szSent, message); }
PFNASSERTHOOK g_pfnAssertHook = Sink;
CDebugBreak::CDebugBreak() { ++g_nBreaks; }
CString::~CString() { }
CString& __fastcall CString::operator<<(const char* text) { std::strcat(g_szLine, text); m_pchData = g_szLine; return *this; }
CString& __fastcall CString::operator<<(long value) { std::sprintf(g_szLine + std::strlen(g_szLine), "%ld", value); m_pchData = g_szLine; return *this; }
'''
HEAP='''static bool g_bNoMemory = false; static unsigned int g_nSize = 0; static void* g_freed[8]; static int g_nFreed = 0;
void* __cdecl operator new(unsigned int size) { g_nSize = size; return g_bNoMemory ? 0 : std::malloc(size); }
void __cdecl operator delete(void* block) { if (block && g_nFreed < 8) g_freed[g_nFreed++] = block; }        // records the block and keeps it, so it can be looked at
'''
def const(a,c,n,v): return T(a,'%s::%s answers %d and touches nothing.'%(c,n,v),'''static int Check()
{
    static unsigned char raw[64]; std::memset(raw, 0x5a, sizeof raw);
    int answer = reinterpret_cast<%s*>(raw + 8)->%s::%s();
    if (answer != %d) return 1;
    for (int i = 0; i < 64; ++i) if (raw[i] != 0x5a) return 2;
    return 0;
}
'''%(c,c,n,v))
def empty(a,c,n,arg): return T(a,'%s::%s does nothing.'%(c,n),'''static int Check()
{
    static unsigned char raw[64]; std::memset(raw, 0x5a, sizeof raw);
    long argument = 77;
    reinterpret_cast<%s*>(raw + 8)->%s::%s(%s);
    if (argument != 77) return 1;
    for (int i = 0; i < 64; ++i) if (raw[i] != 0x5a) return 2;
    return 0;
}
'''%(c,c,n,arg))
R,A='PKCTRRedblackTree','PKCTRArray'
FIELDS='static long* Raw(void* object) { return static_cast<long*>(object); }      // Entries is word 1, Capacity 2, Count 3\n'
O={
'00c18a40':const('00c18a40',R,'IsArray',0),'00c18a50':const('00c18a50',R,'IsTree',1),'00c18a60':empty('00c18a60',R,'MorphToTree','&argument'),'00c18a70':empty('00c18a70',R,'Reserve','argument'),
'00c32130':const('00c32130',A,'IsArray',1),'00c32140':const('00c32140',A,'IsTree',0),'00c32150':empty('00c32150',A,'MorphToArray','&argument'),
'00c325e0':T('00c325e0','PKCTRArray::GetCount answers the word at +0x0C.','''static int Check()
{
    long raw[8] = { 1, 2, 3, 41, 5, 6, 7, 8 };
    if (reinterpret_cast<PKCTRArray*>(raw)->PKCTRArray::GetCount() != 41 || raw[3] != 41) return 1;
    raw[3] = 0;
    if (reinterpret_cast<PKCTRArray*>(raw)->PKCTRArray::GetCount() != 0) return 2;
    if (raw[0] != 1 || raw[1] != 2 || raw[2] != 3 || raw[4] != 5) return 3;
    return 0;
}
'''),
'00c32b80':T('00c32b80','PKCTRArray::Reserve grows the array by what is missing, and only then; the compare is unsigned.','''static int g_nCalls = 0; static unsigned long g_nExtra = 0;
void PKCTRArray::ResizeAllocation(unsigned long extra) { ++g_nCalls; g_nExtra = extra; }
static int Check()
{
    long raw[4] = { 0, 0, 100, 60 };
    PKCTRArray* array = reinterpret_cast<PKCTRArray*>(raw);
    array->PKCTRArray::Reserve(40); array->PKCTRArray::Reserve(100);
    if (g_nCalls) return 1;
    array->PKCTRArray::Reserve(130);
    if (g_nCalls != 1 || g_nExtra != 30) return 2;
    array->PKCTRArray::Reserve(-1);
    if (g_nCalls != 2 || g_nExtra != 0xffffffffUL - 100) return 3;
    if (raw[2] != 100 || raw[3] != 60) return 4;
    return 0;
}
'''),
'00c32ba0':T('00c32ba0','PKCTRArray::PKCTRArray clears its three fields, then makes room for the capacity it is given.',FIELDS+'''static int g_nCalls = 0; static long g_nRoom = 0, g_nBefore = 0;
'''+slots(A,'void CLS::Reserve(long count) { ++g_nCalls; g_nRoom = count; g_nBefore = (Entries != 0) + Capacity + Count; Capacity = count; }')+'''PKCTRArray::~PKCTRArray() { }
static int Check()
{
    static long raw[6]; std::memset(raw, 0x5a, sizeof raw);
    PKCTRArray* array = new (raw) PKCTRArray(12);
    if (g_nCalls != 1 || g_nRoom != 12) return 1;
    if (g_nBefore != 0) return 2;
    if (Raw(array)[1] != 0 || Raw(array)[2] != 12 || Raw(array)[3] != 0) return 3;
    if (raw[4] != 0x5a5a5a5a) return 4;
    return 0;
}
''',pre='#include <new>\n'),
'00c194f0':T('00c194f0','PKCTRRedblackTree::PKCTRRedblackTree is empty, on the allocator it is given or on one of its own; without memory for that it logs one line and breaks.',HEAP+LOG+slots(R)+'''PKCTRRedblackTree::~PKCTRRedblackTree() { }
void PKCTRAllocator::Free(void*) { }  void* PKCTRAllocator::Allocate() { return 0; }
static int Empty(PKCTRRedblackTree& t) { return t.Root == &t.Sentinel && t.LastFound == 0 && t.Sentinel.Left == &t.Sentinel && t.Sentinel.Right == &t.Sentinel && t.Sentinel.Parent == 0 && t.Sentinel.Colour == PKCTR_BLACK && t.Sentinel.Key == 0; }
static int Check()
{
    PKCTRAllocator shared;
    PKCTRRedblackTree a(&shared);
    if (a.PAllocator != &shared || a.POwnedAllocator != 0 || g_nSize != 0 || !Empty(a)) return 1;
    PKCTRRedblackTree b(0);
    if (b.POwnedAllocator == 0 || b.PAllocator != b.POwnedAllocator || g_nSize != 4 || !Empty(b)) return 2;
    if (g_nBreaks || g_nLines) return 3;
    g_bNoMemory = true;
    PKCTRRedblackTree c(0);
    if (c.PAllocator != 0 || c.POwnedAllocator != 0 || g_nBreaks != 1 || g_nLines != 1 || !Empty(c)) return 4;
    if (std::strcmp(g_szSent, ".\\\\PKCTRRedblackTree.cpp(35) : Error: EMEM\\n")) return 5;
    return 0;
}
''')}
DT=HEAP+LOG+FIELDS+slots(A)+'PKCTRArray::PKCTRArray(unsigned int) : Entries((void**)std::malloc(16)), Capacity(4), Count(0) { }      // the real one is 0x00C32BA0\n'
PRE='#define FABLE_RETAIL_PKCTRARRAY_CTOR\n'
O['00c32bf0']=T('00c32bf0','PKCTRArray::~PKCTRArray frees the entries once and clears the pointer; items still in it are one logged line and a break.',DT+'''static int Check()
{
    PKCTRArray* a = new PKCTRArray(4); void* entries = (void*)Raw(a)[1];
    a->PKCTRArray::~PKCTRArray();
    if (g_nFreed != 1 || g_freed[0] != entries || Raw(a)[1] != 0) return 1;
    if (g_nLines || g_nBreaks) return 2;
    a = new PKCTRArray(4); entries = (void*)Raw(a)[1]; Raw(a)[3] = 2;
    a->PKCTRArray::~PKCTRArray();
    if (g_nLines != 1 || g_nBreaks != 1 || g_nFreed != 2 || g_freed[1] != entries) return 3;
    if (std::strcmp(g_szSent, ".\\\\PKCTRArray.cpp(59) : Error: this array collection still has items in it!\\n")) return 4;
    a = new PKCTRArray(4); Raw(a)[1] = 0;
    a->PKCTRArray::~PKCTRArray();
    if (g_nFreed != 2 || g_nLines != 1) return 5;
    return 0;
}
''',pre=PRE)
O['00c32f10']=T('00c32f10','slot 14 of PKCTRArray: the destructor always runs, the object is freed only when bit 0 of the flags is set.',DT+'''static int Check()
{
    PKCTRArray* a = new PKCTRArray(4); void* entries = (void*)Raw(a)[1];
    PKCContainer_00c17b70* asBase = a;
    asBase->~PKCContainer_00c17b70();                                  // through slot 14 with flags 0
    if (g_nFreed != 1 || g_freed[0] != entries || Raw(a)[1] != 0) return 1;
    a = new PKCTRArray(4); entries = (void*)Raw(a)[1]; asBase = a;
    delete asBase;                                                     // through slot 14 with flags 1
    if (g_nFreed != 3 || g_freed[1] != entries || g_freed[2] != a) return 2;
    return 0;
}
''',pre=PRE,src='00c32bf0')
PAT={a:'PASS_'+a for a in '00c18a40 00c18a50 00c18a60 00c18a70 00c32130 00c32140 00c32150 00c325e0 00c32f10'.split()}; PAT['00c32b80']='PASS_00c32b80'      # the PassPattern of their catalogue lines
for a,p in PAT.items(): assert O[a].count('"%s_TEST PASS'%a)==1; O[a]=O[a].replace('%s_TEST PASS'%a,p)
def main():
    for a,t in O.items(): open(t_(a),'w',newline='').write(t)
if __name__=='__main__': main()
