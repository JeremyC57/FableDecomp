// CBankFile::FindIndexByFilename(const CCharString&, long) -- find a normalized basename, optionally restricting its entry type.
// Leaf: ?FindIndexByFilename@CBankFile@@QBEKABVCCharString@@J@Z
// Plan phase 5 (2026-11-05), CArray wave: the local CArray stand-in replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>). Also: the local CArray's pointer members First/Last are the header CArray's (public STLport vector<T>) begin() / end() (STLport vector start +0 / finish +4).
// Retail: 0x009CCDF0, 242 bytes. Leaf: FindIndexByFilename
// Classes: engine/CBankFile.h (retail containers of 12 bytes: RuntimeData+20, PackedDataType+58, FilenameIndices+c4)
// and fable_string.h. Calls ConvertPathToFilename009CBE10,
// GetAsLowerCase0099ED10, destructor0099EAE0, upper_bound009D2B50, lower_bound0042AD34,
// packed lookup00A629F0. Node color/parent/left/right/key/value at0/4/8/c/10/14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASLOWERCASE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_MULTIMAP_EQUAL_RANGE
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYFILENAME
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CPackedUIntArray.h"
#include "engine/CBankFile.h"

unsigned long CBankFile::FindIndexByFilename(const CCharString& path, long type) const
{
    CCharString name = ConvertPathToFilename(path).GetAsLowerCase();
    std::pair<std::multimap<CCharString, unsigned long>::const_iterator, std::multimap<CCharString, unsigned long>::const_iterator> range =
        FilenameIndices.equal_range(name);
    for (std::multimap<CCharString, unsigned long>::const_iterator it = range.first; it != range.second; ++it) {
        unsigned long index = (*it).second;
        if (type == -1 || GetEntryDataType(index) == (unsigned long)type)
            return index;
    }
    return 0;
}
