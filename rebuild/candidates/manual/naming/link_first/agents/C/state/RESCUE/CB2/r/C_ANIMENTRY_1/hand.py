# hand.py : texts v/ROW_a.cpp for the rows that write CAnimationEntry by hand: shared class, shared pair / vector / sort bodies
import os,sys
A=os.environ['L']+'/r/C_ANIMENTRY_1/'
D=lambda *x:''.join('#define FABLE_%s\n'%y for y in x)
HEAD=D('RETAIL_CCHARSTRING','RETAIL_CDEFSTRINGTABLE','RETAIL_DEF_CLASS_BASE','RETAIL_CIVCOUNTEDPOINTER','RETAIL_CIVCOUNTEDPOINTER_ASSIGN','RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE','RETAIL_CANIMATIONENTRY_SIZE_BODIES')
INC='#include "stlport/fable_containers.h"\n#include "engine/CAnimationEntry.h"\n'
P='typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes\n'
Q='typedef CKeyPairCompareLess<unsigned long, CAnimationEntry> CEntryLess;\n'
T={
'005e0e20':(HEAD,INC,P+'''
// A helper that Fable.exe does not have: the assignment makes the compiler write the implicit operator out, which is this row.
namespace {
template<class T> void assign(T* to, const T* from) { *to = *from; }
template void assign<CEntryPair>(CEntryPair*, const CEntryPair*);
}
'''),
'005e1020':(HEAD+D('RETAIL_STLP_SORT_INTERNALS'),INC,P+'template void __fastcall std::swap(CEntryPair&, CEntryPair&);\n'),
'005e1740':(HEAD+D('STLP_OUTOFLINE_UNINIT_FILL_N'),INC,P+'template CEntryPair* __fastcall std::__uninitialized_fill_n(CEntryPair*, unsigned int, const CEntryPair&, const std::__false_type&);\n'),
'005e1820':(HEAD+D('RETAIL_STLP_FILL_NOINLINE'),INC,P+'template void __fastcall std::fill(CEntryPair*, CEntryPair*, const CEntryPair&);\n'),
'005e18b0':(HEAD+D('RETAIL_STLP_COPY_NOINLINE'),INC,P+'template CEntryPair* __fastcall std::__copy(CEntryPair*, CEntryPair*, CEntryPair*, const std::random_access_iterator_tag&, int*);\n'),
'005e2100':(HEAD+D('RETAIL_STLP_SORT_INTERNALS'),INC,P+Q+'template CEntryPair* __fastcall std::__unguarded_partition(CEntryPair*, CEntryPair*, CEntryPair, CEntryLess);\n'),
'005e2e50':(HEAD+D('RETAIL_STLP_INSERTION_SORT_BODY'),INC,P+Q+'template void __fastcall std::__insertion_sort(CEntryPair*, CEntryPair*, CEntryLess);\n'),
'005e3b50':(HEAD+D('RETAIL_STLP_INTROSORT_LOOP'),INC,P+Q+'template void __fastcall std::__introsort_loop(CEntryPair*, CEntryPair*, CEntryPair*, int, CEntryLess);\n'),
'005e32f0':(HEAD+D('RETAIL_STLP_VECTOR','RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY','RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD','RETAIL_STLP_COPY_BACKWARD_NOINLINE','RETAIL_STLP_FILL_NOINLINE','STLP_OUTOFLINE_UNINIT_FILL_N','STLP_OUTOFLINE_UNINIT_COPY'),INC,P+'template void std::vector<CEntryPair>::_M_fill_insert(CEntryPair*, unsigned int, const CEntryPair&);\n'),
'005e3c60':(HEAD+D('RETAIL_STLP_VECTOR','RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY'),INC,P+'template void std::vector<CEntryPair>::resize(unsigned int);\n'),
}
if __name__=='__main__':
    for a,(h,i,b) in T.items(): open(A+'v/%s_a.cpp'%a,'w').write(h+i+b); print(a,end=' ')
