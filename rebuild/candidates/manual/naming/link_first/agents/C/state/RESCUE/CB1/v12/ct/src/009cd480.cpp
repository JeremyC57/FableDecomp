// CBankFile::CBankFile() -- an empty bank with a checksum cache of 64 KB
// Leaf: ??0CBankFile@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CD480, 402 bytes; stores the class table 0x0129B54C.
// Callees: CBaseClassNonCopyable's constructor 0x0099A2F0, CPackedUIntArray's 0x00A629C0, CWideString's 0x0099AED0, CCharString's 0x0099E4B0,
//   CChecksumCacheFile's 0x00A60C90, malloc 0x00BFEA0E (the head nodes of the three trees).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CPACKEDUINTARRAY_CTOR
#define FABLE_RETAIL_CPACKEDUINTARRAY_DTOR
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_SYMBOLINDICES
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKFILE_MEMBER_TYPES
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#include "fable_string.h"
#include "engine/CBankFile.h"

CBankFile::CBankFile()
    : ChecksumCache(0x10000)
{
    HeaderSize = 0;
    FileInformationSize = 0;
    FileSize = 0;
    ProgressCallback = 0;
    Size = 0;
    BankFormatVersion = 0x73;
    Alignment = 1;
}

// Fidelity: scaffolding, not retail. The copies of the symbol trees' functions in this object are compiled for size, as their homes 0x005795C3, 0x0057932F, 0x00579599 and 0x0057988C are.
#pragma optimize("s", on)
