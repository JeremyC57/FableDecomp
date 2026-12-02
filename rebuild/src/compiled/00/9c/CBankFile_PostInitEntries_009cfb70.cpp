// CBankFile::PostInitEntries() -- sorts the symbol-CRC index if it is dirty, trims its storage, and packs the runtime data of a read-only bank
// Leaf: ?PostInitEntries@CBankFile@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CFB70, length 69 bytes. Ego_r.pdb 0x00B1CF60 ?PostInitEntries@CBankFile@@AAEXXZ (private).
// Callees: the /Gr STLport std::sort of the 8-byte pairs @ 0x009B85A0 (inline CVectorMap::Update / Sort), the CVectorMap's inherited
//   CArray<std::pair<unsigned long, unsigned long> >::DeallocateUnusedMemory @ 0x009B7B10 (Ego_r.pdb / FableWin.pdb
//   ?DeallocateUnusedMemory@?$CArray@U?$pair@KK@std@@@@QAEXXZ), CBankFile::PackRuntimeData() @ 0x009CD740 (private, tail jump).
// wfr3 C12 (2026-12-02): ported off the row-local CBankFile / CCRCVectorMap models onto engine/CBankFile.h (ReadOnly +0x8D,
//   SymbolCRCIndices CVectorMap<unsigned long, unsigned long> +0xD0 under FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26) with the opt-in set of
//   the landed TU-mate 0x009CFBC0 CBankFile::ReadEntryList, whose inline PostInitEntries body (FableWin 0x02F9C690: Update, the storage
//   trim, optional runtime packing) is this out-of-line copy.
#define FABLE_RETAIL_BANKFILE_FILENAME_COPY_SITE_PASS26
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_BANKFILE_INDEX_UPDATE_PASS26
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CARRAY_DEALLOCATEUNUSEDMEMORY
#define FABLE_RETAIL_CBANKFILE_READENTRIES_PASS26
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILE_CRUNTIMEDATA_CTOR
#define FABLE_RETAIL_CBANKFILE_ALLOCATEBUFFERS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_CFILEDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_LOADGAME_PASS24
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#include <stddef.h>
#include <string.h>
void* operator new[](size_t);
void operator delete[](void*) throw();
#include "engine/CBankFileDataTypeCount.h"
#include "engine/CVectorMap.h"
#include "engine/CBankFile.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CFileDataInputStream.h"

void CBankFile::PostInitEntries()
{
    SymbolCRCIndices.Update();
    SymbolCRCIndices.DeallocateUnusedMemory();
    if (ReadOnly)
        PackRuntimeData();
}
