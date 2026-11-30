// CBankFile::InternalWriteEntryData(unsigned long index, unsigned long start, const void* data, unsigned long size) -- write part of an entry's data: on the first write reopen the bank file for writing at the same position, seek to the entry offset + start, write, and when the write ends the entry pad it to the alignment and clear the entry's pending-update flag
// Leaf: ?InternalWriteEntryData@CBankFile@@QAEXKKPBXK@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CCCD0, length 229 bytes (+11 int3), ret 0x10.
// Callees: CPackedUIntArray::operator[] @ 0x00A629F0 (inline GetEntryDataSize / GetEntryDataOffset, as the landed
// 0x009CC240 / 0x009CC270), the disk file's (+0x7c) virtual slots 7 (+0x1c, GetPosition), 2 (+0x08, Close), 1 (+0x04,
// Open(const CWideString&, access 2, flags 4)), 5 (+0x14, Seek) and 4 (+0x10, Write(data, size, 0)); CBankFile::WritePadding
// (unsigned long) @ 0x009CCB20.
// Shape: entry size (ebp) then entry offset (ebx) through the inline getters; the reopen block keeps the saved position in
// edi; the padding is `(size + Alignment - 1) / Alignment * Alignment - size` (unsigned div). UpdateData[index]->RequiresUpdate (+0x14) is the
// entry's pending flag.
// Layout: the landed retail CBankFile model (0x009CC240), plus Filename +0x84 (CWideString), WrittenToFile +0x8e,
// Alignment +0x98.
// NF556 (2026-11-30): onto engine/CBankFile.h (FABLE_RETAIL_CBANKFILE_ENTRYWRITE declares the member; the WriteFileInformation opt-in set
//   of the landed 0x009CE370 gives the Ego_r.pdb BankFile / Filename members, the private MakeWritable inline and the WritePadding
//   declaration; ENTRYDATA_INLINE the GetEntryDataSize / GetEntryDataOffset inline bodies): self ?InternalWriteEntryData@CBankFile@@QAEXKKPBXK@Z
//   (Ego_r + FableWin), WritePadding the PDB ?WritePadding@CBankFile@@AAEXK@Z already tabled to 0x009CCB20 (witness 0x009CE370).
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
#define FABLE_RETAIL_CBANKFILE_ENTRYWRITE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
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

void CBankFile::InternalWriteEntryData(unsigned long index, unsigned long dest_offset, const void* src_data, unsigned long src_size)
{
    unsigned long entry_size = GetEntryDataSize(index);
    unsigned long entry_offset = GetEntryDataOffset(index);
    MakeWritable();
    BankFile->SetPosition(entry_offset + dest_offset);
    BankFile->Write(src_data, src_size, 0);
    if (dest_offset + src_size == entry_size) {
        WritePadding(Align(entry_size) - entry_size);
        UpdateData[index]->RequiresUpdate = false;
    }
}
