// std::list<T_0057fdbd>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x0057F58E) then free the sentinel node
// Leaf: ??1list_T_0057fdbd@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/57/CActiveFile_OnReadFinished_0057fdbd.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x0057F58E) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder (size-optimised TU: pop ecx)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057FDBD, 23 bytes.
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
class CHeroMarriageInfo;
typedef std::_List_base<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo> > CMarriageListBase;
namespace std {
struct list_T_0057fdbd {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_0057fdbd();
};
}
std::list_T_0057fdbd::~list_T_0057fdbd()
{
    ((CMarriageListBase*)this)->clear();             // 0x0057F58E
    if (_M_node)
        free(_M_node);
}
