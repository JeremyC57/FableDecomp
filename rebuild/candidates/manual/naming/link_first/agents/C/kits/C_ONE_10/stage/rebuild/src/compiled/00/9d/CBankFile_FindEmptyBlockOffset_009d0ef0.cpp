// CBankFile::FindEmptyBlockOffset(unsigned long size) -- first aligned file offset after the header where `size` bytes fit between the blocks (walking the entries in offset order), else the aligned end of the last block
// Leaf: ?FindEmptyBlockOffset@CBankFile@@AAEKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D0EF0, length 203 bytes (+5 int3), ret 4.
// Callees: CBankFile::InitBlockOrder @ 0x009D0630 (sorts BlockOrder), CPackedUIntArray::operator[] @ 0x00A629F0 (inline
// GetEntryDataOffset / GetEntryDataSize, as the landed 0x009CC270 / 0x009CC240).
// Shape: the inline Align (`(v + Alignment - 1) / Alignment * Alignment`, unsigned div) for the header size and each
// block end; the iterator lives in ebp, the entry index is a named local read once (ebx), the end pointer is re-read after the calls, the block offset spills to the frame.
// Layout: the landed retail CBankFile model (0x009CC240) plus Alignment +0x98, HeaderSize +0xa0 (PDB +0xb0), BlockOrder +0xe0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_FILE_DATA_OUTPUT_STREAM
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILE_MEMBER_TYPES
#define FABLE_RETAIL_CBANKFILE_BLOCKORDER_ONE
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CFileDataOutputStream.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CBankFile.h"

unsigned long CBankFile::FindEmptyBlockOffset(unsigned long size)
{
    InitBlockOrder();
    unsigned long offset = Align(HeaderSize);
    for (unsigned long* it = BlockOrder.begin(); it != BlockOrder.end(); ++it) {
        unsigned long entry = *it;
        unsigned long blockOffset = GetEntryDataOffset(entry);
        unsigned long blockSize = GetEntryDataSize(entry);
        if (blockOffset - offset >= size)
            break;
        offset = Align(blockSize + blockOffset);
    }
    return offset;
}
