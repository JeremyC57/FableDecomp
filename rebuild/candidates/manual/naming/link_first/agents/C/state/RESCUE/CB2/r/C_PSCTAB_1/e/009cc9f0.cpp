// CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>& filenames, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream& data, CDataOutputStream&) -- copy the first source file into the bank's stream
// Leaf: ?PrepareDataForInclusion@CBankFile@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CC9F0, 302 bytes, `ret 1Ch` (seven argument words). Slot 16 of CBankFile's class table 0x0129B54C.
// Callees: CCharString::ToWideString 0x0099E480, CDiskFileWin32::Open 0x0099A6A0 / Read 0x0099A960 / Close 0x0099A920, malloc 0x00BFEA0E, free
//   0x00BFEA14, the stream's Write (slot 4), operator delete 0x00BFE9BC (the state block's count block).
// Class (account C, 2026-12-27): engine/CBankFile.h and engine/CBankStateBlock.h; name and parameters as in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. The source name is
//   filenames[0], the buffer a CArray<unsigned char>(size) (was a local model with other parameter types). CDiskFileWin32's class table
//   0x0122D06C stays whole.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "fable_string.h"
#include "engine/CDiskFileWin32.h"
#include "engine/CDataOutputStream.h"
#include "engine/CBankStateBlock.h"
#include "engine/CBankFile.h"

void CBankFile::PrepareDataForInclusion(unsigned long, const CArray<CCharString>& filenames, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream& data, CDataOutputStream&)
{
    CDiskFileWin32 file;
    file.Open(filenames[0].ToWideString(), FILE_ACCESS_READ, 4);
    unsigned long size = file.GetLength();
    CArray<unsigned char> buffer(size);
    file.Read(buffer.GetAsCArray(), size, 0);
    data.Write(buffer.GetAsCArray(), size);
    file.Close();
}
