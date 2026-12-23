"""hand.py : small edits of landed rows (callee name and what it needs) -> k10/r/<addr>.cpp"""
import subprocess,re
K='/opt/fable_lane/p9_b4/k10/'
ls=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n')
def ed(a,subs):
    p=[x for x in ls if x.endswith('_%s.cpp'%a)][0]; s=subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode('utf-8').replace('\r\n','\n')
    for o,n in subs: assert s.count(o)==1,(a,o[:70],s.count(o)); s=s.replace(o,n)
    open(K+'r/%s.cpp'%a,'w').write(s)
# 006fcc80: the made-up insert_overflow body goes; the shared template supplies the real one (home 0x006FC130)
p=[x for x in ls if x.endswith('_006fcc80.cpp')][0]; t=subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode().replace('\r\n','\n')
a=t.index('inline void* __cdecl operator new'); b=t.index('class CSymbolMap {'); c=t.index('namespace std {'); d=t.index('namespace NAnimationEvents {\nclass CEvent')
open(K+'r/006fcc80.cpp','w').write(t[:a]+'''#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_string.h"
#include "stlport/fable_containers.h"

'''+t[b:c]+t[d:])
ed('0086b900',[('template <class _Tp> class vector                    // STLport vector<_Tp, allocator<_Tp> >, 12 bytes\n','template <class _Tp> class allocator { };\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector   // STLport vector, 12 bytes\n'),
('    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend);\n','protected:\n    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len, bool __atend);   // 0x0086D370\npublic:\n')])
ed('00a55880',[('template <class _T1, class _T2> class pair {\npublic:\n','template <class _T1, class _T2> struct pair {\n'),
('template <class _Tp> class vector {\npublic:\n','template <class _Tp> class allocator { };\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector {\npublic:\n'),
('    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len,\n                            bool __atend);                  // 0x006FC130\n','protected:\n    void _M_insert_overflow(_Tp* __position, const _Tp& __x, const __false_type&, unsigned int __fill_len,\n                            bool __atend);                  // 0x006FC130\npublic:\n'),
('typedef _Rb_tree_iterator<_MapValue, _Nonconst_traits<_MapValue> > _MapIter;','typedef _Rb_tree_iterator<_MapValue, _Const_traits<_MapValue> > _MapIter;'),
('template <class _Tp> struct _Nonconst_traits {\n    typedef _Tp& reference;\n};\n','template <class _Tp> struct _Const_traits {\n    typedef const _Tp& reference;\n};\n'),
('typedef pair<const CCharString, int> _MapValue;','typedef pair<const CCharString, float> _MapValue;'),('vector<pair<CCharString, int> > > _Inserter;','vector<pair<CCharString, float> > > _Inserter;')])
ed('009c8660',[('struct _Allocator_tag { _Allocator_tag() { } };\n','struct _Allocator_tag { _Allocator_tag() { } };\nnamespace std {\nstruct __false_type { __false_type() { } };\ntemplate <class _ForwardIterator>\nvoid __fastcall __destroy_aux(_ForwardIterator __first, _ForwardIterator __last, const __false_type&);   // 0x009CAC00 for CDataBankGroupEntry*\n}\n'),
('void __fastcall _Destroy(NGameText::CDataBankGroupEntry* first, NGameText::CDataBankGroupEntry* last, const _Allocator_tag& allocator); // 0x009CAC00\n','inline void _Destroy_range(NGameText::CDataBankTextEntry* first, NGameText::CDataBankTextEntry* last) { _Destroy(first, last, _Allocator_tag()); }\ninline void _Destroy_range(NGameText::CDataBankGroupEntry* first, NGameText::CDataBankGroupEntry* last) { std::__destroy_aux(first, last, std::__false_type()); }\n'),
('        _Destroy(kept, Last, _Allocator_tag());\n','        _Destroy_range(kept, Last);\n')])
ed('009f5c80',[('struct SAllocatorTag { SAllocatorTag() { } };\n\n',''),('void __fastcall Destroy_009f6e00(CInputEventPackage* first, CInputEventPackage* last, const SAllocatorTag& allocator);   // 0x009F6E00\n',''),
('// 0x009F6750 (std::__destroy_aux<CCountedPointer<CJoystick>*>)','// 0x009F6750 (CCountedPointer<CJoystick>*), 0x009F6E00 (CInputEventPackage*)'),
('        Destroy_009f6e00(_M_start, _M_finish, SAllocatorTag());\n','        std::__destroy_aux(_M_start, _M_finish, std::__false_type());\n')])
p=[x for x in ls if x.endswith('_0070a570.cpp')][0]; s=subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout.decode()
b=s[s.index('class CCompositeBlendDescVector {'):]; b=b[:b.index('\n};\n')+4]
n=b.replace('class CCompositeBlendDescVector {','template <> class vector<CCompositeBlendDesc, allocator<CCompositeBlendDesc> > {',1)
n=n.replace('CCompositeBlendDescVector& operator=','vector& operator=').replace('const CCompositeBlendDescVector&','const vector&').replace('~CCompositeBlendDescVector()','~vector()').replace('    CCompositeBlendDescVector(','    vector(')
assert 'DescVector' not in n,n
n='namespace std {\ntemplate <class _Tp> class allocator;\ntemplate <class _Tp, class _Alloc> class vector;\n'+n+'}\ntypedef std::vector<CCompositeBlendDesc, std::allocator<CCompositeBlendDesc> > CCompositeBlendDescVector;\n'
ed('0070a570',[(b,n)])
# 005f82fb: the made-up forwarder is STLport's __copy_backward_ptrs (same body as 0x0048563D)
open(K+'r/005f82fb.cpp','w').write('''// std::__copy_backward_ptrs<EHeroAbility*, EHeroAbility*>(first, last, result, const __false_type&) -- STLport 4.6: forward to the
// random-access __copy_backward with a distance pointer of 0
// Leaf: ??$__copy_backward_ptrs@
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F82FB, 21 bytes, `ret 8`, frame pointer kept: first in ecx and last in edx pass straight
//   through; result and the __false_type tag are on the stack.
// Identity: the one callee is __copy_backward<EHeroAbility*, EHeroAbility*, int> 0x005F7C13, called with (first, last, result, a one-byte tag
//   homed in the dead tag slot, 0): STLport's body verbatim, the shape of the landed 0x0048563D and 0x00476497. No direct caller in the image.
//   The earlier name `CForwarder_005f82fb::Forward` was descriptive.
// Form: the text of the landed 0x0048563D. __copy_backward is only declared: with this function's frame-pointer setting VC7.1 would
//   emit a copy of it that differs from 0x005F7C13.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EHeroAbility.h"

namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                              _BidirectionalIter __result, const random_access_iterator_tag&,
                                              _Distance*);    // 0x005F7C13

template <class _RandomAccessIter, class _BidirectionalIter>
_BidirectionalIter __fastcall __copy_backward_ptrs(_RandomAccessIter __first, _RandomAccessIter __last,
                                                   _BidirectionalIter __result, const __false_type&)
{
    return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

template EHeroAbility* __fastcall __copy_backward_ptrs<EHeroAbility*, EHeroAbility*>(EHeroAbility*, EHeroAbility*,
    EHeroAbility*, const __false_type&);
}
''')
ed('00562ff0',[('struct __false_type { __false_type() {} };\ntemplate <class T> void __fastcall __destroy_aux(T* first, T* last, const __false_type&);   // 0x00567350 for CActivity\n',
'namespace std {\nstruct __false_type { __false_type() {} };\ntemplate <class _ForwardIterator>\nvoid __fastcall __destroy_aux(_ForwardIterator first, _ForwardIterator last, const __false_type&);   // 0x00567350 for CActivity*\n}\n'),
('~vector() { __destroy_aux(this->_M_start, this->_M_finish, __false_type()); }','~vector() { std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type()); }'),
('struct CActivity { unsigned char _body[0x10]; };\n',''),
('class CTCHeroOnlineScoreboard : public CTCBase { public:              // vtable 0x0124DB34\n','class CTCHeroOnlineScoreboard : public CTCBase { public:              // vtable 0x0124DB34\n    class CActivity { unsigned char _body[0x10]; };\n')])
