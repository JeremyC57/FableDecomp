import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
ed(S,'0049166e',('#include "stlport/fable_deque.h"\n','#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE   // vector<CEnginePrimitiveHandle>(size_type) 0x00485D30\n#include "stlport/fable_deque.h"\n#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP26_CTOR\n#include "engine/CFadeInFadeOutBase.h"        // the constructor 0x00436560\n'),
('class CEnginePrimitiveHandle;\n','class CEnginePrimitiveHandle;\nnamespace std { template<> vector<CEnginePrimitiveHandle>::~vector(); }   // out of line; the constructor does not call it\n'),('''struct CEnginePrimitiveHandleVector {
    void* m_first; void* m_last; void* m_end;
    CEnginePrimitiveHandleVector(unsigned long count);        // 0x00485D30
};
''',''),('''struct CFadeTimer {
    unsigned char _body[0x1c];
    CFadeTimer();                                             // 0x00436560
};
''',''),('    CEnginePrimitiveHandleVector          PrimitiveHandles; ','    std::vector<CEnginePrimitiveHandle>   PrimitiveHandles; '),('    CEnginePrimitiveHandleVector          ButtonPrimitiveHandles;','    std::vector<CEnginePrimitiveHandle>   ButtonPrimitiveHandles;'),
('    CFadeTimer                            ','    CFadeInFadeOutBase                    '))
hd(S,'engine/CSubtitleRenderer.h',('''        bool        Split;                                   // +0x10
''','''        bool        Split;                                   // +0x10
#ifdef FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_COPY_DECL
        // Nested opt-in (row 0x00493617): the copy constructor under its own name, ??0CEmbeddedHighlight@CSubtitleRenderer@@QAE@ABV01@@Z in all
        // three PDB name sets (compiler-generated in retail). Declaration only; no layout change.
        CEmbeddedHighlight(const CEmbeddedHighlight& other);  // 0x00493617
#endif
'''),base='head')
new(S,'00493617','''// CSubtitleRenderer::CEmbeddedHighlight::CEmbeddedHighlight(const CEmbeddedHighlight& other) -- copy the text, the character index, the offset and the split flag (the compiler's own copy constructor)
// Leaf: ??0CEmbeddedHighlight@CSubtitleRenderer@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00493617, 45 bytes, thiscall, `ret 4`. Callee: CWideString::CWideString(const CWideString&) 0x0099B720.
// Name: all three PDB name sets. Four landed rows construct elements of CSubtitleRenderer::EmbeddedHighlights through it.
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_COPY_DECL
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
CSubtitleRenderer::CEmbeddedHighlight::CEmbeddedHighlight(const CEmbeddedHighlight& other)
    : Text(other.Text), CharIndex(other.CharIndex), Offset(other.Offset), Split(other.Split) { }
''')
ed(S,'00493875',('// Leaf: _M_initialize_map\n','// Leaf: ?_M_initialize_map@?$_Deque_base@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@IAEXI@Z\n'),
('template <class _Tp> class _Deque_base {\n','template <class _Tp, class _Alloc = allocator<_Tp> > class _Deque_base {\n'),('    void _M_create_nodes(','protected:\n    void _M_create_nodes('),('template <class _Tp> void _Deque_base<_Tp>::','template <class _Tp, class _Alloc> void _Deque_base<_Tp, _Alloc>::'))
new(S,'0049369b','''// std::_Deque_base<CSubtitleRenderer::CSetTextInfo>::_M_create_nodes(CSetTextInfo** first, CSetTextInfo** last) -- a new block for every entry of the node map in the range
// Leaf: ?_M_create_nodes@?$_Deque_base@VCSetTextInfo@CSubtitleRenderer@@V?$allocator@VCSetTextInfo@CSubtitleRenderer@@@std@@@std@@IAEXPAPAVCSetTextInfo@CSubtitleRenderer@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049369B.
// Name: the STLport 4.6 form of this body on its real element type (no PDB name set lists the instance); the same template function as row 0x00654E46.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_SETTEXTINFO
#include "fable_string.h"
#include "stlport/fable_deque.h"
#include "engine/CSubtitleRenderer.h"
#pragma optimize("s", on)
template void std::_Deque_base<CSubtitleRenderer::CSetTextInfo, std::allocator<CSubtitleRenderer::CSetTextInfo> >::_M_create_nodes(CSubtitleRenderer::CSetTextInfo **, CSubtitleRenderer::CSetTextInfo **);
''')
new(S,'00493c58','''// std::__copy_ptrs<CSubtitleRenderer::CEmbeddedHighlight*, CSubtitleRenderer::CEmbeddedHighlight*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PAVCEmbeddedHighlight@CSubtitleRenderer@@PAV12@@std@@YIPAVCEmbeddedHighlight@CSubtitleRenderer@@PAV12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00493C58, 21 bytes, __fastcall, `ret 8`; frame-pointer size TU, the tag temporary is homed at `[ebp+0Bh]`.
// Name: same body and forwarding as the landed __copy_ptrs instances (0x00433D75, 0x005C1474); it calls __copy<CEmbeddedHighlight*, CEmbeddedHighlight*, int> 0x00493A5A.
//   Unreferenced in retail. Was the forwarder of a made-up class; bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED
#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CSubtitleRenderer.h"
typedef CSubtitleRenderer::CEmbeddedHighlight CHighlight;
template CHighlight* __fastcall std::__copy_ptrs<CHighlight*, CHighlight*>(CHighlight*, CHighlight*, CHighlight*, const std::__false_type&);
''')
CMP='''namespace NGameComponentHelpers {
class CCaseInsensitiveStringCompare { public:           // the comparator of the called sort (_wcsicmp)
    CCaseInsensitiveStringCompare() { }
    bool operator()(const CWideString& a, const CWideString& b) const;
};
}
'''
ed(S,'00495890',('template <class T> struct less { less() {} };\n',''),('class CFrontendGameComponent {\n',CMP+'class CFrontendGameComponent {\n'),('std::less<CWideString>()','NGameComponentHelpers::CCaseInsensitiveStringCompare()'))
ed(S,'004959e0',('sort<CWideString*, less<CWideString> > 0x004977D0','sort<CWideString*, NGameComponentHelpers::CCaseInsensitiveStringCompare> 0x004977D0'),('#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_GETPROFILENAMES\n',CMP.replace('    CCaseInsensitiveStringCompare() { }\n','').replace('StringCompare { public:','StringCompare : public std::binary_function<CWideString, CWideString, bool> { public:')+'#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_GETPROFILENAMES\n'),('std::less<CWideString>()','NGameComponentHelpers::CCaseInsensitiveStringCompare()'))
ed(S,'004977d0',('void __fastcall __unguarded_insertion_sort(CWideString* first, CWideString* last, TCompare comp);','namespace std {\ntemplate <class RandomAccessIter, class Compare> void __fastcall __unguarded_insertion_sort(RandomAccessIter first, RandomAccessIter last, Compare comp);'),
('template <class _Size>\n','\ntemplate <class _Size>\n'),('        __insertion_sort(first, first + 16, comp);','        ::__insertion_sort(first, first + 16, comp);'),('        __insertion_sort(first, last, comp);','        ::__insertion_sort(first, last, comp);'),
('void __fastcall sort(CWideString* first, CWideString* last, TCompare comp)\n{','template <class RandomAccessIter, class Compare>\nvoid __fastcall sort(RandomAccessIter first, RandomAccessIter last, Compare comp)\n{'),
('        __introsort_loop(first, last, (CWideString*)0, __lg(last - first) * 2, comp);\n        __final_insertion_sort(first, last, comp);\n    }\n}','        ::__introsort_loop(first, last, (CWideString*)0, __lg(last - first) * 2, comp);\n        __final_insertion_sort(first, last, comp);\n    }\n}\ntemplate void __fastcall sort<CWideString*, TCompare>(CWideString* first, CWideString* last, TCompare comp);\n}\n'),
('// Leaf: ?sort@@\n','// Leaf: ??$sort@PAVCWideString@@VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@std@@YIXPAVCWideString@@0VCCaseInsensitiveStringCompare@NGameComponentHelpers@@@Z\n'))
ed(S,'0049f3f0',('template <class T> struct CRetailVector {          // STLport','namespace std {\ntemplate <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector { public:   // STLport'),('CRetailVector()','vector()'),('    T& operator[](unsigned long n) { return *(_M_start + n); }\n};\n','    T& operator[](unsigned long n) { return *(_M_start + n); }\n};\n}\n'),
('void GetAllRegisteredScreens(CRetailVector<const CBase*>* screens);','void GetAllRegisteredScreens(std::vector<const CBase*>& screens) const;'),('CRetailVector<const NHeroInformationScreens::CBase*> screens','std::vector<const NHeroInformationScreens::CBase*> screens'),('GetAllRegisteredScreens(&screens)','GetAllRegisteredScreens(screens)'))
ed(S,'005661c0',('namespace N005661c0 {\nstruct CWideString {\n    void* m_pData;                               // ref-counted wide string body\n    CWideString(const CWideString& other);       // 0x0099B720\n};\n','class CWideString { public:\n    void* m_pData;                               // ref-counted wide string body\n    CWideString(const CWideString& other);       // 0x0099B720\n};\nnamespace N005661c0 {\n'))
ed(S,'0046aecc',('    void _M_insert_overflow(T* position','protected:\n    void _M_insert_overflow(T* position'),base='stage')
