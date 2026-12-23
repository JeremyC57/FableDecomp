import re
B='/opt/fable_lane/p9_b4/k_v5/'
W='unsigned long W[%d];'
CE='class CSkeletalMorphs { public: class CEntry { public: unsigned long W[2]; }; };'
# addr: kind, declarations, element type, words, what
R={
'0046eb9e':('A','class C2DVector { public: '+W%2+' };','C2DVector',2),
'00674030':('A','enum EExpressionType { EXPRESSION_0 };\nclass CExpressionSet { public: class CEntry { public: '+W%2+' }; };','std::pair<EExpressionType, CExpressionSet::CEntry>',3),
'00ae5a30':('A','class C3DVertexBlend2 { public: '+W%2+' };','C3DVertexBlend2',2),
'00470bf0':('O','class CDefString { public: '+W%1+' };','std::pair<unsigned long, CDefString>',2),
'004edd13':('O','class CPrizeScoreDef { public: '+W%12+' };','CPrizeScoreDef',12),
'0052a960':('O','struct ThingLList { '+W%2+' };','ThingLList',2),
'00755350':('O','class CAnimationEntry;','std::pair<float, const CAnimationEntry*>',2),
'0081c160':('O',CE,'CSkeletalMorphs::CEntry',2),
'00ae6a70':('O','class C3DQuad2 { public: '+W%2+' };','C3DQuad2',2),
'00720f40':('O',CE,'std::pair<CSkeletalMorphs::CEntry, float>',3),
'008f6bb0':('O','class CHeightMapCell { public: '+W%3+' };','CHeightMapCell',3),
'0098d240':('O','class C4DVector { public: '+W%4+' };','C4DVector',4),
'00710980':('P','','short',0),
'009e3330':('P','class CVertexBufferWin32;','CVertexBufferWin32*',1),
'00b43e10':('P','class CEngineMap;','CEngineMap*',1),
'00411db0':('F','class CActionInputControl { public: '+W%7+' };','CActionInputControl',7),
'00759290':('F','enum EBodyLocation { BODY_LOCATION_0 };\nclass CWoundMorphs { public: class CEntry { public: '+W%10+' }; };','std::pair<EBodyLocation, CWoundMorphs::CEntry>',11),
'004117c0':('O','class CActionInputControl { public: '+W%7+' };','CActionInputControl',7),
'0052b9d0':('F','',  'CThingTypeInfo',3),
'0047c140':('O','','CHeroLogBook::CHeroLogBookEntry',3),
}
STR='''// The string class of the element: declared as retail has it, defined here with a reference count.
static int g_live = 0;                       // references held by all strings
class %(S)s {
public:
    %(S)s(const %(S)s& other);
    ~%(S)s();
%(asg)s    unsigned long Data;
};
%(S)s::%(S)s(const %(S)s& other) : Data(other.Data) { ++g_live; }
%(S)s::~%(S)s() { --g_live; }
%(asgd)s'''
def gen(a):
    k,dec,T,n=R[a]; sp=' ' if T.endswith('>') else ''; tag='__true_type' if k=='P' else '__false_type'; strs={'0052b9d0':1,'0047c140':3}.get(a,0)
    if a=='0052b9d0': dec=STR%dict(S='CCharString',asg='    const CCharString& operator=(const CCharString& other);\n',asgd='const CCharString& CCharString::operator=(const CCharString& other) { Data = other.Data; return *this; }\n')+'class CThingTypeInfo { public: long DefType; unsigned long ThingTypeFlags; CCharString DefClassType; };'
    if a=='0047c140': dec=STR%dict(S='CWideString',asg='',asgd='')+'class CHeroLogBook { public: class CHeroLogBookEntry { public: CWideString Name, AbbreviatedName, Content; }; };'
    what={'A':'_M_allocate_and_copy(n, first, last): a block for n elements that holds copies of [first, last), and no block for n == 0',
      'O':'_M_insert_overflow(position, x, tag, n, atEnd): the block grows to size + max(size, n), the head, n copies of x and (unless atEnd) the tail go into it, the old block goes',
      'P':'_M_insert_overflow(position, x, tag, n, atEnd), the overload for plain data: the block grows to size + max(size, n), the head, n copies of x and (unless atEnd) the tail go into it, the old block is freed',
      'F':'_M_fill_insert(position, n, x): both branches inside the spare room, nothing for n == 0, x inside the vector, and the hand-over to _M_insert_overflow when there is no room'}[k]
    o=['// Behaviour test for 0x%s std::vector<%s%s>::%s.'%(a.upper(),T,sp,what),'// Links with the row\'s object: the member under test is declared only.','#include <stdio.h>','#include <stdlib.h>','#include <string.h>','']
    if dec: o+=dec.split('\n')
    o+=['namespace std {','struct %s { };'%tag]
    if 'std::pair' in T: o+=['template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };']
    o+=['template <class _Tp> class allocator;','template <class _Tp, class _Alloc = allocator<_Tp> > class vector {','public:','    _Tp* _M_start;','    _Tp* _M_finish;','    _Tp* _M_end_of_storage;']
    if k=='F': o+=['    void _M_fill_insert(_Tp* position, unsigned int n, const _Tp& x);']
    o+=['protected:']
    if k=='A': o+=['    template <class _It> _Tp* _M_allocate_and_copy(unsigned int n, _It first, _It last);']
    else: o+=['    void _M_insert_overflow(_Tp* position, const _Tp& x, const %s&, unsigned int n, bool atEnd);'%tag]
    if a=='004edd13': o+=['    void _M_clear();']
    o+=['};','}','typedef %s Element;'%T,'']
    words=n or 1; cell='unsigned short' if T=='short' else 'unsigned long'
    o+=['enum { WORDS = %d };'%words,'static void Fill(Element* p, unsigned int v)      // every word of an element depends on v','{','    for (int i = 0; i < WORDS; ++i) ((%s*)p)[i] = (%s)(v * 16 + i);'%(cell,cell),'}','static bool Is(const Element* p, unsigned int v)','{','    for (int i = 0; i < WORDS; ++i) if (((const %s*)p)[i] != (%s)(v * 16 + i)) return false;'%(cell,cell),'    return true;','}']
    if k in 'OP':
        fr=a!='004edd13'
        if fr: o+=['','static int g_hook = 0;                       // the run-time library frees blocks of its own before main','static int g_frees = 0;','static void* g_freed = 0;','extern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }']
        else: o+=['','// The two landed functions it calls: std::_Construct 0x004EAC30 and _M_clear 0x004EABC2.','static int g_frees = 0;','static void* g_freed = 0;','static int g_copies = 0;','namespace std {','template <class _T1, class _T2> void __fastcall _Construct(_T1* p, const _T2& value);','template <> void __fastcall _Construct(CPrizeScoreDef* p, const CPrizeScoreDef& value) { ++g_copies; memcpy(p, &value, sizeof(CPrizeScoreDef)); }','template <> void vector<CPrizeScoreDef, allocator<CPrizeScoreDef> >::_M_clear() { if (_M_start) { ++g_frees; g_freed = _M_start; } }','}']
        live='g_live = size * %d;'%strs if strs else ''
        o+=['','class CTestVector : public std::vector<Element> {','public:','    void Overflow(int pos, const Element& x, unsigned int n, bool atEnd) { _M_insert_overflow(_M_start + pos, x, std::%s(), n, atEnd); }'%tag,'};','',
        '// size elements 1, 2, 3 .., then n copies of 99 before element pos','static bool Run(int size, int pos, unsigned int n, bool atEnd)','{',
        '    static %s old[8 * WORDS];'%cell,'    %s one[WORDS];'%cell,'    CTestVector v;','    int i;','    v._M_start = size ? (Element*)old : 0;','    v._M_finish = v._M_start + size;','    v._M_end_of_storage = v._M_finish;',
        '    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);','    Fill((Element*)one, 99);']+(['    '+live] if live else [])+(['    g_copies = 0;'] if not fr else [])+['    g_frees = 0;']+(['    g_hook = 1;'] if fr else [])+['    v.Overflow(pos, *(Element*)one, n, atEnd);']+(['    g_hook = 0;'] if fr else [])+[
        '    const int total = atEnd ? pos + (int)n : size + (int)n;','    if (v._M_finish - v._M_start != total) return false;','    if (v._M_end_of_storage - v._M_start != size + (size < (int)n ? (int)n : size)) return false;',
        '    if (g_frees != (size ? 1 : 0) || (size && g_freed != old)) return false;']+(['    if (g_live != total * %d) return false;           // the old strings are released'%strs] if strs else [])+(['    if (g_copies != total) return false;'] if not fr else [])+[
        '    for (i = 0; i < total; ++i)','        if (!Is(v._M_start + i, i < pos ? i + 1 : i < pos + (int)n ? 99 : i - (int)n + 1)) return false;','    return true;','}','','int main()','{',
        '    if (!Run(0, 0, 1, true)) { printf("FAIL first element\\n"); return 1; }','    if (!Run(3, 3, 1, true)) { printf("FAIL push_back\\n"); return 1; }','    if (!Run(4, 1, 1, false)) { printf("FAIL one in the middle\\n"); return 1; }','    if (!Run(4, 2, 3, false)) { printf("FAIL three in the middle\\n"); return 1; }','    if (!Run(2, 0, 7, false)) { printf("FAIL more than size\\n"); return 1; }','    printf("%s_TEST PASS\\n");'%a,'    return 0;','}']
    elif k=='A':
        o+=['','class CTestVector : public std::vector<Element> {','public:','    Element* Copy(unsigned int n, const Element* first, const Element* last) { return _M_allocate_and_copy(n, first, last); }','};','','int main()','{','    static unsigned long src[4 * WORDS];','    const Element* first = (const Element*)src;','    CTestVector v;','    int i;','    for (i = 0; i < 4; ++i) Fill((Element*)src + i, i + 1);',
        '    Element* p = v.Copy(6, first, first + 4);','    if (p == 0 || p == first || _msize(p) < 6 * sizeof(Element)) { printf("FAIL block\\n"); return 1; }','    for (i = 0; i < 4; ++i) if (!Is(p + i, i + 1) || !Is(first + i, i + 1)) { printf("FAIL element %d\\n", i); return 1; }','    free(p);',
        '    p = v.Copy(1, first + 2, first + 3);','    if (!Is(p, 3)) { printf("FAIL one\\n"); return 1; }','    free(p);','    if (v.Copy(0, first, first) != 0) { printf("FAIL none\\n"); return 1; }','    printf("%s_TEST PASS\\n");'%a,'    return 0;','}']
        o.insert(5,'#include <malloc.h>')
    else:
        o+=['','// The landed growth path it calls; it only records the call here.','static int g_overflows = 0;','static Element* g_position;','static unsigned int g_n;','static bool g_atEnd;','namespace std {','template <> void vector<Element, allocator<Element> >::_M_insert_overflow(Element* position, const Element& x, const __false_type&, unsigned int n, bool atEnd)','{','    if (Is(&x, 99)) ++g_overflows;','    g_position = position; g_n = n; g_atEnd = atEnd;','}','}','',
        '// size elements 1, 2, 3 .. in a block for twelve, then n copies of 99 (or of element inside) before element pos','static bool Run(int size, int pos, unsigned int n, int inside)','{','    static unsigned long block[12 * WORDS];','    unsigned long one[WORDS];','    std::vector<Element> v;','    int i;','    memset(block, 0xEE, sizeof(block));','    v._M_start = (Element*)block;','    v._M_finish = v._M_start + size;','    v._M_end_of_storage = v._M_start + 12;','    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);','    Fill((Element*)one, 99);']+(['    g_live = size;'] if strs else [])+[
        '    v._M_fill_insert(v._M_start + pos, n, inside >= 0 ? v._M_start[inside] : *(Element*)one);','    const int total = size + (int)n;','    const int value = inside >= 0 ? inside + 1 : 99;','    if (v._M_start != (Element*)block || v._M_finish - v._M_start != total || v._M_end_of_storage - v._M_start != 12) return false;']+(['    if (g_live != total) return false;               // one string per element, the copy of x is gone'] if strs else [])+[
        '    for (i = 0; i < total; ++i)','        if (!Is(v._M_start + i, i < pos ? i + 1 : i < pos + (int)n ? value : i - (int)n + 1)) return false;','    for (i = total * WORDS; i < 12 * WORDS; ++i) if (block[i] != 0xEEEEEEEE) return false;','    return g_overflows == 0;','}','','int main()','{',
        '    if (!Run(5, 2, 0, -1)) { printf("FAIL none\\n"); return 1; }','    if (!Run(6, 1, 2, -1)) { printf("FAIL long tail\\n"); return 1; }','    if (!Run(5, 3, 2, -1)) { printf("FAIL equal tail\\n"); return 1; }','    if (!Run(5, 4, 4, -1)) { printf("FAIL short tail\\n"); return 1; }','    if (!Run(5, 5, 3, -1)) { printf("FAIL at the end\\n"); return 1; }','    if (!Run(6, 1, 2, 3)) { printf("FAIL x inside\\n"); return 1; }','    if (!Run(9, 0, 3, -1)) { printf("FAIL exact room\\n"); return 1; }',
        '','    static unsigned long full[3 * WORDS], one[WORDS];','    std::vector<Element> v;','    v._M_start = (Element*)full;','    v._M_finish = v._M_start + 2;','    v._M_end_of_storage = v._M_start + 3;','    Fill((Element*)one, 99);','    v._M_fill_insert(v._M_start + 1, 2, *(Element*)one);','    if (g_overflows != 1 || g_position != v._M_start + 1 || g_n != 2 || g_atEnd || v._M_finish != v._M_start + 2) { printf("FAIL no room\\n"); return 1; }','    printf("%s_TEST PASS\\n");'%a,'    return 0;','}']
    return '\n'.join(o)+'\n'

