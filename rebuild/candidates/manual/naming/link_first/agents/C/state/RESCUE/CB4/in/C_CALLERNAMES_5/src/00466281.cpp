// 00466281 std::vector<NSpeechGainManager::CDialogueLayerDef>::operator=
// Flags: /O2 /Oy /W3 /O1 /Oy-
// Leaf: ??4?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEAAV01@ABV01@@Z
#include "fable_compiler.h"
#include <stdlib.h>
#include <new>
namespace NSpeechGainManager {
// Layout: vtable slot0 is a genuine virtual destructor; opaque payload follows vptr. Retail copy assignment and ctor operate on 64-byte CDialogueLayerDef; no engine header exists.
class CDialogueLayerDef { public:unsigned data[15];CDialogueLayerDef();CDialogueLayerDef(const CDialogueLayerDef&);virtual ~CDialogueLayerDef();CDialogueLayerDef&operator=(const CDialogueLayerDef&);};
}
namespace std {
struct __false_type{__false_type(){}};
template<class T>class allocator;
template<class I> __declspec(noinline) void __fastcall __destroy_aux(I first,I last,const __false_type&){while(first!=last){first->~CDialogueLayerDef();++first;}}   // 0x00450A14
template<class T>FABLE_FORCEINLINE T*_Copy(T*first,T*last,T*out){for(int n=last-first;n>0;--n,++first,++out)*out=*first;return out;}
template<class T>FABLE_FORCEINLINE void _Construct(T*p,const T&v){if(p)new(p)T(v);}
template<class T>FABLE_FORCEINLINE void _UninitializedCopy(T*out,T*first,T*last){while(first!=last){_Construct(out,*first++);++out;}}
template<class T,class A=allocator<T> >class vector{
 public:T*_M_start,*_M_finish,*_M_end_of_storage;
 protected:
 template<class I>T*_M_allocate_and_copy(unsigned,I,I);   // 0x0046656F
 void _M_clear();                                           // 0x0046638B
 public:
 vector&operator=(const vector&);
};
template<class T,class A>vector<T,A>&vector<T,A>::operator=(const vector&rhs){
 if(&rhs!=this){unsigned count=rhs._M_finish-rhs._M_start;
  if(count>unsigned(_M_end_of_storage-_M_start)){T*fresh=_M_allocate_and_copy(count,(const T*)rhs._M_start,(const T*)rhs._M_finish);_M_clear();_M_start=fresh;_M_end_of_storage=fresh+count;}
  else if(unsigned(_M_finish-_M_start)>=count){__destroy_aux(_Copy(rhs._M_start,rhs._M_finish,_M_start),_M_finish,__false_type());}
  else{_Copy(rhs._M_start,rhs._M_start+(_M_finish-_M_start),_M_start);_UninitializedCopy(_M_finish,rhs._M_start+(_M_finish-_M_start),rhs._M_finish);}
  _M_finish=_M_start+count;
 }return *this;
}

template vector<NSpeechGainManager::CDialogueLayerDef>& vector<NSpeechGainManager::CDialogueLayerDef>::operator=(const vector<NSpeechGainManager::CDialogueLayerDef>&);
}