// Runs the row 0x00C2ACA0 on storage filled with a pattern: the first word becomes the root class table, the second stays.
#include <stdio.h>
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CSoundResource;
int main()
{
    unsigned long words[2] = { 0xDEADBEEF, 0xCAFEBABE };
    PKCTRList<CSoundResource>* list = reinterpret_cast<PKCTRList<CSoundResource>*>(words);
    list->PKCTRList<CSoundResource>::~PKCTRList();
    bool ok = words[0] != 0xDEADBEEF && words[0] != 0 && words[1] == 0xCAFEBABE;
    printf(ok ? "PASS_00c2aca0\n" : "FAIL\n");
    return ok ? 0 : 1;
}
