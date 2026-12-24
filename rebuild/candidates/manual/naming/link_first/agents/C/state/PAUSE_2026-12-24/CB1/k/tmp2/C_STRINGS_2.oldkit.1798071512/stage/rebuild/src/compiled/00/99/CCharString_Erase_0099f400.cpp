// Leaf: ?Erase@CCharString@@QAEXJJ@Z
// CCharString::Erase(long position, long count) -- remove `count` characters at `position`: make the block
// private, slide the tail down with memmove and truncate the block to the new length.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099F400, length 69 bytes.
// Callees: CCharString::MakeOwnCopyOfData @ 0x0099EAF0, memmove @ 0x00BFEAE6 (cdecl, 3 args popped together),
// CBasicString<char>::Truncate @ 0x009A0080 on the block. The block pointer replaces `this` in esi after the
// copy (this is dead from then on); StringLength is re-read for the Truncate argument.
#define FABLE_RETAIL_STLP_FILL_CHAR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING_FORMAT_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_CCHARSTRING_APPEND_CHAR
#define FABLE_RETAIL_CCHARSTRING_APPEND_TEXT
#define FABLE_RETAIL_CCHARSTRINGDATA_FRIEND
#define FABLE_RETAIL_SHOVE_STRING_CLEANUP_PASS23
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_ERASE
#include "fable_string.h"
#include <string.h>

void CCharString::Erase(long position, long count)
{
    if (PStringData != 0) {
        MakeOwnCopyOfData();
        CCharStringData* data = PStringData;
        long end = position + count;
        memmove((char*)data->Data.PeekData() + position, data->Data.PeekData() + end, data->Data.GetLength() - end);
        data->Data.Truncate(data->Data.GetLength() - count);
    }
}