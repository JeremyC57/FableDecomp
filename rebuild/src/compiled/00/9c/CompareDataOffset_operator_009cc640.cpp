// CBankFile::CompareDataOffset::operator()(unsigned long a, unsigned long b) -- sort predicate of CBankFile entry indices by their data offset in the bank (packed offsets when present, else the runtime-data array)
// Leaf: ??RCompareDataOffset@CBankFile@@QAE_NKK@Z
// Retail: Fable.exe @ 0x009CC640, 94 bytes, `__fastcall`, `ret 8`. Ego_r.pdb ??RCompareDataOffset@CBankFile@@QAE_NKK@Z (the
// nested CBankFile::CompareDataOffset { CBankFile* BankFile; }, used by std::sort over the entry indices; it is modelled at
// namespace scope here because the shared header's CBankFile cannot take a nested class). Six callers in the sort helpers
// around 0x009D2E51..0x009D36E3.
// Callees: CPackedUIntArray::operator[](unsigned long) 0x00A629F0.
// Layout: engine/CBankFile.h with FABLE_RETAIL_BANK_FILE (retail 12-byte CArrays): RuntimeData +0x20 (CArray of 12-byte
// CRuntimeData, DataOffset first), PackedDataOffset +0x38 (CPackedUIntArray: PackedInts +0, Size +4, Bits +8, Bias +0xC).
// Shape: the per-index offset is an inline helper whose array members come from inline reference accessors (a reference
// local hoists the `lea ecx,[eax+38h]` above the test); packed offsets are indexed 1-based (`index - 1`); the unsigned
// compare returns through `cmp ; sbb ; neg`.
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_PACKRUNTIMEDATA
#define FABLE_RETAIL_CBANKFILE_ENTRYDATA_INLINE
#define FABLE_RETAIL_CBANKFILE_COMPAREDATAOFFSET_ONE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_MINION_SORT_POINTER_TRAITS_PASS31
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_INLINE_MAKE_HEAP
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#include "engine/CBankFile.h"
#include "stlport/fable_containers.h"

// One source file, as in retail (lib_bank_file.cpp 2167-2169 in FableWin.pdb): the call operator, then the sort functions of InitBlockOrder that expand it.
bool CBankFile::CompareDataOffset::operator()(unsigned long a, unsigned long b)
{
    return BankFile->GetEntryDataOffset(a) < BankFile->GetEntryDataOffset(b);
}

typedef CBankFile::CompareDataOffset TComp;
template unsigned long* FABLE_STLP_FASTCALL std::__unguarded_partition(unsigned long*, unsigned long*, unsigned long, TComp);            // 0x009D2ED0
template void FABLE_STLP_FASTCALL std::__unguarded_linear_insert(unsigned long*, unsigned long, TComp);                                  // 0x009D2FC0
template void std::__push_heap(unsigned long*, int, int, unsigned long, TComp);                                                          // 0x009D3040
template void std::__adjust_heap(unsigned long*, int, int, unsigned long, TComp);                                                        // 0x009D3750
template void __fastcall std::__insertion_sort(unsigned long*, unsigned long*, TComp);                                                   // 0x009D3B90
template void __fastcall std::__partial_sort(unsigned long*, unsigned long*, unsigned long*, unsigned long*, TComp);                     // 0x009D4620
