// CBankFile::WritePadding(unsigned long count) -- make the bank file writable (reopen once), then write `count` zero bytes at the current position
// Leaf: ?WritePadding@CBankFile@@AAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CCB20, 156 bytes, __fastcall, ret 4.
// The catalog label (CBankFile::MakeWritable) names the inlined first half: the body of the landed
// CBankFile::MakeWritable() 0x009CBF90 is repeated here verbatim, followed by the zero fill. Callers:
// 0x009CCD9C, 0x009CE57F, 0x009CE960 and the write helper 0x009CD330 (its padding argument).
// Callees: CDiskFile virtual slots 7 (GetPosition), 2 (Close), 1 (Open), 5 (Seek), 4 (Write, +0x10);
// the byte-vector fill constructor 0x009D2A40 (labelled Vector_InitFill), free 0x00BFEA14.
// Layout: the retail CBankFile layout of the landed rows (engine/CBankFile.h is the PDB layout, 0x10 higher
// from +0x38 on): BankFile_Data +0x7C, Filename +0x84 (CWideString), WrittenToFile +0x8E.
// Shape: MakeWritable() inlined; the zero buffer is a local byte vector built by the out-of-line fill
// constructor (n, const value&, const allocator&) whose value and allocator temporaries are both homed
// in the dead `count` argument slot (`lea ecx,[esp+18h] ; push ecx ; lea edx,[esp+1Ch] ; push edx` both
// address it, the zero byte is stored after the pushes); its data pointer is the inline "first, or the
// array's own address when empty" accessor; the vector's inline destructor frees the storage.
// The two temporaries share the dead slot only with a same-TU noinline stand-in for the fill constructor (the
// const-ref taker; extern, VC7.1 gives them their own frame words, 26 lines), and the file pointer is a named local
// read before the accessor (retail loads it into ecx above the empty test).
// B_VECFILL_1 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x009D2A40 is called under the home row's own name.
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
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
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

void CBankFile::WritePadding(unsigned long no_bytes)
{
    MakeWritable();
    if (no_bytes) {
        const CArray<unsigned char> zeros(no_bytes, 0);
        BankFile->Write(zeros.GetAsCArray(), no_bytes, 0);
    }
}
