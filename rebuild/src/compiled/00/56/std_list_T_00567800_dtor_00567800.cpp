// std::list<T_00567800>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x00566DC0) then free the sentinel node
// Leaf: ??1list_T_00567800@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/56/CActiveFile_OnReadFinished_00567800.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x00566DC0) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x00567800, 25 bytes.

extern "C" void __cdecl free(void*);
#define FABLE_RETAIL_CTCHEROONLINESCOREBOARD_CCLANINFO_ONE
#include "engine/CTCHeroOnlineScoreboard.h"
// The callee with its own name, declared without a layout; the call below goes to it through a cast.
namespace std { template <class T> class allocator; template <class T, class A> class _List_base;
template <> class _List_base<CTCHeroOnlineScoreboard::CClanInfo, allocator<CTCHeroOnlineScoreboard::CClanInfo> > { public: void clear(); }; }   // 0x00566DC0
namespace std {
struct list_T_00567800 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_00567800();
};
}
std::list_T_00567800::~list_T_00567800()
{
    ((_List_base<CTCHeroOnlineScoreboard::CClanInfo, allocator<CTCHeroOnlineScoreboard::CClanInfo> >*)this)->clear();
    if (_M_node)
        free(_M_node);
}
