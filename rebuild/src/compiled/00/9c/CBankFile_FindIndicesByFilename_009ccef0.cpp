// CBankFile::FindIndicesByFilename(path, type, excludeUnassigned) const -- every entry index whose lower-cased base filename
//   equals path's (the FilenameIndices multimap equal range), optionally restricted to one entry data type (-1 = any); with
//   excludeUnassigned set, entries whose symbol has no '[' and does not start with "UNASSIGNED" are left out.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009CCEF0, 592 bytes, ret 0x10 (hidden CArray<unsigned long> result); Ego_r.pdb / FableWin.pdb
//   ?FindIndicesByFilename@CBankFile@@QBE?AV?$CArray@K@@ABVCCharString@@J_N@Z.
// Callees: CBankFile::ConvertPathToFilename 0x009CBE10, CCharString::GetAsLowerCase 0x0099ED10 / FindCharPos 0x0099E5A0 /
//   copy ctor 0x0099EC30 / (const char*, long) 0x0099EBF0 / dtor 0x0099EAE0, multimap tree _M_upper_bound 0x009D2B50 and
//   _M_lower_bound 0x0042AD34 (STLport equal_range = pair(lower_bound, upper_bound), args evaluated right to left),
//   CPackedUIntArray::operator[] 0x00A629F0 (inline GetEntryDataType 0x009CC210), inline GetEntrySymbol 0x009CC1D0 ("(Unknown)"),
//   inline StartsWith -> strncmp 0x00BFEAF8 ("UNASSIGNED", a conditional temporary inside the &&), vector<unsigned long>
//   _M_insert_overflow 0x00464ACE (inline push_back), malloc 0x00BFEA0E / memmove 0x00BFEAE6 / free 0x00BFEA14 (inline copy
//   of the local array into the result, no NRVO).
// The row 0x009CD140 FindIndexByPathname includes this file: its bytes depend on the body of this function being seen (the returned CArray does not escape).
// The row 0x009CC1D0 GetEntrySymbol includes it too: this function expands it, so its text stands here, once.
// Leaf: ?FindIndicesByFilename@CBankFile@@QBE?AV?$CArray@K@@ABVCCharString@@J_N@Z
// Inline-budget: noinline by switch (FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30: auto_inline(off) round the size body) -- vector<unsigned long>::_M_insert_overflow
//   is called, never expanded (home 0x00464ACE, size code); its body must stay in sight: only declared, the bytes of this row differ.
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30   // 0x00464ACE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27        // 0x00464ACE expands allocate (180 bytes, not 188, without it)
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MULTIMAP_EQUAL_RANGE
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_SYMBOL_OWNER_PASS33   // GetEntrySymbol 0x009CC1D0 is defined below
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYPATHNAME
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CBankFile.h"
#include "engine/CAFile.h"

CCharString CBankFile::GetEntrySymbol(unsigned long index) const
{
    if (Symbols.empty())
        return CCharString("(Unknown)", -1);
    return CCharString(*(Symbols.begin() + index));
}

CArray<unsigned long> CBankFile::FindIndicesByFilename(const CCharString& path, long type, bool excludeUnassigned) const
{
    CArray<unsigned long> indices;
    CCharString name = ConvertPathToFilename(path).GetAsLowerCase();
    std::pair<std::multimap<CCharString, unsigned long>::const_iterator, std::multimap<CCharString, unsigned long>::const_iterator> range =
        FilenameIndices.equal_range(name);
    for (std::multimap<CCharString, unsigned long>::const_iterator it = range.first; it != range.second; ++it) {
        unsigned long index = (*it).second;
        if (type == -1 || GetEntryDataType(index) == (unsigned long)type) {
            CCharString symbol = GetEntrySymbol(index);
            bool skip = excludeUnassigned && symbol.FindCharPos('[') == -1 && !symbol.StartsWith("UNASSIGNED");
            if (!skip)
                indices.push_back(index);
        }
    }
    return indices;
}

unsigned long CBankFile::FindIndexByPathname(const CCharString& pathname, long) const
{
    CCharString filename;
    CCharString extension;
    CAFile::SplitPath(pathname, 0, 0, &filename, &extension);
    filename += extension;
    CArray<unsigned long> indices = FindIndicesByFilename(filename, -1, false);
    unsigned long count = indices.size();
    for (unsigned long i = 0; i < count; ++i) {
        unsigned long index = indices[i];
        if (UpdateData[index]->Filenames.Start->EqualsCaseInsensitive(pathname))
            return index;
    }
    return 0;
}
