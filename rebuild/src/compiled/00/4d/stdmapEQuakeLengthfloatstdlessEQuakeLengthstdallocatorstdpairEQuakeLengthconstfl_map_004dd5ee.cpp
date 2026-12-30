// std::list<T_004dd5ee>::~list() -- STLport list destructor: clear the nodes (out-of-line _List_base::clear @ 0x004DBCD4) then free the sentinel node
// Leaf: ??1?$_Rb_tree@W4EQuakeLength@@U?$pair@$$CBW4EQuakeLength@@M@std@@U?$_Select1st@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@U?$less@W4EQuakeLength@@@3@V?$allocator@U?$pair@$$CBW4EQuakeLength@@M@std@@@3@@std@@QAE@XZ
// Renamed (fistp pass, 2026-10-24) from CFileInstaller::CActiveFile::OnReadFinished @ 00/4d/CActiveFile_OnReadFinished_004dd5ee.cpp: 23/25-byte STLport list destructor: `mov esi,ecx ; call clear (0x004DBCD4) ; if (sentinel) free(sentinel)`; the node type T is not recoverable from the bytes (the label CFileInstaller::CActiveFile::OnReadFinished was propagated across 165 byte-twins); descriptive placeholder (size-optimised TU: pop ecx)
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD5EE, 23 bytes.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NCreatureActionEvents.h"   // EQuakeStrength, EQuakeLength
typedef std::_Rb_tree<EQuakeLength, std::pair<const EQuakeLength, float>, std::_Select1st<std::pair<const EQuakeLength, float> >, std::less<EQuakeLength>, std::allocator<std::pair<const EQuakeLength, float> > > TTree;
extern template void TTree::clear();   // 0x004DBCD4
#pragma optimize("s", on)
template TTree::~_Rb_tree();
