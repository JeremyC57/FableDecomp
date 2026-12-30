// std::list<T_007c4f20>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x007C4E80) then free the sentinel node
// Leaf: ??1list_T_007c4f20@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/7c/CActiveFile_OnReadFinished_007c4f20.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x007C4E80) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C4F20, 25 bytes.
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
extern "C" void __cdecl free(void*);
namespace std {
struct list_T_007c4f20 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    void clear();                                    // 0x007C4E80 (_List_base::clear, out of line)
    ~list_T_007c4f20();
};
}
template <> void std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > >::clear();  // 0x007C4E80
std::list_T_007c4f20::~list_T_007c4f20()
{
    ((std::_List_base<CIntelligentPointer<CThingCreatureBase>, std::allocator<CIntelligentPointer<CThingCreatureBase> > >*)this)->clear();
    if (_M_node)
        free(_M_node);
}
