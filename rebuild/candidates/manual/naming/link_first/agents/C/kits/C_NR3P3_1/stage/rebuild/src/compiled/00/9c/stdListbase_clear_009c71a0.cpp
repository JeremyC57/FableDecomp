// std::_List_base::clear() -- (_List_base<CFileInstaller::CActiveFile>) STLport 4.6 list clear for CFileInstaller::ActiveFiles: walk the nodes, run each active file's implicit destructor (both pending lists, the zlib decompressor, the file-info counted pointer) and free the node, then link the sentinel to itself
// Leaf: ?clear@?$_List_base@VCActiveFile@CFileInstaller@@V?$allocator@VCActiveFile@CFileInstaller@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C71A0, 264 bytes, thiscall. Callers: 0x009C5296, 0x009C7583, 0x009C7763 (the
//   unreferenced list destructors beside it).
// Element: CFileInstaller::CActiveFile, retail 0xB0 bytes (copy constructor 0x009C72B0): PFileInfo CCountedPointer at +0x1C
//   (Data +0x1C, Info +0x20), StartTime +0x30, Decompressor CCompressorZlib at +0x38 (retail 0x58 bytes), PendingWrites
//   list<CPendingWrite> +0x90, PendingDecompression list<CActiveRead*> +0x94, DecompressSrcPos.. +0x98..+0xA8,
//   DecompressFinish +0xAC. The class comes from engine/CFileInstaller.h.
// Callees: CCompressorZlib::~CCompressorZlib @ 0x00A3ACC0, CCPPointerInfo delete function through Info+4 (__fastcall, ecx =
//   Info->Data), 0x00BFE9BC operator delete (the info block), 0x00BFEA14 free (list nodes and sentinels).
// Shape: node frees have no null test, the pending-list sentinel frees do (~_List_base); the counted pointer re-reads
//   Info after the decrement and clears Data/Info last.
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CFILEINSTALLER_CACTIVEFILE_IMPLICIT_DTOR
#include "engine/CFileInstaller.h"
template void std::_List_base<CFileInstaller::CActiveFile, std::allocator<CFileInstaller::CActiveFile> >::clear();
