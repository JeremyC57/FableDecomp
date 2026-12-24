// std::list<T_004eb98f>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x004E8212) then free the sentinel node
// Leaf: ??1list_T_004eb98f@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/4e/CActiveFile_OnReadFinished_004eb98f.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x004E8212) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder (size-optimised TU: pop ecx)
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EB98F, 23 bytes.
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "stlport/fable_map.h"
enum EObjectAugmentationType { EObjectAugmentationType_Force32 = 0x7fffffff };
class CObjectAugmentationParticleSet;
#pragma optimize("s", on)
extern "C" void __cdecl free(void*);
namespace std {
struct list_T_004eb98f {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_004eb98f();
};
}
std::list_T_004eb98f::~list_T_004eb98f()
{
    ((std::_Rb_tree<EObjectAugmentationType,std::pair<EObjectAugmentationType const,CObjectAugmentationParticleSet>,std::_Select1st<std::pair<EObjectAugmentationType const,CObjectAugmentationParticleSet> >,std::less<EObjectAugmentationType>,std::allocator<std::pair<EObjectAugmentationType const,CObjectAugmentationParticleSet> > >*)this)->clear();
    if (_M_node)
        free(_M_node);
}
