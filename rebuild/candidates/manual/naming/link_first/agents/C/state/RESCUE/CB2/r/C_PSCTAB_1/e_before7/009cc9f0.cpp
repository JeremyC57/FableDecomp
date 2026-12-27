// CBankFile::PrepareDataForInclusion(long, const CCountedPointer<CCharString>& source, long, CCountedPointer<CBankEntryInfo> entry, CDataWriter* writer, long) -- open the source file named by `source` read-only on a local CDiskFileWin32, read its whole length into a zeroed byte array, hand the bytes to the writer, close the file (the by-value entry pointer is released on exit)
// Leaf: ?PrepareDataForInclusion@CBankFile@@QAEXJABU?$CSourcePointer@VCCharString@@@@JV?$CCountedPointer@UCBankEntryInfo@@@@PAUCDataWriter@@J@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountInfo (= CCPPointerInfo) members Destroy->DeleteFunc, Object->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC9F0, length 302 bytes (`ret 1Ch`: seven argument words).
// Callees: CBaseClassNonCopyable ctor 0x0099A2F0 / virtual dtor 0x0099A300, CWideString() 0x0099AED0 / ~ 0x0099B510, CCharString::
//          ToWideString 0x0099E480 (result homed in the dead `source` argument slot), CDiskFileWin32::Open 0x0099A6A0 /
//          Read 0x0099A960 / Close 0x0099A920 (direct calls on the local), malloc 0x00BFEA0E / free 0x00BFEA14 (the byte
//          array), the writer's virtual slot 4 (+0x10, Write(data, size)), operator delete 0x00BFE9BC (count block).
// Model: CDiskFileWin32 of engine/CDiskFileWin32.h (class table 0x0122D06C, Opened = false in the constructor's body, inline
//          destructor calling Close); the unused arguments are unnamed (types unknown, descriptive).
// Shape: the byte array is the STLport vector(n): _Vector_base(n) allocates (null on 0) and sets the end of storage,
//          uninitialized_fill_n of unsigned char is the memset intrinsic (`rep stosd ; rep stosb`); the data pointer is
//          the CArray `size() ? begin : (T*)this` accessor, evaluated twice; the source is reached through a counted
//          pointer's inline operator-> (the plain struct member form picks other registers).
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
#include "engine/CBankFile.h"

class CBankStateBlock {                            // no shared header; table 0x0129C82C (FableWin.pdb names), as in 0x009CE5E0
public:
    virtual ~CBankStateBlock();                                  // slot 0
    virtual void GetDefault(CBankStateBlock& block);             // slot 1
    virtual unsigned long CreateCRC();                           // slot 2
};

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
