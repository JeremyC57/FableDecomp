// Check a one-based bank index before reading a packed or explicit validity flag.
// Leaf: ?EntryExists@CBankFile@@QBE_NK@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CBankFile.h"

bool CBankFile::EntryExists(unsigned long index) const
{
    if (!index || index >= Size)
        return false;
    if (PackedValid.GetSize())
        return PackedValid[index-1] != 0;
    return RuntimeData[index].Valid;
}
