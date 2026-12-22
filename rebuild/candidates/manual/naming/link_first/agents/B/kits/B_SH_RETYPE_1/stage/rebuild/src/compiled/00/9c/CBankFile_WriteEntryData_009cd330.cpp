// CBankFile::WriteData(unsigned long position, CDataInputStream& source, unsigned long size, unsigned long padding) -- make the bank file writable, seek to the entry's position, copy `size` bytes from the source stream into it through a file output stream, then write the zero padding
// Leaf: ?WriteData@CBankFile@@AAEXKAAVCDataInputStream@@KK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CD330, 144 bytes, __fastcall, ret 10h. Called from 0x009D15BB.
// The catalog label (CBankFile::MakeWritable) names the inlined first part (the landed MakeWritable() 0x009CBF90).
// Callees: CDiskFile virtual slots 7 (GetPosition), 2 (Close), 1 (Open), 5 (Seek); CFileDataOutputStream::
// CFileDataOutputStream(CAFile*) 0x00994400 and its destructor 0x00994430 (12 bytes: vptr, name string, file);
// the source stream's copy-out 0x009964E0 (labelled CDataInputStream::ReadWithChunking; __fastcall on the
// source with (output stream, size)); CBankFile::WriteZeros 0x009CCB20 (the zero padding).
// Layout: the retail CBankFile layout of the landed rows: BankFile_Data +0x7C, Filename +0x84, WrittenToFile +0x8E.
// Shape: MakeWritable() inlined, then the seek through the counted pointer (re-read), the output stream as a
// 12-byte local built on the disk file, the copy, the padding (out of line) and the stream's destructor.
// No exception frame: the TU is built without /EHsc.
// Model: the shared headers; the PDB name is ?WriteData@CBankFile@@AAEXKAAVCDataInputStream@@KK@Z (Ego_r 0x00B1B120, FableWin 0x02F991C0; private): the only CBankFile member with these parameters; WritePadding = 0x009CCB20.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDATAINPUTSTREAM_COPYTO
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

void CBankFile::WriteData(unsigned long position, CDataInputStream& source, unsigned long size, unsigned long padding)
{
    MakeWritable();
    BankFile->SetPosition(position);
    CFileDataOutputStream out(*BankFile);
    source.CopyTo(out, size);
    WritePadding(padding);
}
