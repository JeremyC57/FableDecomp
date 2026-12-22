// Calls the row 0x004EA2AE on storage filled with a pattern: the three words of the empty DefaultVal become 0.
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CREPLACEABLEMESHDEF_PASS22
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CReplaceableMeshDef.h"
template <> CPersistTraits<NGraphicAppearance::CReplaceableMeshes>::CPersistTraits();   // the row
union Storage { unsigned long words[3]; };
int main()
{
    Storage s = { { 0xDEADBEEF, 0xCAFEBABE, 0x12345678 } };
    void* p = new (&s) CPersistTraits<NGraphicAppearance::CReplaceableMeshes>;
    bool ok = p == (void*)&s && s.words[0] == 0 && s.words[1] == 0 && s.words[2] == 0;
    // the storage is left as it is: the array is empty
    printf(ok ? "OK_0x004ea2ae\n" : "FAIL\n");
    return ok ? 0 : 1;
}
