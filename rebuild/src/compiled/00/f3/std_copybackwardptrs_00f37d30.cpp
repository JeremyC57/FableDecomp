// Leaf: ??$__copy_backward_ptrs@PAUCResourceEntry@CGPUScratchBufferTextureManager@@PAU12@@std@@YIPAUCResourceEntry@CGPUScratchBufferTextureManager@@PAU12@00ABU__false_type@0@@Z
// std::__copy_backward_ptrs<CResourceEntry*, CResourceEntry*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: copy the range backward and return its new beginning.
// Identity: STLport 4.6 _algobase.h has two parameters here, <_BidirectionalIter1,_BidirectionalIter2>, and the one caller, vector<CResourceEntry>::_M_fill_insert 0x00F381F0 (0x00F3827E), binds this name.
// The shared stlport/fable_containers.h has the same body, but VC7.1 does not expand its plain inline __copy_backward for this 44-byte record (25 bytes and a call); the loop is forced inline here.
// Layout: real PDB record fields/class keys and sizes40/44/44; shared CPixelFormat reused. No matching record header; outer classes supply actual nested naming scope only. Ordinary trivial assignment emits rep movsd per record.
#include "fable_compiler.h"
#ifndef _MSC_VER
#define __fastcall
#endif
enum EResourceType{RESOURCE_NONE};enum ESurfaceMultisampleType{MS_NONE};enum ESurfacePool{POOL_NONE};class CTexture;class CSurface;class C2DExtentsI{public:long X,Y;};
#include "engine/CPixelFormat.h"
class CGPUScratchBufferTextureManager{public:struct CResourceEntry{EResourceType ResourceType;CTexture* Texture;CSurface* Surface;long PageIndex;C2DExtentsI Dimensions;long NoLevels;CPixelFormat PixelFormat;ESurfaceMultisampleType MultiSampleType;unsigned long UseageFlags;ESurfacePool MemoryPool;};};
#ifndef _MSC_VER
#define __forceinline inline
#endif
namespace std{struct __false_type{};struct random_access_iterator_tag{};template<class Iter,class Out,class Distance>FABLE_FORCEINLINE Out __fastcall __copy_backward(Iter first,Iter last,Out result,const random_access_iterator_tag&,Distance*){for(Distance n=last-first;n>0;--n)*--result=*--last;return result;}template<class I,class O>O __fastcall __copy_backward_ptrs(I first,I last,O result,const __false_type&){return __copy_backward(first,last,result,random_access_iterator_tag(),(int*)0);}}
typedef CGPUScratchBufferTextureManager::CResourceEntry Element;
template Element* __fastcall std::__copy_backward_ptrs<Element*,Element*>(Element*,Element*,Element*,const std::__false_type&);
