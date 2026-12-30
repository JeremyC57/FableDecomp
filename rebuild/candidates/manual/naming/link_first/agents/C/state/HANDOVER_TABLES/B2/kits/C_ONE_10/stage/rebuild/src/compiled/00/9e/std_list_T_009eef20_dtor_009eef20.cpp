// the destructor of the list of the console command lines -- the base destructor, expanded
// Leaf: ??1?$list@VCConsoleCommandLine@@V?$allocator@VCConsoleCommandLine@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9e/CActiveFile_OnReadFinished_009eef20.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009EE7B0) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EEF20, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CConsoleCommandLine.h"
#include "stlport/fable_containers.h"
typedef CConsoleCommandLine TElem;
template std::list<TElem>::~list();
