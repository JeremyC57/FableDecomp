// CCachedFile::CCachedFile(long) -- a closed file with a buffer of the given size, filled with zeros
// Leaf: ??0CCachedFile@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5B590, 76 bytes; class table 0x012724D4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable's constructor 0x0099A2F0, STLport's vector(n, value) 0x009D2A40, CWideString's constructor 0x0099AED0.
// Shape: Position is not set.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_FILL_NOINLINE
#define FABLE_RETAIL_CCACHEDFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#include "engine/CCachedFile.h"

CCachedFile::CCachedFile(long bufferSize)
    : BufferStartPosition(0), DataBuffer(bufferSize, 0), Opened(false), BufferValid(false)
{
}
