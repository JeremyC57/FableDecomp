// the destructor of the list of the file infos -- the base destructor, expanded
// Leaf: ??1?$list@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@V?$allocator@V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9c/CActiveFile_OnReadFinished_009c7020.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009C6CC0) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C7020, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/CFileInstaller.h"
#include "stlport/fable_containers.h"
typedef CCountedPointer<const CFileInstaller::CFileInfo> TElem;
template std::list<TElem>::~list();
