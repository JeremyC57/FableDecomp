// CActiveFile::CActiveFile(const CActiveFile& other) -- memberwise copy of a file-installer active file: handles, offsets and sizes, the counted file-info pointer (AddRef), the start time, the zlib decompressor, both STLport lists (fresh sentinel + range insert) and the decompression state
// Leaf: ??0CActiveFile@CFileInstaller@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C72B0, length 304 bytes (`ret 4`).
// Callees: CCompressorZlib::CCompressorZlib(const CCompressorZlib&) @ 0x009C7060 (landed), malloc @ 0x00BFEA0E,
//          list<CPendingWrite>::_M_insert_dispatch @ 0x009C69C0, list<CActiveRead*>::_M_insert_dispatch @ 0x009C6A10
//          (manifest "CActiveFile::CopyList_20byte/_12byte": node sizes 0x14 and 0x0C).
// Callers: the CFileInstaller active-file vector's fill/resize paths (0x009C5456, 0x009C76C5, 0x009C77AC, ...).
// Layout: the PDB CActiveFile (CFileInstaller flavour, 200 bytes) with retail containers: the CCompressorZlib is
// 0x58 bytes (landed 0x009C7060: 12-byte vector), each STLport list is its 4-byte sentinel pointer, so the lists
// sit at +0x90/+0x94 and the decompression state at +0x98..+0xac (engine/CActiveFile.h is the PDB layout:
// Decompressor 0x5c, lists 12 bytes -- local model).
// Shape: the compiler's memberwise copy written out; the CCountedPointer copy tests Info after the store
// (`test ; mov ; je ; inc [eax]`); the STLport list copy is `_List_base(alloc)` (proxy zero store, malloc'd
// sentinel linked to itself) + `insert(begin(), x.begin(), x.end())` -> out-of-line `_M_insert_dispatch(pos,
// first, last, __false_type)`. `iterator` has a user copy ctor (built in its argument slot: `push ecx ;
// mov ecx,esp ; mov [ecx],eax`), `const_iterator` only a converting one (plain pushes); the tag is a named
// local (the dead `other` slot, `lea ebp,[esp+14h]`).
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#define FABLE_RETAIL_CFILEINSTALLER_CACTIVEFILE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_DTOR_DECL_ONLY
#include "engine/CFileInstaller.h"

CFileInstaller::CActiveFile::CActiveFile(const CActiveFile& other)
    : SrcFileHandle(other.SrcFileHandle), DstFileHandle(other.DstFileHandle), CurrentSrcOffset(other.CurrentSrcOffset),
      NoBytesRead(other.NoBytesRead), NoBytesWritten(other.NoBytesWritten), InputSize(other.InputSize),
      OutputSize(other.OutputSize), PFileInfo(other.PFileInfo), MinWriteSize(other.MinWriteSize),
      MinReadSize(other.MinReadSize), StartTime(other.StartTime), Decompressor(other.Decompressor),
      PendingWrites(other.PendingWrites), PendingDecompression(other.PendingDecompression),
      DecompressSrcPos(other.DecompressSrcPos), DecompressDstPos(other.DecompressDstPos),
      PDecompressSrcBuffer(other.PDecompressSrcBuffer), PDecompressDstBuffer(other.PDecompressDstBuffer),
      DecompressDstUsed(other.DecompressDstUsed), DecompressFinish(other.DecompressFinish)
{
}
