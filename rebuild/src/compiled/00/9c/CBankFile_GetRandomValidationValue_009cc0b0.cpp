// CBankFile::GetRandomValidationValue() -- a pseudo-random bank validation word: CRC32 of the current system time (SYSTEMTIME, 16 bytes), retried until the value is above 1
// Leaf: ?GetRandomValidationValue@CBankFile@@AAEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CC0B0, length 163 bytes, static (__cdecl, plain `ret`).
// Callees: GetSystemTime (kernel32 import 0x0143FE18, held in esi). Data: the CRC32 table @ 0x0129A168 (0x77073096, ...).
// Shape: the byte loop is unrolled four times by the optimiser; each step is `table[p[i] ^ (crc & 0xff)] ^ (crc >> 8)`
// starting from 0; the retry test is unsigned (`jbe`).
// NF479 (Codex pass 29 name fixes): the CRC-32 table at 0x0129A168 is the global ?CRC32TAB@@3QBKB (raw Ego_r / FableWin / Ego_d PDB publics).
// Port (NF534 P6, 2026-11-30): the row-local CBankFile view moves onto engine/CBankFile.h (the landed sibling 0x009CE370's macro set;
//   FABLE_RETAIL_CBANKFILE_WRITEFILEINFORMATION declares the private member) and CRC32TAB onto engine/CCRC.h; self
//   ?GetRandomValidationValue@CBankFile@@SAKXZ -> Ego_r / FableWin ?GetRandomValidationValue@CBankFile@@AAEKXZ (private non-static member;
//   the body never reads `this`, so the leaf bytes are unchanged). CRC32TAB is engine/CCRC.h's FABLE_RETAIL_CRC32TAB_PASS29 declaration (under
//   FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27; CCRC::Calc is not used here).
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
#define FABLE_RETAIL_CRC32TAB_PASS29
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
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
#include "engine/CCRC.h"

struct SYSTEMTIME_ {
    unsigned short wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
};
extern "C" __declspec(dllimport) void __stdcall GetSystemTime(SYSTEMTIME_* time);   // import 0x0143FE18

unsigned long CBankFile::GetRandomValidationValue()
{
    unsigned long value;
    do {
        SYSTEMTIME_ time;
        GetSystemTime(&time);
        value = 0;
        const unsigned char* bytes = (const unsigned char*)&time;
        for (unsigned long i = 0; i < sizeof(time); ++i)
            value = CRC32TAB[bytes[i] ^ (value & 0xff)] ^ (value >> 8);
    } while (value <= 1);
    return value;
}
