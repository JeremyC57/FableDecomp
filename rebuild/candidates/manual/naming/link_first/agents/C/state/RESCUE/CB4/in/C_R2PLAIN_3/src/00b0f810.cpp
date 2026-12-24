// std::list<T_00b0f810>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x00B0F630) then free the sentinel node
// Leaf: ??1list_T_00b0f810@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/b0/CActiveFile_OnReadFinished_00b0f810.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x00B0F630) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0F810, 25 bytes.

#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
namespace NParticleEngine { class CParticleEmitter; }
template <> void std::_List_base<CIntelligentPointer<NParticleEngine::CParticleEmitter>, std::allocator<CIntelligentPointer<NParticleEngine::CParticleEmitter> > >::clear();   // 0x00B0F630
extern "C" void __cdecl free(void*);
namespace std {
struct list_T_00b0f810 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_00b0f810();
};
}
std::list_T_00b0f810::~list_T_00b0f810()
{
    reinterpret_cast<std::_List_base<CIntelligentPointer<NParticleEngine::CParticleEmitter>, std::allocator<CIntelligentPointer<NParticleEngine::CParticleEmitter> > >*>(this)->clear();
    if (_M_node)
        free(_M_node);
}
