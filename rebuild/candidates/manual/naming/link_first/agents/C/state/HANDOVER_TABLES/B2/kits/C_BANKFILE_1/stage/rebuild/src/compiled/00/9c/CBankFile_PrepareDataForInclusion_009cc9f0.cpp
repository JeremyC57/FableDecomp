// CBankFile::PrepareDataForInclusion(unsigned long id, const CArray<CCharString>& source_files, unsigned long entry_type,
//   CCountedPointer<CBankStateBlock> state_block, CDataOutputStream& data, CDataOutputStream& file_info) -- copies the first source file into the data stream
// Leaf: ?PrepareDataForInclusion@CBankFile@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC9F0, 302 bytes; slot 16 of the class table 0x0129B54C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CCharString::ToWideString 0x0099E480, CDiskFileWin32::Open 0x0099A6A0 / Read 0x0099A960 / Close 0x0099A920, malloc 0x00BFEA0E, free 0x00BFEA14,
//   CDataOutputStream::Write (slot 4), operator delete 0x00BFE9BC.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CBankFile.h"

void CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>& source_files, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream& data, CDataOutputStream&)
{
    CDiskFileWin32 file;
    file.Open(source_files[0].ToWideString(), FILE_ACCESS_READ, 4);
    unsigned long size = file.GetLength();
    CArray<unsigned char> buffer(size);
    file.Read(buffer.GetAsCArray(), size, 0);
    data.Write(buffer.GetAsCArray(), size);
    file.Close();
}
