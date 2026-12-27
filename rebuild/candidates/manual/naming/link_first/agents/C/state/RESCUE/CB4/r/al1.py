import subprocess,os,re
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_ALLOC_1/src/'
def land(a): f=subprocess.run(['git','ls-files',f'rebuild/src/compiled/*_{a}.cpp'],capture_output=True,text=True).stdout.split()[0]; return open(f).read()
def kit(a): return open(I+a+'.cpp').read()
def w(a,t): open(I+a+'.cpp','w').write(t if t.endswith('\n') else t+'\n')
def sub(t,*p):
    for o,n in p:
        assert o in t,(o[:80]); t=t.replace(o,n)
    return t
# homes
t=land('004ebdf1')
t=sub(t,('namespace N004ebdf1 {\n',''),('struct CParentDefClassBase {\n','class CParentDefClassBase { public:\n'),('struct C2DVector { float','class C2DVector { public: float'),
 ('struct CCardPositionsDef : CParentDefClassBase { //','class CCardPositionsDef : public CParentDefClassBase { public: //'),
 ('// STLport _Construct: placement-copy one element (null-checked placement new, then the implicit copy constructor)\nvoid __fastcall _Construct(CCardPositionsDef* p, const CCardPositionsDef& value)\n{\n    if (p != 0)\n        new (p) CCardPositionsDef(value);\n}\n}',
 '''// STLport _Construct: placement-copy one element (null-checked placement new, then the implicit copy constructor)
namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __val)
{
    new (__p) _T1(__val);
}
template void __fastcall _Construct<CCardPositionsDef, CCardPositionsDef>(CCardPositionsDef* __p, const CCardPositionsDef& __val);
}'''))
w('004ebdf1',t)
t=land('004e9c39'); i=t.index('void __fastcall Construct_ShopItemDef_004e9c39(')
t=t[:i]+'''namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* __p, const _T2& __val)
{
    new (__p) _T1(__val);
}
template void __fastcall _Construct<CShopItemDef, CShopItemDef>(CShopItemDef* __p, const CShopItemDef& __val);
}
'''
t=t.replace('_global::Construct_ShopItemDef_004e9c39(','std::_Construct(')
w('004e9c39',t)
t=land('004e9bda'); i=t.index('struct __false_type {')
t=t[:i]+'''namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };

template <class _RandomAccessIter, class _OutputIter, class _Distance>
FABLE_FORCEINLINE _OutputIter __copy(_RandomAccessIter first, _RandomAccessIter last, _OutputIter result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance n = _Distance(last - first); n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_ptrs(_InputIter first, _InputIter last, _OutputIter result, const __false_type&)
{
    return __copy(first, last, result, random_access_iterator_tag(), (int*)0);
}
template CShopItemDef* __fastcall __copy_ptrs(const CShopItemDef* first, const CShopItemDef* last, CShopItemDef* result, const __false_type&);
}
'''
t=t.replace('_global::CopyPtrs_CShopItemDef_004e9bda(','std::__copy_ptrs(')
w('004e9bda',t)
for a,c in (('004ec03f','CCardDef'),('004ebdb0','CCardPositionsDef')):
    t=land(a); i=t.rindex('template <class _Tp>')
    j=t.index('{',i); k=t.index('template',j)
    t=t[:i]+'template <class _InputIter, class _OutputIter>\n_OutputIter __fastcall __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)\n'+t[j:k].replace('(first','(__first').replace(' last,',' __last,').replace(' result,',' __result,')+f'template {c}* __fastcall __copy_ptrs(const {c}* __first, const {c}* __last, {c}* __result, const __false_type&);\n}}\n'
    w(a,t)
# callers
for a,c in (('004ebca9','CCardPositionsDef'),('004ebf32','CCardDef'),('004e9ad3','CShopItemDef')):
    t=kit(a)
    t=re.sub(r'template <class T> \w+\* __fastcall __copy_ptrs\(const T\* first, const T\* last, T\* result, const __false_type&\);','template <class I, class O> O __fastcall __copy_ptrs(I first, I last, O result, const __false_type&);',t)
    t=t.replace('template <class T> void __fastcall __destroy_aux(T* first, T* last, const __false_type&);','template <class I> void __fastcall __destroy_aux(I first, I last, const __false_type&);')
    t=t.replace('template <class T> void __fastcall _Construct(T* p, const T& val);','template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& val);')
    w(a,t)
for a in ('004ebedb','004e9c63'):
    w(a,sub(kit(a),('template <class T> void __fastcall _Construct(T* p, const T& val);','template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& val);')))
# 005f9f37 _M_clear
w('005f9f37','''// std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear() -- destroys the elements, then frees the block
// Leaf: ?_M_clear@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9F37, 35 bytes. Callers: 0x005F9F5A, 0x005FA10A and 0x00604ACE's group (0x00604AD3).
// Callee: __destroy_aux<CDefPointer<const CHeroAbilityDef>*> 0x005F939F (__fastcall). The body equals the destructor 0x005F9F14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
#pragma optimize("s", on)

template void std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear();
''')
