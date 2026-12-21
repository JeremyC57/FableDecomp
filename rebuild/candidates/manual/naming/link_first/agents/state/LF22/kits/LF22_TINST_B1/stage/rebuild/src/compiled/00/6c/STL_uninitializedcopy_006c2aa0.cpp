// class CLevelLoader::CObject::CLevelFiles * __fastcall std::uninitialized_copy<struct std::__false_type>(class CLevelLoader::CObject::CLevelFiles *, class CLevelLoader::CObject::CLevelFiles *, class CL
// Leaf: ??$uninitialized_copy@U__false_type@std@@@std@@YIPAVCLevelFiles@CObject@CLevelLoader@@PAV123@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C2AA0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x006C2D40 (public: class std::vector<class CLevelLoader::CObject::CLevelFiles, class std::allocator<c) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?__uninitialized_copy@@YIPAUCLevelFiles@@PAU1@00ABU__false_type@@@Z.
// Model: the caller 0x006C2D40's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#include "fable_compiler.h"
#include <stdlib.h>
#include <new>
#include "engine/CCountedPointer.h"
class CAFile;
class CLevelLoader{public:class CObject{public:class CLevelFiles{public:long LevelID;CCountedPointer<CAFile>PTopologyFile,PNavigationFile,PThingFile;};};};
typedef CLevelLoader::CObject::CLevelFiles CLevelFiles;
namespace std{
struct __false_type{__false_type(){}};
template<class Tag>__declspec(noinline) CLevelFiles*__fastcall uninitialized_copy(CLevelFiles*a,CLevelFiles*b,CLevelFiles*c,const Tag&){while(a!=b){if(c)new(c)CLevelFiles(*a);++a;++c;}return c;}
template<class Tag>__declspec(noinline) CLevelFiles*__fastcall copy(CLevelFiles*a,CLevelFiles*b,CLevelFiles*c,const Tag&,int){while(a!=b)*c++=*a++;return c;}
template<class T>class allocator{};
template<class T,class A=allocator<T> >class vector{public:T*_M_start,*_M_finish,*_M_end_of_storage;void _M_clear();FABLE_FORCEINLINE T*_M_allocate_and_copy(unsigned,T*,T*);vector&operator=(const vector&);};
template<class T,class A>__declspec(noinline)void vector<T,A>::_M_clear(){_Destroy(_M_start,_M_finish);free(_M_start);}
template<class T,class A>FABLE_FORCEINLINE T*vector<T,A>::_M_allocate_and_copy(unsigned n,T*a,T*b){T*fresh=n?(T*)malloc(n*sizeof(T)):0;uninitialized_copy(a,b,fresh,__false_type());return fresh;}
template<class T,class A>vector<T,A>&vector<T,A>::operator=(const vector&rhs){
 if(&rhs!=this){
  const unsigned count=rhs._M_finish-rhs._M_start;
  if(count>unsigned(_M_end_of_storage-_M_start)){
   T*fresh=_M_allocate_and_copy(count,rhs._M_start,rhs._M_finish);
   _M_clear();
   _M_start=fresh;
   _M_end_of_storage=_M_start+count;
  }
  else if(unsigned(_M_finish-_M_start)>=count){
   T*copied=copy(rhs._M_start,rhs._M_finish,_M_start,__false_type(),0);
   _Destroy(copied,_M_finish);
  }
  else{
   copy(rhs._M_start,rhs._M_start+(_M_finish-_M_start),_M_start,__false_type(),0);
   uninitialized_copy(rhs._M_start+(_M_finish-_M_start),rhs._M_finish,_M_finish,__false_type());
  }
  _M_finish=_M_start+count;
 }
 return*this;
}
}
template CLevelLoader::CObject::CLevelFiles * __fastcall std::uninitialized_copy<std::__false_type>(CLevelLoader::CObject::CLevelFiles *, CLevelLoader::CObject::CLevelFiles *, CLevelLoader::CObject::CLevelFiles *, std::__false_type const &);
