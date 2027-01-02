"""tests.py : the behaviour tests of C_NAMES2_2, each run on the row's own object"""
from src import LEAF
def alt(s,f): return '#pragma comment(linker, "/alternatename:%s=%s")\n'%(s,f)
def end(a): return '''    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''%(a,a)
REG='static jmp_buf g_before, g_after;\nstatic bool Kept() { return !memcmp(g_before, g_after, 20); }   // ebp, ebx, edi, esi and esp of the caller\n'
def top(a,what,exp): return '// Behaviour test of 0x%s, %s, run on the row\'s own object.\n'%(a.upper(),what)+''.join('// %s\n'%l for l in exp.strip().split('\n'))+'#include <cstdio>\n#include <cstring>\n#include <setjmp.h>\n'
LOG=REG+'static int g_fails; static char g_log[4000];\nstatic void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }\n'
LEVEL='setjmp(g_before); %s setjmp(g_after); if (!Kept()) Log("registers ");'
def destroy(a,what,words,kind):
    deleting=kind=='G'
    return top(a,what,'''Expected from the code of Fable.exe: the strings at +0x08, +0x04 and +0x00 are destroyed, in this order; nothing else of the record is touched.'''+('''
Then the record is freed when bit 0 of the flags is set, and only then. The record is returned.''' if deleting else ''))+LOG+'''static unsigned long g_words[%d];
extern "C" void __fastcall StubString(void* p) { char s[20]; sprintf(s, "%%d ", (int)((char*)p - (char*)&g_words[1])); Log(s); }
void __cdecl operator delete(void* p) { Log(p == &g_words[1] ? "free " : "free-wrong "); }
'''%(words+2)+alt('??1CCharString@@QAE@XZ','@StubString@4')+('extern "C" void* __fastcall Function(void* self, int, unsigned int flags);\n'+alt('@Function@12',LEAF[a]) if deleting else 'extern "C" void __fastcall Function(void* self);\n'+alt('@Function@4',LEAF[a]))+'''int main()
{
    for (unsigned int i = 0; i < %d; ++i) {
        unsigned long before[%d]; memset(g_words, 0x5A + i, sizeof g_words); memcpy(before, g_words, sizeof before); g_log[0] = 0;
        '''%(6 if deleting else 2,words+2)+LEVEL%('static const unsigned int flags[6] = { 0, 1, 2, 3, 0xFFFFFFFE, 0x101 }; void* result = Function(&g_words[1], 0, flags[i]);' if deleting else 'Function(&g_words[1]);')+'''
        if (strcmp(g_log, %s) || memcmp(before, g_words, sizeof before)%s) { ++g_fails; printf("run %%u: %%s\\n", i, g_log); }
    }
'''%('i & 1 ? "8 4 0 free " : "8 4 0 "' if deleting else '"8 4 0 "',' || result != &g_words[1]' if deleting else '')+end(a)
def pair(a):
    return top(a,'the constructor of pair<CIntelligentPointer<CThing>, CTCBase*>','''Expected from the code of Fable.exe: the base constructor of the first member, then the vtable of CIntelligentPointer<CThing>, then the item of the source goes into it; also a null item.
Then the second member. The sources stay. The pair is returned.''')+LOG+'''struct Pointer { const void* Table; void* Data; };
struct Pair { Pointer First; void* Second; };
static Pair g_new[3]; static Pointer g_source; static void* g_second; static int g_item; static void* g_give; extern "C" const void* const Vtable[1];
extern "C" void* __fastcall StubBase(Pointer* p) { Log(p == &g_new[1].First ? "base " : "base-wrong "); p->Table = &g_fails; p->Data = 0; return p; }
extern "C" void* __fastcall StubGet(const Pointer* p) { Log(p == &g_source ? "get " : "get-wrong "); if (g_new[1].First.Table != Vtable) Log("vtable-late "); return g_give; }
extern "C" void __fastcall StubSet(Pointer* p, int, void* item) { Log(p == &g_new[1].First ? "set " : "set-wrong "); p->Data = item; g_second = &g_item; }   // the second member is read after this
extern "C" void __fastcall StubEnd(Pointer*) { Log("destructor "); }
'''+alt('??0CBaseIntelligentPointer@@QAE@XZ','@StubBase@4')+alt('?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ','@StubGet@4')+alt('?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z','@StubSet@12')+alt('??1CBaseIntelligentPointer@@UAE@XZ','@StubEnd@4')+alt('_Vtable','??_7?$CIntelligentPointer@VCThing@@@@6B@')+'''extern "C" void* __fastcall Function(Pair* self, int, Pointer* source, void** second);
'''+alt('@Function@16',LEAF[a])+'''int main()
{
    for (int run = 0; run < 2; ++run) {
        memset(g_new, 0x5A, sizeof g_new); g_source.Table = &g_item; g_source.Data = &g_log; g_second = 0; g_give = run ? 0 : &g_source; g_log[0] = 0;
        '''+LEVEL%'void* result = Function(&g_new[1], 0, &g_source, &g_second);'+'''
        if (strcmp(g_log, "base get set ") || result != &g_new[1] || g_new[1].First.Table != Vtable || g_new[1].First.Data != g_give || g_new[1].Second != &g_item || g_second != &g_item || g_source.Table != &g_item || g_source.Data != &g_log
            || g_new[0].Second != (void*)0x5A5A5A5A || g_new[2].First.Table != (void*)0x5A5A5A5A) { ++g_fails; printf("run %d: %s\\n", run, g_log); }
    }
'''+end(a)
def soundset(a,what,n):
    call={1:'Function(&g_set[1])',2:'Function(&g_set[1], (void*)junk)',3:'Function(&g_set[1], (void*)junk, (void*)~junk)'}[n]; arg={1:'void* self',2:'void* result, void*',3:'void* result, void*, void* tag'}[n]
    return top(a,what,'''Expected from the code of Fable.exe: Played is false (one byte, the three behind it stay), Sound is made from the empty text with the length -1, after that Handle is 0xFFFFFFFF.
The place is returned.'''+('' if n==1 else ''' The '''+('pointer is not read.' if n==2 else 'pointer and the tag are not read.')))+LOG+'''struct Set { unsigned char Played, Behind[3]; void* Sound; unsigned long Handle; };
static Set g_set[3];
extern "C" void* __fastcall StubText(void* p, int, const char* text, long length)
{
    Log(p == &g_set[1].Sound && text && !*text && length == -1 && g_set[1].Played == 0 && g_set[1].Handle == 0x5A5A5A5A ? "text " : "text-wrong "); *(void**)p = &g_log; return p;
}
extern "C" void __fastcall StubEnd(void*) { Log("destructor "); }
'''+alt('??0CCharString@@QAE@PBDJ@Z','@StubText@16')+alt('??1CCharString@@QAE@XZ','@StubEnd@4')+'''extern "C" void* __fastcall Function(%s);
'''%arg+alt('@Function@%d'%(4*n),LEAF[a])+'''int main()
{
    for (unsigned long junk = 0; junk < 3; ++junk) {
        memset(g_set, 0x5A, sizeof g_set); g_log[0] = 0;
        '''+LEVEL%('void* result = %s;'%call)+'''
        if (strcmp(g_log, "text ") || result != &g_set[1] || g_set[1].Played != 0 || g_set[1].Behind[0] != 0x5A || g_set[1].Behind[1] != 0x5A || g_set[1].Behind[2] != 0x5A || g_set[1].Sound != &g_log || g_set[1].Handle != 0xFFFFFFFF
            || g_set[0].Handle != 0x5A5A5A5A || g_set[2].Played != 0x5A) { ++g_fails; printf("run %lu: %s\\n", junk, g_log); }
    }
'''+end(a)
MODEL='''// STLport's choice: the calls in their order and the result
static int Model(const int* rank, char* log)
{
    log[0] = 0;
#define LESS(x, y) (strcat(log, #x "<" #y " "), rank[x] < rank[y])
    if (LESS(0, 1)) return LESS(1, 2) ? 1 : LESS(0, 2) ? 2 : 0;
    return LESS(0, 2) ? 0 : LESS(1, 2) ? 2 : 1;
#undef LESS
}
'''
MEXP='''Expected from the code of Fable.exe: with a < b it is b when b < c, else c when a < c, else a. Otherwise a when a < c, else c when b < c, else b. The comparisons come in this order and no
other is made. The address of the chosen element is returned. All 27 orders of three elements are run.'''
def median(a,what,size,functor):
    return top(a,what,MEXP+('\nThe comparator is an empty class, passed by value: every call gets the address of its stack place.' if functor else ''))+LOG+'''static char g_elements[3][%d]; static int g_rank[3];
'''%size+MODEL+'''static int Index(const void* p) { for (int i = 0; i < 3; ++i) if (p == g_elements[i]) return i; return 9; }
static bool Less(const void* a, const void* b) { char s[20]; int i = Index(a), j = Index(b); sprintf(s, "%d<%d ", i, j); Log(s); return i < 3 && j < 3 && g_rank[i] < g_rank[j]; }
'''+('''extern "C" bool __fastcall StubLess(const unsigned long* self, int, const void* a, const void* b) { if (*self != 0x77A55A77) Log("comparator-wrong "); return Less(a, b); }
'''+alt('??RCTestQuestNameCompare@@QBE_NABVCTestQuest@@0@Z','@StubLess@16')+'''extern "C" const void* __fastcall Function(const void* a, const void* b, const void* c, unsigned long compare);
''' if functor else '''static bool __fastcall Compare(const void* a, const void* b) { return Less(a, b); }
extern "C" const void* __fastcall Function(const void* a, const void* b, const void* c, bool (__fastcall* compare)(const void*, const void*));
''')+alt('@Function@16',LEAF[a])+'''int main()
{
    for (int run = 0; run < 27; ++run) {
        char want[40]; g_rank[0] = run % 3; g_rank[1] = run / 3 % 3; g_rank[2] = run / 9; int chosen = Model(g_rank, want); g_log[0] = 0;
        '''+LEVEL%('const void* result = Function(g_elements[0], g_elements[1], g_elements[2], %s);'%('0x77A55A77' if functor else 'Compare'))+'''
        if (strcmp(g_log, want) || Index(result) != chosen) { ++g_fails; printf("run %d: %s, chosen %d\\n", run, g_log, Index(result)); }
    }
'''+end(a)
def widemedian(a):
    return top(a,'std::__median of three wide strings under CCaseInsensitiveStringCompare',MEXP.replace('All 27 orders of three elements are run.','''Each comparison
takes the text of the second string first and compares without regard to case. All 125 choices of three out of five texts are run.'''))+'''#include <wchar.h>
'''+LOG+'''struct String { const wchar_t* Text; };
static String g_strings[3]; static const wchar_t* const g_texts[5] = { L"", L"Beta", L"alpha", L"ALPHA", L"beta1" }; static const int g_ranks[5] = { 0, 2, 1, 1, 3 };
'''+MODEL+'''extern "C" const wchar_t* __fastcall StubText(const String* s) { char t[10]; sprintf(t, "%d ", (int)(s - g_strings)); Log(t); return s->Text; }
'''+alt('?GetAsCharArray@CWideString@@QBEPBGXZ','@StubText@4')+'''extern "C" const String* __fastcall Function(const String* a, const String* b, const String* c, unsigned long compare);
'''+alt('@Function@16',LEAF[a])+'''int main()
{
    for (int run = 0; run < 125; ++run) {
        int which[3] = { run % 5, run / 5 % 5, run / 25 }, rank[3]; char calls[40], want[40]; for (int i = 0; i < 3; ++i) { g_strings[i].Text = g_texts[which[i]]; rank[i] = g_ranks[which[i]]; }
        int chosen = Model(rank, calls), n = 0; for (const char* p = calls; *p; p += 4) { want[n++] = p[2]; want[n++] = ' '; want[n++] = p[0]; want[n++] = ' '; } want[n] = 0; g_log[0] = 0;
        '''+LEVEL%'const String* result = Function(&g_strings[0], &g_strings[1], &g_strings[2], 0x77A55A77);'+'''
        if (strcmp(g_log, want) || result != &g_strings[chosen]) { ++g_fails; printf("run %d: %s, chosen %d\\n", run, g_log, (int)(result - g_strings)); }
    }
'''+end(a)
def introsort(a):
    return top(a,'std::__introsort_loop of wide strings under CCaseInsensitiveStringCompare','''Expected from the code of Fable.exe: while more than 16 strings are left: at depth 0 the whole rest goes to __partial_sort(first, last, last) and the loop ends. Otherwise the depth goes down, a copy of
the median of the first, the middle and the last string is given to __unguarded_partition, the part behind the cut is done by a call of the function itself with the lower depth, and the loop goes on
with the part before the cut. The four callees are stand-ins that write down their arguments; a model of the loop gives the expected list. Run for 0 to 70 strings, depths 0 to 4 and three ways to cut.''')+LOG.replace('4000','20000')+'''class CWideString { public: unsigned long Value; };
typedef CWideString String;
namespace NGameComponentHelpers { class CCaseInsensitiveStringCompare { public: unsigned char Tag; }; }
namespace std { template <class _Tp, class _Compare> const _Tp& __fastcall __median(const _Tp&, const _Tp&, const _Tp&, _Compare); }
static String g_strings[80]; static int g_way, g_cuts;
static void Logn(const char* text, const String* a, const String* b, const String* c) { char s[80]; sprintf(s, "%s %d %d %d|", text, (int)(a - g_strings), (int)(b - g_strings), c ? (int)(c - g_strings) : -1); Log(s); }
static void Compare(unsigned long compare) { if ((compare & 0xFF) != 0x77) Log("comparator-wrong|"); }
static int Cut(int first, int last) { int n = last - first; ++g_cuts; return first + (g_way == 0 ? n / 2 : g_way == 1 ? n - 1 - g_cuts % 3 : 1 + g_cuts % 20 % n); }
template <> const CWideString& __fastcall std::__median(const CWideString& a, const CWideString& b, const CWideString& c, NGameComponentHelpers::CCaseInsensitiveStringCompare compare) { Logn("median", &a, &b, &c); Compare(compare.Tag); return b; }
extern "C" String* __fastcall StubCopy(String* self, int, const String* other) { Logn("copy", other, other, 0); self->Value = other->Value; return self; }
extern "C" String* __fastcall StubPartition(String* first, String* last, String pivot, unsigned long compare) { Logn("partition", first, last, &g_strings[pivot.Value]); Compare(compare); return &g_strings[Cut((int)(first - g_strings), (int)(last - g_strings))]; }
extern "C" void __fastcall StubPartial(String* first, String* middle, String* last, String* type, unsigned long compare) { Logn("partial", first, middle, last); Compare(compare); if (type) Log("type-wrong|"); }
extern "C" void __fastcall StubEnd(String*) { Log("destructor|"); }
'''+alt('??0CWideString@@QAE@ABV0@@Z','@StubCopy@12')+alt('?__unguarded_partition@@YIPAVCWideString@@PAV1@0V1@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z','@StubPartition@16')+alt('?__partial_sort@@YIXPAVCWideString@@000VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z','@StubPartial@20')+alt('??1CWideString@@QAE@XZ','@StubEnd@4')+'''extern "C" void __fastcall Function(String* first, String* last, String* type, int depth, unsigned long compare);
'''+alt('@Function@20',LEAF[a])+'''static void Model(int first, int last, int depth)
{
    for (; last - first > 16; ) {
        if (!depth--) { Logn("partial", &g_strings[first], &g_strings[last], &g_strings[last]); return; }
        int middle = first + (last - first) / 2; Logn("median", &g_strings[first], &g_strings[middle], &g_strings[last - 1]); Logn("copy", &g_strings[middle], &g_strings[middle], 0); Logn("partition", &g_strings[first], &g_strings[last], &g_strings[middle]);
        int cut = Cut(first, last); Model(cut, last, depth); last = cut;
    }
}
int main()
{
    static char want[sizeof g_log]; for (int i = 0; i < 80; ++i) g_strings[i].Value = i;
    for (int run = 0; run < 71 * 5 * 3; ++run) {
        int count = run % 71, depth = run / 71 % 5; g_way = run / 355; g_cuts = 0; g_log[0] = 0; Model(3, 3 + count, depth); strcpy(want, g_log); g_cuts = 0; g_log[0] = 0;
        '''+LEVEL%'Function(&g_strings[3], &g_strings[3 + count], 0, depth, 0x77A55A77);'+'''
        if (strcmp(g_log, want)) { if (++g_fails < 4) printf("count %d, depth %d, way %d: %.300s, not %.300s\\n", count, depth, g_way, g_log, want); }
    }
'''+end(a)
def tests():
    return {'004b77a0':destroy('004b77a0',"the deleting destructor of pair<CCharString, CRuntimeQuestPersistence::CPersistInfo>",3,'G'),'006fb730':destroy('006fb730','the deleting destructor of pair<CCharString, CSymbolMap::CSymbolInfo>',4,'G'),
    '004b86b0':destroy('004b86b0','std::_Destroy of pair<CCharString, CRuntimeQuestPersistence::CPersistInfo>',3,'D'),'004cbb80':pair('004cbb80'),
    '00765cc0':soundset('00765cc0','the constructor of CObjectAugmentationSoundSet',1),'00768fa0':soundset('00768fa0','std::__default_constructed<CObjectAugmentationSoundSet>',2),'007688e0':soundset('007688e0','std::__default_constructed_aux<CObjectAugmentationSoundSet>',3),
    '00623c10':median('00623c10','std::__median of three test quests under CTestQuestNameCompare',0x1c,True),'00a45a10':median('00a45a10','std::__median of three C3DSkeletalBoneMorph with a comparison function',20,False),'00ad0750':median('00ad0750','std::__median of three COptimisedVertex::CGroup with a comparison function',8,False),
    '00496ee0':widemedian('00496ee0'),'00497740':introsort('00497740')}
