// the destructor of the list of the maintained events -- the base destructor, expanded
// Leaf: ??1?$list@VCMaintainedEvent@@V?$allocator@VCMaintainedEvent@@@std@@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/9e/CActiveFile_OnReadFinished_009e48f0.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x009E4710) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E48F0, 25 bytes.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/C2DVector.h"
#include "engine/C3DVector.h"
#include "engine/CInputEvent.h"
#include "engine/CMaintainedEvent.h"
#include "stlport/fable_containers.h"
typedef CMaintainedEvent TElem;
template std::list<TElem>::~list();
