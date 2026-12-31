// the destructor of the list of the subtitles -- the base destructor, expanded
// Leaf: ??1?$list@UCSubTitle@@V?$allocator@UCSubTitle@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9b/CActiveFile_OnReadFinished_009be190.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009BE060) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BE190, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "stlport/fable_containers.h"
struct CSubTitle;
typedef CSubTitle TElem;
template std::list<TElem>::~list();
