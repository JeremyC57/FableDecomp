// std::list<T_004bae90>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x004BA810) then free the sentinel node
// Leaf: ??1list_T_004bae90@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/4b/CActiveFile_OnReadFinished_004bae90.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x004BA810) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BAE90, 25 bytes.

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CGAMESCRIPTTHINGMANAGER_INFO_NAME
#include "engine/CGameScriptThing.h"   // names CGameScriptThingManager::CScriptThingInfo only
extern "C" void __cdecl free(void*);
namespace std {
struct list_T_004bae90 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_004bae90();
};
}
std::list_T_004bae90::~list_T_004bae90()
{
    ((std::_List_base<CGameScriptThingManager::CScriptThingInfo,std::allocator<CGameScriptThingManager::CScriptThingInfo> >*)this)->clear();
    if (_M_node)
        free(_M_node);
}
