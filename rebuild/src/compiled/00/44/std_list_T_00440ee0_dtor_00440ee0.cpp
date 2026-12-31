// std::list<T_00440ee0>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x004407B0) then free the sentinel node
// Leaf: ??1list_T_00440ee0@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/44/CActiveFile_OnReadFinished_00440ee0.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x004407B0) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x00440EE0, 25 bytes.

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CStatBar.h"
extern "C" void __cdecl free(void*);
namespace std {
struct list_T_00440ee0 {
    void* _M_node;                                   // +0x00 the sentinel node (STLport _List_base)
    ~list_T_00440ee0();
};
}
std::list_T_00440ee0::~list_T_00440ee0()
{
    ((_List_base<NPlayerGui::CStatBar::CChangeText, allocator<NPlayerGui::CStatBar::CChangeText> >*)this)->clear();   // 0x004407B0
    if (_M_node)
        free(_M_node);
}
