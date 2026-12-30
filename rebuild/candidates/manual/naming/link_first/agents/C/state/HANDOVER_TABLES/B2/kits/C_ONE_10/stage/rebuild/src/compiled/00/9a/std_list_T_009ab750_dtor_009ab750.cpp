// the base destructor of the list of the retail banks -- clear(), then the end node goes
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCRetailBank@NBankFileManager@@@@V?$allocator@V?$CCountedPointer@VCRetailBank@NBankFileManager@@@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9a/CActiveFile_OnReadFinished_009ab750.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009AAE50) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AB750, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NBankFileManager { class CRetailBank; }
typedef CCountedPointer<NBankFileManager::CRetailBank> TElem;
template std::_List_base<TElem, std::allocator<TElem> >::~_List_base();
