import re
exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/al1.py').read().split('# homes')[0])
P='protected:\n    '; Q='\npublic:'
for a in ('004ebd8d','004ec01c','004e9bb7'):
    t=land(a); assert t.count('    void _M_clear()\n    {')==1
    w(a,t.replace('    void _M_clear()\n    {','protected:\n    void _M_clear()\n    {'))
for a in ('004ebca9','004ebf32','004e9ad3','005f9f5a'):
    t=kit(a); t=re.sub(r'(    (?:T\*|pointer) _M_allocate_and_copy\(.*\n    void _M_clear\(\);.*\n)',r'protected:\n\1public:\n',t); assert 'protected' in t; w(a,t)
for a in ('004ebedb','004e9c63'):
    w(a,sub(kit(a),('    T* _M_allocate_and_copy(unsigned int n','protected:\n    T* _M_allocate_and_copy(unsigned int n')))
w('005fa10a',re.sub(r'(    void _M_clear\(\);.*\n)',r'protected:\n\1',kit('005fa10a'),count=1))
for a in ('004f9fa3','004fa434'):
    t=land(a)
    t=sub(t,('template <class T> class vector {','template <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class vector {'),
     ('    void _M_clear(); ','protected:\n    void _M_clear(); '),
     ('template <class T>\nvoid vector<T>::','template <class T, class A>\nvoid vector<T, A>::'))
    w(a,t)
t=land('005f847f'); t=sub(t,('__copy<TAbilityDefPointer*, TAbilityDefPointer*, int>(\n    TAbilityDefPointer*, TAbilityDefPointer*,','__copy<const TAbilityDefPointer*, TAbilityDefPointer*, int>(\n    const TAbilityDefPointer*, const TAbilityDefPointer*,'))
t=t.replace('std::__copy(CDefPointer<const CHeroAbilityDef>* first, CDefPointer<const CHeroAbilityDef>* last','std::__copy(const CDefPointer<const CHeroAbilityDef>* first, const CDefPointer<const CHeroAbilityDef>* last'); w('005f847f',t)
w('005f8c0a','''// std::__copy_ptrs(const CDefPointer<const CHeroAbilityDef>* first, const CDefPointer<const CHeroAbilityDef>* last, CDefPointer<const CHeroAbilityDef>* result, const std::__false_type&)
// Leaf: ??$__copy_ptrs@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8C0A, 21 bytes, `ret 8` (/Gr: first in ecx and last in edx go through untouched).
// Callee: std::__copy<const CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, int> 0x005F847F.
// Shape: STLport `return __copy(first, last, result, random_access_iterator_tag(), (int*)0);`: the empty iterator tag is homed in the high
//   byte of the dead __false_type argument, frame-pointer size TU.
// No call or pointer to this address is in Fable.exe: vector::operator= 0x005F9F5A has the body inline.
#pragma optimize("s", on)
#pragma optimize("y", off)
class CHeroAbilityDef;
template <class T> class CDefPointer { public: T* Object; };

namespace std {
struct __false_type { };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*);   // 0x005F847F

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall __copy_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return __copy(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}
typedef CDefPointer<const CHeroAbilityDef> TAbilityDefPointer;
template TAbilityDefPointer* __fastcall __copy_ptrs(const TAbilityDefPointer* __first, const TAbilityDefPointer* __last, TAbilityDefPointer* __result, const __false_type&);
}
''')
t=kit('0051a350'); t=sub(t,('copy(__last, this->_M_finish, __first)','copy((const _Tp*)__last, (const _Tp*)this->_M_finish, __first)')); w('0051a350',t)
t=kit('004ebdf1'); i=t.index('struct C2DVectorVector'); j=t.index('};',i)+3
t=t[:i]+'''namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:   // STLport vector, 12 bytes
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    vector(const vector& other);                 // 0x004EBE1A for C2DVector
};
}
'''+t[j:].replace('C2DVectorVector Offset;','std::vector<C2DVector> Offset;'); w('004ebdf1',t)
t=land('004ebe1a')
t=sub(t,('template <class T> struct allocator {           // STLport allocator<T>: empty\n','template <class T> class allocator { public:    // STLport allocator<T>: empty\n'),
 ('template <class T> struct _STLP_alloc_proxy : allocator<T> {\n    T* _M_data;\n};','template <class V, class T, class A> class _STLP_alloc_proxy : public A { public:\n    V _M_data;\n};'),
 ('template <class T> struct _Vector_base {','template <class T, class A> class _Vector_base { public:'),
 ('_STLP_alloc_proxy<T> _M_end_of_storage;     // +8','_STLP_alloc_proxy<T*, T, A> _M_end_of_storage;   // +8'),
 ('_Vector_base(size_t n, const allocator<T>& a);','_Vector_base(size_t n, const A& a);'),
 ('template <class T> struct vector : _Vector_base<T> {','template <class T, class A = allocator<T> > class vector : public _Vector_base<T, A> { public:'),
 ('allocator<T> get_allocator() const { return allocator<T>(); }','A get_allocator() const { return A(); }'),
 (': _Vector_base<T>(x.size()',': _Vector_base<T, A>(x.size()')); w('004ebe1a',t)
