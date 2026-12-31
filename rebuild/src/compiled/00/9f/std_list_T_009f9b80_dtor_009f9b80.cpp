// the base destructor of the list of the profile tree -- clear(), then the end node goes
// Leaf: ??1?$_List_base@UCProfileTreeEntry@CProfileManager@@V?$allocator@UCProfileTreeEntry@CProfileManager@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9f/CActiveFile_OnReadFinished_009f9b80.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009F9B30) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F9B80, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPROFILEMANAGER_PROFILETREE_ONE
#include "engine/CProfileManager.h"
#include "stlport/fable_containers.h"
typedef CProfileManager::CProfileTreeEntry TElem;
template std::_List_base<TElem, std::allocator<TElem> >::~_List_base();
