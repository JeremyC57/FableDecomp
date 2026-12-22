// Calls the row 0x0046AADE on storage filled with a pattern: the count word becomes 0, the three string handles -1, the last word stays.
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_CTORS
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CPERSISTTRAITS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"

int main()
{
    unsigned long words[6];
    int i;
    for (i = 0; i < 6; ++i)
        words[i] = 0x55555555;
    void* object = new (words) CSoundBankEntry;
    int ok = object == words && words[0] == 0 && words[1] == 0xffffffff && words[2] == 0xffffffff && words[3] == 0xffffffff
        && words[4] == 0x55555555 && words[5] == 0x55555555;
    printf(ok ? "OK_0x0046aade\n" : "0046aade FAIL\n");
    return ok ? 0 : 1;
}
