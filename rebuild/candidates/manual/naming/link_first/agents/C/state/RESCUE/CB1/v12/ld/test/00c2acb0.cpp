// Runs the row 0x00C2ACB0 on storage filled with a pattern: the first word becomes the root class table, the second stays.
#include <stdio.h>
#define FABLE_RETAIL_PKCTRLIST_DTOR
#include "libpk/PKCTRList.h"

struct CResourceWorld;
int main()
{
    unsigned long words[2] = { 0xDEADBEEF, 0xCAFEBABE };
    PKCTRList<CResourceWorld>* list = reinterpret_cast<PKCTRList<CResourceWorld>*>(words);
    list->PKCTRList<CResourceWorld>::~PKCTRList();
    bool ok = words[0] != 0xDEADBEEF && words[0] != 0 && words[1] == 0xCAFEBABE;
    printf(ok ? "PASS_00c2acb0\n" : "FAIL\n");
    return ok ? 0 : 1;
}
