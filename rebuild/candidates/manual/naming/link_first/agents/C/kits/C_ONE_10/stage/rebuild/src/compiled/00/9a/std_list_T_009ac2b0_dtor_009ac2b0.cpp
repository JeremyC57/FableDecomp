// the destructor of the list of the retail banks -- the base destructor, expanded
// Leaf: ??1?$list@V?$CCountedPointer@VCRetailBank@NBankFileManager@@@@V?$allocator@V?$CCountedPointer@VCRetailBank@NBankFileManager@@@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9a/CActiveFile_OnReadFinished_009ac2b0.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009AAE50) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AC2B0, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
namespace NBankFileManager { class CRetailBank; }
typedef CCountedPointer<NBankFileManager::CRetailBank> TElem;
template std::list<TElem>::~list();
