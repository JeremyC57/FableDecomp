// std::_List_base<NParticleEngine::CDecal*, std::allocator<NParticleEngine::CDecal*> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCDecal@NParticleEngine@@V?$allocator@PAVCDecal@NParticleEngine@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF6770, 62 bytes, thiscall. The 5-byte jump to it at 0x00AF6C80 is ~list.
// Element type: NParticleEngine::CParticleSystem::Decals; called by ~CParticleSystem 0x00AF5900.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NParticleEngine { class CDecal; }
template std::_List_base<NParticleEngine::CDecal*, std::allocator<NParticleEngine::CDecal*> >::~_List_base();
