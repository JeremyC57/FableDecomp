// NBankFileManager::CRetailBank::CRetailBank() -- an unopened retail bank: no disk or threaded file, DMA off, an empty contained-bank map and an empty file path
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AC4D0, 84 bytes, plain `ret`.
// Leaf: ??0CRetailBank@NBankFileManager@@QAE@XZ
// Callees: the root base constructor @ 0x0099A2F0 (stores the CBaseClassNonCopyable vtable 0x0129A7C4; declared ??0CBase@@QAE@XZ as
//          the landed rows do), malloc @ 0x00BFEA0E (the 0x28-byte map header node), CCharString::CCharString() @ 0x0099E4B0.
//          Vtable 0x0129B010 (NBankFileManager::CRetailBank; its deleting dtor 0x009AC7A0 is landed).
// Layout: Ego_r.pdb CRetailBank: DiskFile (CCountedPointer<CDiskFileWin32>) +0x04, ThreadedFile (CCountedPointer<CThreadedFile>) +0x0c,
//         UseDMA +0x14, ContainedBanks (map<CCharString, CContainedBank>) +0x18, FilePath +0x24 -- the retail map is the 12-byte
//         STLport tree {header, node count, empty compare}, so FilePath follows at +0x24 (rebuild/include/fable_retail_banks.h).
// Shape: the counted pointers' inline default ctors (Data, Info = 0) and the flag through one zero register (ebx); the STLport
//        _Rb_tree_base ctor (header zeroed by the alloc proxy, then allocate(1): a 0x28-byte node, 0x10 links + the 24-byte
//        pair) runs before the derived _Rb_tree's node count (a flat ctor stores the count before the malloc), then
//        _M_empty_initialize (red colour byte, null root, leftmost = rightmost = header,
//        each through a re-read of the header pointer).
// The class, the map and the counted pointers are the shared ones (fable_retail_banks.h, stlport/fable_map.h, engine/CCountedPointer.h).
// Unit: the destructor 0x009AC7C0 is a thin row of this file. FableWin.pdb and Ego_r.pdb have both in lib_bank_file_manager.obj: in FableWin the constructor with its line (lib_bank_file_manager.hpp 44), the destructor without any.
//   The destructor is the compiler's, so the class does not declare one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CBANKFILEMANAGER
#include "fable_retail_banks.h"
namespace NBankFileManager {
CRetailBank::CRetailBank()
    : UseDMA(false)
{
}
}
