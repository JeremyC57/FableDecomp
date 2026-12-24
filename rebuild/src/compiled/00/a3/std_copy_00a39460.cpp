// std::copy(Input first, Input last, Output result) -- copy the record range forwards.
// Leaf: ??$copy@PAU?$pair@KJ@std@@PAU12@@std@@YIPAU?$pair@KJ@0@PAU10@00@Z
// Identity: probable function spelling; proven pair<unsigned long,long> from CCRCSymbolMap::SLONGMap. Own range-insert0xA39610 passes exactly three arguments at0xA3969D/F9; ret4 excludes the four-argument __copy_ptrs helper. The input iterator is the plain pair*, as the landed 0xA39610 passes it: its callers insert from a non-const vector and every copy in it goes through the one COMDAT 0x9B25C0.
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __fastcall
#define __cdecl
#define __forceinline inline
typedef __SIZE_TYPE__ PlacementSize;
#else
typedef unsigned int PlacementSize;
#endif
inline void* operator new(PlacementSize,void* p) { return p; }
enum EConversationAttitude {};
namespace std { template<class A,class B> struct pair { A first; B second; pair():first(A()),second(B()){} pair(const pair& p):first(p.first),second(p.second){} }; }
namespace std {
struct __false_type { __false_type() {} };
struct input_iterator_tag {}; struct forward_iterator_tag:input_iterator_tag {}; struct bidirectional_iterator_tag:forward_iterator_tag {}; struct random_access_iterator_tag:bidirectional_iterator_tag {};
template<class Input,class Output,class Distance> FABLE_FORCEINLINE Output __fastcall __copy(Input first,Input last,Output result,const random_access_iterator_tag&,Distance*) { for(Distance n=last-first;n>0;--n) { *result=*first; ++first; ++result; } return result; }
template<class Input,class Output> Output __fastcall __copy_ptrs(Input first,Input last,Output result,const __false_type&) { return __copy(first,last,result,random_access_iterator_tag(),(int*)0); }
}

typedef std::pair<unsigned long,long> Element;
template Element* __fastcall std::__copy_ptrs<Element*,Element*>(Element*,Element*,Element*,const std::__false_type&);
namespace std { template<class Input,class Output> Output __fastcall copy(Input first,Input last,Output result) { return __copy_ptrs(first,last,result,__false_type()); } }
template Element* __fastcall std::copy<Element*,Element*>(Element*,Element*,Element*);