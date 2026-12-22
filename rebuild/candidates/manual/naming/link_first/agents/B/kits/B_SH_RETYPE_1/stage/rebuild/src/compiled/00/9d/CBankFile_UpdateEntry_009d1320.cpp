// CBankFile::UpdateEntry(unsigned long index, CDataInputStream& data, unsigned long dataSize, CDataInputStream& info, unsigned long infoSize, bool computeChecksum) -- CRC the entry's disk filenames into its checksum slot, store the info bytes on the update record, resize the entry's data and write it at its aligned offset, clear RequiresUpdate and notify
// Leaf: ?UpdateEntry@CBankFile@@QAEXKAAVCDataInputStream@@K0K_N@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D1320, 726 bytes (`ret 0x18`, esp frame 0x20).
// Callees: CPackedUIntArray::operator[] @ 0x00A629F0, virtual IsDiskFile (slot 17, +0x44), CCharString copy ctor
//          @ 0x0099EC30 / dtor @ 0x0099EAE0 / ToWideString @ 0x0099E480, CWideString dtor @ 0x0099B510,
//          CChecksumCacheFile::GetChecksum @ 0x00A60FB0, CRC32TAB @ 0x0129A168, malloc @ 0x00BFEA0E / free
//          @ 0x00BFEA14 (CArray<char> storage), CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
//          operator delete[] @ 0x00BFEB1C / new[] @ 0x00BFEB22 (inlined SetInfo, landed 0x009CC6F0),
//          InternalResizeEntryData @ 0x009D1260, WriteData @ 0x009CD330, virtual NotifyEntryUpdated (slot 13, +0x34).
// Layout: CBankFile Checksums +0x14, RuntimeData +0x20, UpdateData +0x2c, PackedDataOffset +0x38, PackedDataType +0x58,
//          Alignment +0x98, ChecksumCache +0xf8; CBankFileEntryUpdateData InfoSize +0x04, InfoBuffer +0x08,
//          Filenames +0x0c/+0x10 (CSmallVector<CCharString,8>), RequiresUpdate +0x14 (three pad bytes after the count).
// Shape: `Align(dataSize)` is a named local computed before the WriteData statement (so the padding is simple and
//          the GetEntryDataOffset call-argument is evaluated first: dataSize/index land in edi/ebx, the div/imul run
//          before the IsPacked test); the CArray<char>(n, value) constructor fills through a local `first` pointer
//          and derives _M_finish from it (STLport uninitialized_fill_n), which keeps the start in edx across the
//          inline memset instead of reloading it from the frame.
// Model: the shared headers; members of CBankFile / CBankFileEntryUpdateData; CCRC::Calc and CRC32TAB as in the landed CBankFile::Update 0x009CEC60; WriteData is the PDB name of 0x009CD330.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_FILE_DATA_OUTPUT_STREAM
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CBANKFILE_WRITEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYWRITE
#define FABLE_RETAIL_WAD_ADD_FILE_PASS24
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26      // CBankFileEntryUpdateData::SetInfo inline (its landed copy: 0x009CC6F0)
#define FABLE_RETAIL_CCRC_BANK_STATEMENTS_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29
#define FABLE_RETAIL_STLP_FILL_CHAR
void __cdecl operator delete[](void* block);          // 0x00BFEB1C
void* __cdecl operator new[](unsigned int size);      // 0x00BFEB22
#include <string.h>
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CFileDataOutputStream.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CBankFile.h"
#include "engine/CCRC.h"

void CBankFile::UpdateEntry(unsigned long index, CDataInputStream& data, unsigned long data_size, CDataInputStream& info, unsigned long info_size, bool force)
{
    CBankFileEntryUpdateData* update = UpdateData[index];
    unsigned long type = GetEntryDataType(index);
    unsigned long checksum = 0;
    for (unsigned long i = 0; i < update->GetFileCount(); ++i) {
        if (force && IsDiskFile(type, i)) {
            CCharString filename = update->GetFilename(i);
            unsigned long crc = ChecksumCache.GetChecksum(filename.ToWideString());
            checksum = CCRC::Calc(checksum, &crc, sizeof(crc));
        }
    }
    Checksums[index] = checksum;
    CArray<char> info_bytes(info_size, 0);
    info.Read(info_bytes.GetAsCArray(), info_size);
    update->SetInfo(info_bytes);
    InternalResizeEntryData(index, data_size);
    unsigned long aligned = Align(data_size);
    WriteData(GetEntryDataOffset(index), data, data_size, aligned - data_size);
    update->RequiresUpdate = false;
    NotifyEntryUpdated(type, index, info_bytes);
}
