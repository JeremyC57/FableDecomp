"""tests.py : (tree root) the tests of the five homes; each includes the row's own source"""
import glob
def t_(a): g=glob.glob('rebuild/tests/00/c1/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
def s_(a): g=glob.glob('rebuild/src/compiled/00/c1/*_%s.cpp'%a); return '#include "../%s"\n'%g[0][len('rebuild/'):]
SL='''int CLS::IsArray() { return 0; }  int CLS::IsTree() { return 0; }  void CLS::MorphToArray(void*) { }  void CLS::MorphToTree(void*) { }  void CLS::Reserve(long) { }
void CLS::Add(void*, void*) { }  void CLS::Remove(void*, void*) { }  void* CLS::Find(void*, const void*) { return 0; }  void* CLS::FindByKey(void*, const void*) { return 0; }
void* CLS::GetItemByIndex(long) { return 0; }  long CLS::GetCount() { return 0; }  void* CLS::GetFirst() { return 0; }  void* CLS::GetLast() { return 0; }  void CLS::ForEach(void*) { }
'''
HEAP='''static void* g_freed[8]; static int g_nFreed = 0;
void* __cdecl operator new(unsigned int size) { return std::malloc(size); }
void __cdecl operator delete(void* block) { if (block && g_nFreed < 8) g_freed[g_nFreed++] = block; }        // records the block and keeps it, so it can be looked at
'''
KIND='''struct CRecorder : PKCContainer_00c17b70 {                // a container that counts its own end
    virtual int IsArray() { return 0; } virtual int IsTree() { return 0; } virtual void MorphToArray(void*) { } virtual void MorphToTree(void*) { } virtual void Reserve(long) { }
    virtual void Add(void*, void*) { } virtual void Remove(void*, void*) { } virtual void* Find(void*, const void*) { return 0; } virtual void* FindByKey(void*, const void*) { return 0; }
    virtual void* GetItemByIndex(long) { return 0; } virtual long GetCount() { return 0; } virtual void* GetFirst() { return 0; } virtual void* GetLast() { return 0; } virtual void ForEach(void*) { }
    virtual ~CRecorder() { ++g_nEnded; }
    static int g_nEnded;
};
int CRecorder::g_nEnded = 0;
static void** TableOf(void* object) { return *(void***)object; }
'''
MAIN='''int main()
{
    int step = Check();
    if (step) { std::printf("%s_TEST FAIL step %%d\\n", step); return 1; }
    std::printf("%s_TEST PASS\\n");
    return 0;
}
'''
def text(a,intro,body): return '// Behaviour test for %s\n#include <cstdio>\n#include <cstdlib>\n'%intro+s_('00c17b10')+HEAP+body+MAIN%(a,a)
M=SL.replace('CLS','PKCTRMorphable')
MC='PKCTRMorphable::PKCTRMorphable(long) : Implementation(0) { }      // the real one is 0x00C185B0\n'
T={
'00c17b10':text('00c17b10','0x00C17B10 PKCTRMorphable::~PKCTRMorphable: the container it holds is destroyed and freed once, the pointer is cleared, and nothing happens without one.',M+MC+KIND+'''static int Check()
{
    PKCTRMorphable* m = new PKCTRMorphable(0);
    CRecorder* r = new CRecorder;
    m->Implementation = r;
    m->PKCTRMorphable::~PKCTRMorphable();
    if (CRecorder::g_nEnded != 1) return 1;
    if (g_nFreed != 1 || g_freed[0] != r) return 2;
    if (m->Implementation != 0) return 3;
    PKCTRMorphable* empty = new PKCTRMorphable(0);
    empty->PKCTRMorphable::~PKCTRMorphable();
    if (CRecorder::g_nEnded != 1 || g_nFreed != 1) return 4;
    return 0;
}
'''),
'00c18a20':text('00c18a20','0x00C18A20, slot 14 of PKCTRMorphable: the destructor always runs, the object is freed only when bit 0 of the flags is set.',M+MC+KIND+'''static int Check()
{
    PKCTRMorphable* m = new PKCTRMorphable(0);
    CRecorder* r = new CRecorder;
    m->Implementation = r;
    PKCContainer_00c17b70* asBase = m;
    asBase->~PKCContainer_00c17b70();                                  // through slot 14 with flags 0
    if (CRecorder::g_nEnded != 1 || m->Implementation != 0) return 1;
    if (g_nFreed != 1 || g_freed[0] != r) return 2;                    // the container only, not the object
    PKCTRMorphable* n = new PKCTRMorphable(0);
    CRecorder* q = new CRecorder;
    n->Implementation = q;
    asBase = n;
    delete asBase;                                                     // through slot 14 with flags 1
    if (CRecorder::g_nEnded != 2 || n->Implementation != 0) return 3;
    if (g_nFreed != 3 || g_freed[1] != q || g_freed[2] != n) return 4;
    return 0;
}
'''),
'00c17ad0':text('00c17ad0','0x00C17AD0 PKCContainer_00c17b70::~PKCContainer_00c17b70: it puts the interface\'s own table into the object and does nothing else.',M+MC+KIND+'''static int Check()
{
    CRecorder* r = new CRecorder;
    long* after = (long*)std::malloc(8); after[0] = 0; after[1] = 1234;
    void** own = TableOf(r);
    r->PKCContainer_00c17b70::~PKCContainer_00c17b70();
    void** base = TableOf(r);
    if (base == own) return 1;
    for (int i = 1; i < 14; ++i) if (base[i] != base[0]) return 2;     // slots 0 to 13 are one function, _purecall
    if (base[14] == base[0]) return 3;                                 // slot 14 is the deleting destructor
    if (CRecorder::g_nEnded != 0 || g_nFreed != 0) return 4;
    if (after[1] != 1234) return 5;
    return 0;
}
'''),
'00c17af0':text('00c17af0','0x00C17AF0, slot 14 of the interface\'s own table: the object gets that table, and is freed only when bit 0 of the flags is set.',M+MC+KIND+'''static int Check()
{
    CRecorder* r = new CRecorder;
    r->PKCContainer_00c17b70::~PKCContainer_00c17b70();                // the object has the interface's table now
    void** base = TableOf(r);
    PKCContainer_00c17b70* asBase = r;
    asBase->~PKCContainer_00c17b70();                                  // its slot 14 with flags 0
    if (g_nFreed != 0 || TableOf(r) != base) return 1;
    delete asBase;                                                     // its slot 14 with flags 1
    if (g_nFreed != 1 || g_freed[0] != r) return 2;
    if (CRecorder::g_nEnded != 0 || TableOf(r) != base) return 3;
    return 0;
}
''')}
CT='''// Behaviour test for 0x00C185B0 PKCTRMorphable::PKCTRMorphable: mode 1 makes a tree, mode 0 an array, each from the argument 0; without memory it logs one line and breaks.
#include <cstdio>
#include <cstdlib>
#include <cstring>
'''+s_('00c185b0')+'''static bool g_bNoMemory = false; static unsigned int g_nSize = 0; static int g_nTrees = 0, g_nArrays = 0, g_nBreaks = 0, g_nLines = 0; static char g_szLine[256]; static char g_szSent[256];
void* __cdecl operator new(unsigned int size) { g_nSize = size; return g_bNoMemory ? 0 : std::malloc(size); }
void __cdecl operator delete(void* block) { std::free(block); }
static char g_nil[1] = { 0 }; char* _afxPchNil = g_nil;
static void __fastcall Sink(const char* message) { ++g_nLines; std::strcpy(g_szSent, message); }
PFNASSERTHOOK g_pfnAssertHook = Sink;
CDebugBreak::CDebugBreak() { ++g_nBreaks; }
CString::~CString() { }
CString& __fastcall CString::operator<<(const char* text) { std::strcat(g_szLine, text); m_pchData = g_szLine; return *this; }
CString& __fastcall CString::operator<<(long value) { std::sprintf(g_szLine + std::strlen(g_szLine), "%ld", value); m_pchData = g_szLine; return *this; }
'''+M+'PKCTRMorphable::~PKCTRMorphable() { }\n'+SL.replace('CLS','PKCTRRedblackTree')+'PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { if (allocator == 0) ++g_nTrees; }\nPKCTRRedblackTree::~PKCTRRedblackTree() { }\n'+SL.replace('CLS','PKCTRArray')+'''PKCTRArray::PKCTRArray(unsigned int capacity) { if (capacity == 0) ++g_nArrays; }
PKCTRArray::~PKCTRArray() { }
static int Check()
{
    PKCTRMorphable tree(1);
    if (g_nTrees != 1 || g_nArrays != 0 || g_nSize != 40 || tree.Implementation == 0) return 1;
    PKCTRMorphable flat(0);
    if (g_nTrees != 1 || g_nArrays != 1 || g_nSize != 16 || flat.Implementation == 0) return 2;
    if (g_nBreaks || g_nLines) return 3;
    g_bNoMemory = true;
    PKCTRMorphable none(1);
    if (none.Implementation != 0 || g_nBreaks != 1 || g_nLines != 1) return 4;
    if (std::strcmp(g_szSent, ".\\\\PKCTRMorphable.cpp(12) : Error: EMEM\\n")) return 5;
    g_pfnAssertHook = 0;
    PKCTRMorphable quiet(0);
    if (quiet.Implementation != 0 || g_nBreaks != 2 || g_nLines != 1) return 6;
    if (g_nTrees != 1 || g_nArrays != 1) return 7;
    return 0;
}
'''+MAIN%('00c185b0','00c185b0')
T['00c185b0']=CT
PAT={a:'PASS_'+a for a in('00c17ad0','00c18a20')}      # the PassPattern of their catalogue lines
for a,p in PAT.items(): assert T[a].count('"%s_TEST PASS'%a)==1; T[a]=T[a].replace('%s_TEST PASS'%a,p)
def main():
    for a,t in T.items(): open(t_(a),'w',newline='').write(t)
if __name__=='__main__': main()
