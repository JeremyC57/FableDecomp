// std::list<T_008fbd80>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x008FBAB0) then free the sentinel node
// Leaf: ??1list_T_008fbd80@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/8f/CActiveFile_OnReadFinished_008fbd80.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x008FBAB0) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x008FBD80, 25 bytes.

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
class CPhysicsMeshObject;
namespace std { template <class T1> class allocator; }
extern "C" void __cdecl free(void*);
namespace std {
struct list_T_008fbd80 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_008fbd80();
};
}
std::list_T_008fbd80::~list_T_008fbd80()
{
    ((std::_List_base<CPhysicsMeshObject,std::allocator<CPhysicsMeshObject> >*)this)->clear();
    if (_M_node)
        free(_M_node);
}
