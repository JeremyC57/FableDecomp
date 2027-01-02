"""mkheader.py : writes new/stlport/fable_sort.h"""
import os; D=os.path.dirname(os.path.abspath(__file__))
SW='''ANIMATION_SORT SORT_INTERNALS SORT_INLINE SORT_FASTCALL_BODY SORT2_CHARSTRING_PASS32 INTROSORT_LOOP PARTIAL_SORT_BODY INSERTION_SORT_BODY UNGUARDED_INSERTION_SORT_AUX_BODY FINAL_INSERTION_SORT_BODY
HEAP DECAL_HEAP ASTAR_PUSHHEAP_PASS23 SORT_HEAP_BODY POP_HEAP_AUX_PASS22 POP_HEAP_AUX_FASTCALL_BODY MAKE_HEAP_FRONT_BODY RANDOM_SHUFFLE_2ARG_BODY VECTOR_SWAP RANDOM_ACCESS_COPY_BACKWARD'''.split()
T=lambda *a: 'template <%s>\n'%', '.join('class '+x for x in a); FC='FABLE_FASTCALL'; R='_RandomAccessIter'; C='_Compare'; VT='(typename iterator_traits<%s>::value_type*)0'%R
def f(t,ret,name,args,body,inl=True): return T(*t)+('inline ' if inl else '')+'%s %s %s(%s)\n{\n%s}\n'%(ret,FC,name,args,''.join('    '+l+'\n' for l in body.strip('\n').split('\n')))
FL='%s __first, %s __last, '%(R,R)
B=[
f(['_Size'],'_Size','__lg','_Size __n','''_Size __k;
for (__k = 0; __n != 1; __n >>= 1) ++__k;
return __k;'''),
f(['_Tp',C],'const _Tp&','__median','const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp','''if (__comp(__a, __b))
    if (__comp(__b, __c))
        return __b;
    else if (__comp(__a, __c))
        return __c;
    else
        return __a;
else if (__comp(__a, __c))
    return __a;
else if (__comp(__b, __c))
    return __c;
else
    return __b;''',False),
f(['_Tp'],'void','swap','_Tp& __a, _Tp& __b','''_Tp __tmp = __a;
__a = __b;
__b = __tmp;'''),
f(['_ForwardIter1','_ForwardIter2'],'void','iter_swap','_ForwardIter1 __a, _ForwardIter2 __b','swap(*__a, *__b);'),
f([R,'_BidirectionalIter','_Distance'],'_BidirectionalIter','__copy_backward','%s __first, %s __last, _BidirectionalIter __result, const random_access_iterator_tag&, _Distance*'%(R,R),'''for (_Distance __n = __last - __first; __n > 0; --__n)
    *--__result = *--__last;
return __result;'''),
f([R,'_BidirectionalIter'],'_BidirectionalIter','__copy_backward_ptrs','%s __first, %s __last, _BidirectionalIter __result, const __false_type&'%(R,R),'return __copy_backward(__first, __last, __result, random_access_iterator_tag(), (ptrdiff_t*)0);'),
f(['_BidirectionalIter1','_BidirectionalIter2'],'_BidirectionalIter2','copy_backward','_BidirectionalIter1 __first, _BidirectionalIter1 __last, _BidirectionalIter2 __result','return __copy_backward_ptrs(__first, __last, __result, __false_type());'),
f([R,'_Distance','_Tp',C],'void','__push_heap','%s __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp'%R,'''_Distance __parent = (__holeIndex - 1) / 2;
while (__holeIndex > __topIndex && __comp(*(__first + __parent), __val)) {
    *(__first + __holeIndex) = *(__first + __parent);
    __holeIndex = __parent;
    __parent = (__holeIndex - 1) / 2;
}
*(__first + __holeIndex) = __val;''',False),
f([R,'_Distance','_Tp',C],'void','__adjust_heap','%s __first, _Distance __holeIndex, _Distance __len, _Tp __val, _Compare __comp'%R,'''_Distance __topIndex = __holeIndex;
_Distance __secondChild = 2 * __holeIndex + 2;
while (__secondChild < __len) {
    if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
        __secondChild--;
    *(__first + __holeIndex) = *(__first + __secondChild);
    __holeIndex = __secondChild;
    __secondChild = 2 * (__secondChild + 1);
}
if (__secondChild == __len) {
    *(__first + __holeIndex) = *(__first + (__secondChild - 1));
    __holeIndex = __secondChild - 1;
}
__push_heap(__first, __holeIndex, __topIndex, __val, __comp);''',False),
f([R,'_Tp',C,'_Distance'],'void','__pop_heap',FL+R+' __result, _Tp __val, _Compare __comp, _Distance*','''*__result = *__first;
__adjust_heap(__first, _Distance(0), _Distance(__last - __first), __val, __comp);'''),
f([R,'_Tp',C],'void','__pop_heap_aux',FL+'_Tp*, _Compare __comp','__pop_heap(__first, __last - 1, __last - 1, _Tp(*(__last - 1)), __comp, (ptrdiff_t*)0);'),
f([R,C],'void','pop_heap',FL+'_Compare __comp','__pop_heap_aux(__first, __last, %s, __comp);'%VT),
f([R,C,'_Tp','_Distance'],'void','__make_heap',FL+'_Compare __comp, _Tp*, _Distance*','''if (__last - __first < 2) return;
_Distance __len = __last - __first;
_Distance __parent = (__len - 2) / 2;
while (true) {
    __adjust_heap(__first, __parent, __len, _Tp(*(__first + __parent)), __comp);
    if (__parent == 0) return;
    __parent--;
}''',False),
f([R,C],'void','make_heap',FL+'_Compare __comp','__make_heap(__first, __last, __comp, %s, (ptrdiff_t*)0);'%VT),
f([R,C],'void','sort_heap',FL+'_Compare __comp','''while (__last - __first > 1)
    pop_heap(__first, __last--, __comp);''',False),
f([R,'_Tp',C],R,'__unguarded_partition',FL+'_Tp __pivot, _Compare __comp','''while (true) {
    while (__comp(*__first, __pivot))
        ++__first;
    --__last;
    while (__comp(__pivot, *__last))
        --__last;
    if (!(__first < __last))
        return __first;
    iter_swap(__first, __last);
    ++__first;
}''',False),
f([R,'_Tp',C],'void','__unguarded_linear_insert',R+' __last, _Tp __val, _Compare __comp',R+''' __next = __last;
--__next;
while (__comp(__val, *__next)) {
    *__last = *__next;
    __last = __next;
    --__next;
}
*__last = __val;''',False),
f([R,'_Tp',C],'void','__linear_insert',FL+'_Tp __val, _Compare __comp','''if (__comp(__val, *__first)) {
    copy_backward(__first, __last, __last + 1);
    *__first = __val;
}
else
    __unguarded_linear_insert(__last, __val, __comp);'''),
f([R,C],'void','__insertion_sort',FL+'_Compare __comp','''if (__first == __last) return;
for (_RandomAccessIter __i = __first + 1; __i != __last; ++__i)
    __linear_insert(__first, __i, typename iterator_traits<_RandomAccessIter>::value_type(*__i), __comp);''',False),
f([R,'_Tp',C],'void','__unguarded_insertion_sort_aux',FL+'_Tp*, _Compare __comp','''for (_RandomAccessIter __i = __first; __i != __last; ++__i)
    __unguarded_linear_insert(__i, _Tp(*__i), __comp);''',False),
f([R,C],'void','__unguarded_insertion_sort',FL+'_Compare __comp','__unguarded_insertion_sort_aux(__first, __last, %s, __comp);'%VT),
f([R,C],'void','__final_insertion_sort',FL+'_Compare __comp','''if (__last - __first > 16) {                                  // __stl_threshold
    __insertion_sort(__first, __first + 16, __comp);
    __unguarded_insertion_sort(__first + 16, __last, __comp);
}
else
    __insertion_sort(__first, __last, __comp);''',False),
f([R,'_Tp',C],'void','__partial_sort','%s __first, %s __middle, %s __last, _Tp*, _Compare __comp'%(R,R,R),'''make_heap(__first, __middle, __comp);
for (_RandomAccessIter __i = __middle; __i < __last; ++__i)
    if (__comp(*__i, *__first))
        __pop_heap(__first, __middle, __i, _Tp(*__i), __comp, (ptrdiff_t*)0);
sort_heap(__first, __middle, __comp);''',False),
f([R,C],'void','partial_sort','%s __first, %s __middle, %s __last, _Compare __comp'%(R,R,R),'__partial_sort(__first, __middle, __last, %s, __comp);'%VT),
f([R,'_Tp','_Size',C],'void','__introsort_loop',FL+'_Tp*, _Size __depth_limit, _Compare __comp','''while (__last - __first > 16) {
    if (__depth_limit == 0) {
        partial_sort(__first, __last, __last, __comp);
        return;
    }
    --__depth_limit;
    _RandomAccessIter __cut = __unguarded_partition(__first, __last, _Tp(__median(*__first, *(__first + (__last - __first) / 2), *(__last - 1), __comp)), __comp);
    __introsort_loop(__cut, __last, (_Tp*)0, __depth_limit, __comp);
    __last = __cut;
}''',False),
f([R,C],'void','sort',FL+'_Compare __comp','''if (__first != __last) {
    __introsort_loop(__first, __last, %s, __lg(__last - __first) * 2, __comp);
    __final_insertion_sort(__first, __last, __comp);
}'''%VT,False)]
L=''; line='#if '
for i,s in enumerate(SW):
    p='defined(FABLE_RETAIL_STLP_%s)'%s+(' || ' if i<len(SW)-1 else '')
    if len(line)+len(p)>170: L+=line+'\\\n'; line='    '
    line+=p
