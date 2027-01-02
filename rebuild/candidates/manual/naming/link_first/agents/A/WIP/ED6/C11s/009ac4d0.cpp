// NBankFileManager::CRetailBank::CRetailBank() -- an unopened retail bank: no disk or threaded file, DMA off, an empty contained-bank map and an empty file path
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AC4D0, 84 bytes, plain `ret`.
// Leaf: ??0CRetailBank
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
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
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CBaseClassNonCopyable.h"           // ~CBaseClassNonCopyable 0x0099A300 (protected virtual)
#include "engine/CCountedPointer.h"                    // retail model (8 bytes: Data, Info)

class CDiskFileWin32;
class CThreadedFile;

namespace NBankFileManager {
class CContainedBank {
public:
    unsigned long DataVersion;                          // +0x00
    unsigned long EntryCount;                           // +0x04
    unsigned long InfoOffset;                           // +0x08
    unsigned long InfoSize;                             // +0x0C
    unsigned long Alignment;                            // +0x10
};
class CRetailBank : public CBaseClassNonCopyable {      // vtable 0x0129B010
public:
    CRetailBank();
    CCountedPointer<CDiskFileWin32>                 DiskFile;           // +0x04
    CCountedPointer<CThreadedFile>                  ThreadedFile;       // +0x0C
    bool                                            UseDMA;             // +0x14
    std::map<CCharString, CContainedBank>           ContainedBanks;     // +0x18
    CCharString                                     FilePath;           // +0x24
};

CRetailBank::CRetailBank()
    : UseDMA(false)
{
}
} // namespace NBankFileManager