// CBankFile::FindIndexByPathname(const CCharString& pathname, long unused) const -- look an entry up by its full path: split off the file name + extension, get the candidate indices with that file name, and return the first whose stored pathname matches case-insensitively (0 when none)
// Leaf: ?FindIndexByPathname@CBankFile@@QBEKABVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009CD140, length 268 bytes (`ret 8`).
// Callees: CCharString() @ 0x0099E4B0 (x2), SplitPath @ 0x009976D0 (__fastcall: path, drive 0, directory 0, &filename,
//          &extension), CCharString::operator+=(const CCharString&) @ 0x0099F0A0, CBankFile::FindIndicesByFilename(const
//          CCharString&, long, bool) @ 0x009CCEF0 (returns CArray<unsigned long> by value), _stricmp @ 0x00BFEBA8,
//          free @ 0x00BFEA14 (the vector's storage), ~CCharString @ 0x0099EAE0.
// Layout: engine/CBankFile.h (UpdateData +0x2c), engine/CBankFileEntryUpdateData.h (Filenames +0xc, a CSmallVector: its first word points to the strings).
// Shape: Ego_r.pdb `?FindIndexByPathname@CBankFile@@QBEKABVCCharString@@J@Z` (const, the unused second parameter is a long).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SUBSTRING
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MULTIMAP_EQUAL_RANGE
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ADDENTRYMULTIPLEFILES
#define FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_RETAIL
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYPATHNAME
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27   // allocator::allocate forced: 0x00464ACE expands it
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CBankFileEntryUpdateData.h"
#include "engine/CBankFile.h"
#include "engine/CAFile.h"

// CBankFile::FindIndicesByFilename @ 0x009CCEF0 (same TU in retail, its own row): the caller's bytes depend on its body being seen
// (the returned CArray does not escape). inline: this copy is a pick-any one, equal to the home.
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline CArray<unsigned long> CBankFile::FindIndicesByFilename(const CCharString& path, long type, bool excludeUnassigned) const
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
