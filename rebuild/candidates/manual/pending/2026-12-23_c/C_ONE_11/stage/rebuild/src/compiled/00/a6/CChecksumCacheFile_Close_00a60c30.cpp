// CChecksumCacheFile::Close() -- if a cache file is open (non-empty Filename): Save() it, clear the entry map (erase every node, reset the header to the empty state) and reset Filename to L""
// Leaf: ?Close@CChecksumCacheFile@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A60C30, 84 bytes (+12 int3).
// Callees: CWideString::GetLength @ 0x0099B220 (IsOpen), CChecksumCacheFile::Save @ 0x00A60AA0,
//   _Rb_tree<CWideString, pair<const CWideString, CEntry>>::_M_erase @ 0x00A60A00, CWideString::operator=(const wchar_t*)
//   @ 0x0099B800 with L"" @ 0x0122D70C.
// Label: the manifest's `CChecksumCacheFile_Save_WithTreeRebuild` is a guess; PDB FableWin names CChecksumCacheFile::Close.
// Shape: IsOpen() is the inline `Filename.GetLength() != 0`; map::clear() is STLport's inline
//   `if (_M_node_count) { _M_erase(_M_root()); _M_leftmost() = header; _M_root() = 0; _M_rightmost() = header; _M_node_count = 0; }`.
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CCHECKSUMCACHEFILE_SAVE_ONE
#include "engine/CChecksumCacheFile.h"

void CChecksumCacheFile::Close()
{
    if (IsOpen()) {
        Save();
        Entries.clear();
        Filename = L"";
    }
}
