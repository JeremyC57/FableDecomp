// std::_List_base<NParticleEngine::CParticle*, std::allocator<NParticleEngine::CParticle*> >::~_List_base() -- STLport 4.6 list base destructor: free every node, then the sentinel
// Leaf: ??1?$_List_base@PAVCParticle@NParticleEngine@@V?$allocator@PAVCParticle@NParticleEngine@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AF6710, 62 bytes, thiscall. The 5-byte jump to it at 0x00AF6C30 is ~list.
// Element type: NParticleEngine::CParticleSystem::Particles; called by ~CParticleSystem 0x00AF5900.
// Model: explicit instantiation of the shared header (as the landed 0x006F09D0).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
namespace NParticleEngine { class CParticle; }
template std::_List_base<NParticleEngine::CParticle*, std::allocator<NParticleEngine::CParticle*> >::~_List_base();