CI='class CActionInputControl { public: unsigned long W[7]; };'
TI=STR%dict(S='CCharString',asg='    const CCharString& operator=(const CCharString& other);\n',asgd='const CCharString& CCharString::operator=(const CCharString& other) { Data = other.Data; return *this; }\n')+'class CThingTypeInfo { public: long DefType; unsigned long ThingTypeFlags; CCharString DefClassType; };'
WM='enum EBodyLocation { BODY_LOCATION_0 };\nclass CWoundMorphs { public: class CEntry { public: unsigned long W[10]; }; };'
H={'0040ff80':('uc',CI,'CActionInputControl',7),'00527bb0':('uc',TI,'CThingTypeInfo',3),'0040eac0':('uf',CI,'CActionInputControl',7),'00526e40':('uf',TI,'CThingTypeInfo',3),'0040e9a0':('fi',CI,'CActionInputControl',7),'00527c10':('fi',TI,'CThingTypeInfo',3),'00758220':('fi',WM,'std::pair<EBodyLocation, CWoundMorphs::CEntry>',11),'00526fe0':('cb',TI,'CThingTypeInfo',3)}
K={'uc':('__uninitialized_copy(first, last, result, tag): copies [first, last) into raw storage and returns the end','struct __false_type { };\ntemplate <class _I, class _O> _O __fastcall __uninitialized_copy(_I first, _I last, _O result, const __false_type&);'),
'uf':('__uninitialized_fill_n(first, n, x, tag): n copies of x in raw storage, returns the end','struct __false_type { };\ntemplate <class _I, class _S, class _T> _I __fastcall __uninitialized_fill_n(_I first, _S n, const _T& x, const __false_type&);'),
'fi':('fill(first, last, x): x assigned to every element of [first, last)','template <class _I, class _T> void __fastcall fill(_I first, _I last, const _T& x);'),
'cb':('__copy_backward(first, last, result, tag, 0): the range ends at result, overlapping ranges included; returns the first element written','struct random_access_iterator_tag { };\ntemplate <class _I, class _O, class _D> _O __fastcall __copy_backward(_I first, _I last, _O result, const random_access_iterator_tag&, _D*);')}
def helper(a):
    k,dec,T,n=H[a]; w,d=K[k]; st='CCharString' in dec
    o=['// Behaviour test for 0x%s std::%s; the element is %s.'%(a.upper(),w,T),"// Links with the row's object: the function under test is declared only.",'#include <stdio.h>','#include <string.h>','']+dec.split('\n')+['namespace std {']+(['template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };'] if 'pair' in T else [])+d.split('\n')+['}','typedef %s Element;'%T,'','enum { WORDS = %d };'%n,'static unsigned long g_block[12 * WORDS];','static Element* At(int i) { return (Element*)g_block + i; }','static void Fill(Element* p, unsigned int v)      // every word of an element depends on v','{','    for (int i = 0; i < WORDS; ++i) ((unsigned long*)p)[i] = v * 16 + i;','}','static bool Is(const Element* p, unsigned int v)','{','    for (int i = 0; i < WORDS; ++i) if (((const unsigned long*)p)[i] != v * 16 + i) return false;','    return true;','}','// elements 1 .. 12','static void Reset() { for (int i = 0; i < 12; ++i) Fill(At(i), i + 1); }','static bool Untouched(int from, int to) { for (int i = from; i < to; ++i) if (!Is(At(i), i + 1)) return false; return true; }','','int main()','{','    int i;','    static unsigned long one[WORDS];','    const Element& x = *(const Element*)one;','    Fill((Element*)one, 99);','    Reset();']
    live=lambda c:['    if (g_live != %d) { printf("FAIL references %%d\\n", g_live); return 1; }'%c] if st else []
    if k=='uc': o+=['    std::__false_type tag;','    if (std::__uninitialized_copy(At(1), At(4), At(6), tag) != At(9)) { printf("FAIL end\\n"); return 1; }','    for (i = 0; i < 3; ++i) if (!Is(At(6 + i), 2 + i)) { printf("FAIL element %d\\n", i); return 1; }','    if (!Untouched(0, 6) || !Untouched(9, 12)) { printf("FAIL outside\\n"); return 1; }']+live(3)+['    if (std::__uninitialized_copy(At(2), At(2), At(10), tag) != At(10) || !Untouched(9, 12)) { printf("FAIL empty\\n"); return 1; }']
    if k=='uf': o+=['    std::__false_type tag;','    if (std::__uninitialized_fill_n(At(3), 4u, x, tag) != At(7)) { printf("FAIL end\\n"); return 1; }','    for (i = 3; i < 7; ++i) if (!Is(At(i), 99)) { printf("FAIL element %d\\n", i); return 1; }','    if (!Untouched(0, 3) || !Untouched(7, 12)) { printf("FAIL outside\\n"); return 1; }']+live(4)+['    if (std::__uninitialized_fill_n(At(8), 0u, x, tag) != At(8) || !Untouched(7, 12)) { printf("FAIL none\\n"); return 1; }']
    if k=='fi': o+=['    std::fill(At(2), At(7), x);','    for (i = 2; i < 7; ++i) if (!Is(At(i), 99)) { printf("FAIL element %d\\n", i); return 1; }','    if (!Untouched(0, 2) || !Untouched(7, 12)) { printf("FAIL outside\\n"); return 1; }','    std::fill(At(9), At(9), x);','    if (!Untouched(7, 12)) { printf("FAIL empty\\n"); return 1; }']+live(0)
    if k=='cb': o+=['    std::random_access_iterator_tag tag;','    if (std::__copy_backward(At(1), At(6), At(8), tag, (int*)0) != At(3)) { printf("FAIL start\\n"); return 1; }','    for (i = 0; i < 5; ++i) if (!Is(At(3 + i), 2 + i)) { printf("FAIL element %d\\n", i); return 1; }','    if (!Untouched(0, 3) || !Untouched(8, 12)) { printf("FAIL outside\\n"); return 1; }','    if (std::__copy_backward(At(9), At(9), At(11), tag, (int*)0) != At(11) || !Untouched(8, 12)) { printf("FAIL empty\\n"); return 1; }']+live(0)
    return '\n'.join(o+['    printf("%s_TEST PASS\\n");'%a,'    return 0;','}'])+'\n'
for a in open(B+'ROWS28').read().split(): open(B+'tst/%s.cpp'%a,'w').write((helper(a) if a in H else gen(a)).replace('"0040e9a0_TEST','"_global_0040e9a0_TEST'))