L+=line+'\n'
H='''#ifndef FABLE_STLPORT_FABLE_SORT_H
#define FABLE_STLPORT_FABLE_SORT_H
// sort(first, last, comp) of STLport and everything below it (_algo.c, _heap.c, _algobase.h), as plain templates without noinline or __forceinline, for a file that holds a whole sort.
// Source: we have no copy of STLport 4.6. The bodies follow landed rows: the sort of CWideString, 0x00496EE0 to 0x004977D0 (sixteen rows), and the same functions behind the switches of
// stlport/fable_containers.h (0x006A3E00, 0x00807250, 0x00808AA0, 0x004E1D68, 0x0077F190). In the sort of CWideString, VC7.1 (/O2 /Gr) expands and calls the helpers of this text as
// Fable.exe does, and writes them in the order in which they stand there.
// Beside stlport/fable_containers.h: that header has forms of the same functions, one by one, behind switches. Only one of the two may give them to a file; the #error below sees to it.
// The calling convention is spelled out, because retail compiled these files with /Gr. A file that reads this header sets FABLE_RETAIL_STLP_SORT_FASTCALL before its first #include.
%s#error stlport/fable_sort.h holds the whole sort: a sort or heap switch of stlport/fable_containers.h would give a second form
#endif
#ifndef FABLE_RETAIL_STLP_SORT_FASTCALL
#error stlport/fable_sort.h needs FABLE_RETAIL_STLP_SORT_FASTCALL, set before the first #include
#endif
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {
'''%L
open(D+'/new/stlport/fable_sort.h','w').write(H+''.join(B)+'}\n#endif\n'); print(len(B),'functions')
