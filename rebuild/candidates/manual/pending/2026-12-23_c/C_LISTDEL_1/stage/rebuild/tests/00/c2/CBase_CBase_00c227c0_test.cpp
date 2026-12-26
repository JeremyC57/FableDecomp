// Runs the row 0x00C227C0 on storage filled with a pattern: the first word becomes the root class table, the second stays.
#include <stdio.h>
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CStreamBuffer;
int main()
{
    unsigned long words[2] = { 0xDEADBEEF, 0xCAFEBABE };
    PKCTRList<CStreamBuffer>* list = reinterpret_cast<PKCTRList<CStreamBuffer>*>(words);
    list->PKCTRList<CStreamBuffer>::~PKCTRList();
    bool ok = words[0] != 0xDEADBEEF && words[0] != 0 && words[1] == 0xCAFEBABE;
    printf(ok ? "PASS_00c227c0\n" : "FAIL\n");
    return ok ? 0 : 1;
}
