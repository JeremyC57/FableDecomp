// std::list<T_00b0f790>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x00B0F630) then free the sentinel node
// Leaf: ??1list_T_00b0f790@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/b0/CActiveFile_OnReadFinished_00b0f790.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x00B0F630) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0F790, 25 bytes.

extern "C" void __cdecl free(void*);
template <class> class CIntelligentPointer; namespace NParticleEngine { class CParticleEmitter; }
namespace std {
template <class> class allocator; template <class, class> class _List_base; template <> class _List_base<class CIntelligentPointer<class NParticleEngine::CParticleEmitter>, class std::allocator<class CIntelligentPointer<class NParticleEngine::CParticleEmitter> > > { public: void clear(); }; typedef _List_base<class CIntelligentPointer<class NParticleEngine::CParticleEmitter>, class std::allocator<class CIntelligentPointer<class NParticleEngine::CParticleEmitter> > > BaseOf_list_T_00b0f790;   // 0x00B0F630 (_List_base::clear, out of line)
struct list_T_00b0f790 : public BaseOf_list_T_00b0f790  {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)

    ~list_T_00b0f790();
};
}
std::list_T_00b0f790::~list_T_00b0f790()
{
    clear();
    if (_M_node)
        free(_M_node);
}
